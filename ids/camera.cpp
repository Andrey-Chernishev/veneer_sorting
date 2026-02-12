/*!
 * \brief   The Camera class is used to configure, start and stop the camera's
 *          image acquisition.
 *
 * Copyright (C) 2020 - 2025, IDS Imaging Development Systems GmbH.
 *
 * The information in this document is subject to change without
 * notice and should not be construed as a commitment by IDS Imaging Development Systems GmbH.
 * IDS Imaging Development Systems GmbH does not assume any responsibility
 * for any errors that may appear in this document.
 *
 * This document, or source code, is provided solely as an example
 * of how to utilize IDS Imaging Development Systems GmbH software libraries in a sample application.
 * IDS Imaging Development Systems GmbH does not assume any responsibility
 * for the use or reliability of any portion of this document.
 *
 * General permission to copy or modify is hereby granted.
 */

#include "camera.h"
#include <QDebug>
#include <algorithm>
#include <peak_icv/library/peak_icv_library.hpp>
#include <QGraphicsRectItem>

int Camera::m_instances = 0;

Camera::Camera()
{
    if(!m_instances++)
    {
        // open IDS peak genericAPI
        peak::Library::Initialize();
        peak::icv::library::Init();

        // make the buffer type available for signal slots
        qRegisterMetaType<std::shared_ptr<peak::core::Buffer>>();
    }

    openCamera();

    m_greenRectangle = std::make_shared<QGraphicsRectItem>(m_sensor);

    m_greenRectangle->setPen(QPen(Qt::green, greenLineHalfWidth*2, Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin));
    m_greenRectangle->hide();

    m_cameraView = std::make_shared<CameraView>();
    m_cameraView->scene()->addItem(m_greenRectangle.get());

    // create worker thread that waits for new images from the camera
    m_acquisitionWorker = new AcquisitionWorker();
    m_acquisitionWorker->moveToThread(&m_acquisitionThread);
    m_acquisitionWorker->SetDataStream(m_dataStream);

    // Create worker thread for image conversion from buffer to image object
    m_converterWorker = new ImageConverterWorker();
    m_converterWorker->moveToThread(&m_converterThread);
    m_converterWorker->setDataStream(m_dataStream);
    m_converterWorker->setImageCount(2);

    // worker must be started, when the acquisition starts
    connect(&m_acquisitionThread, &QThread::started, m_acquisitionWorker, &AcquisitionWorker::Start);
    connect(&m_acquisitionThread, &QThread::finished, m_acquisitionWorker, &QObject::deleteLater);
    connect(&m_converterThread, &QThread::finished, m_converterWorker, &QObject::deleteLater);


    // connect the worker new image signal with the corresponding slot of the camera object
    connect(m_acquisitionWorker, &AcquisitionWorker::bufferReceived, m_converterWorker, &ImageConverterWorker::convert);
    connect(m_converterWorker, &ImageConverterWorker::imageReceived, this, &Camera::imageReceived);

    // connect the worker counter updated signal with the corresponding slot of the camera object
    connect(m_acquisitionWorker, &AcquisitionWorker::counterChanged, this, &Camera::onCounterReceived);

    m_acquisitionStarted = false;
    m_converterThread.start();
}

Camera::~Camera()
{
    closeCamera();

    if(!--m_instances)
    {
        // close IDS peak genericAPI
        try
        {
            peak::Library::Close();
            peak::icv::library::Exit();
        }
        catch (const std::exception& e)
        {
            qDebug() << "[Camera::~Camera] EXCEPTION: " << e.what();
        }
    }
}

void Camera::openCamera(int index)
{
    try
    {
        bool openable = false;
        std::vector<std::shared_ptr<peak::core::DeviceDescriptor>> m_devices;

        // if no index was entered, automatically open first openable device
        if (index == -1)
        {
            // search for connected cameras
            // Create instance of the device manager
            auto& deviceManager = peak::DeviceManager::Instance();

            // Update the device manager
            deviceManager.Update();

            m_devices = deviceManager.Devices();

            // check if the cameras can be opened
            int i = 0;
            for (auto& device : m_devices)
            {
                if (device->IsOpenable())
                {
                    index = i;
                    openable = true;
                    break;
                }
                ++i;
            }
        }
        // if an index was entered, check if the camera can be opened
        else if (m_devices.at(static_cast<unsigned int>(index))->IsOpenable())
        {
            openable = true;
        }

        // if the selected camera cannot be opened or there is no openable camera, return
        if (!openable)
        {
            emit error("No camera found...");
            qDebug() << "[Camera::openCamera]: Could not find camera or it was not openable";
            return;
        }

        // open the camera
        m_device = m_devices.at(static_cast<unsigned int>(index))->OpenDevice(peak::core::DeviceAccessType::Control);
        if (key().empty())
        {
            emit error("Failed to open camera ...");
            return;
        }

        m_nodeMapRemoteDevice = m_device->RemoteDevice()->NodeMaps().at(0);

        try
        {
            // Open standard data stream
            m_dataStream = m_device->DataStreams().at(0)->OpenDataStream();
        }
        catch (const std::exception& e)
        {
            // Open data stream failed
            m_device.reset();
            return;
        }

        m_sensor.setRect(getOffsetXNode()->Minimum(), getOffsetYNode()->Minimum(), getWidthNode()->Maximum(), getHeightNode()->Maximum());
        m_image = m_virtualCrop = m_realCrop = m_sensor;
        qDebug() << "Real crop:" << m_sensor.width() << m_sensor.height();
        qDebug() << "[Camera::openCamera] camera opened";
    }
    catch (const std::exception& e)
    {
        qDebug() << "[Camera::openCamera] EXCEPTION: " << e.what();
        return;
    }
}

void Camera::closeCamera()
{
    // stop acquisition if it is still running
    if (m_acquisitionStarted)
    {
        stopAcquisition();
    }

    // stop acquisition worker and thread
    if(m_acquisitionThread.isRunning())
    {
        m_acquisitionWorker->Stop();
    }

    m_acquisitionThread.quit();
    m_acquisitionThread.wait();

    // stop converter worker and thread
    m_converterThread.quit();
    m_converterThread.wait();

    // clean up device and datastream
    if (m_device)
    {
        m_dataStream = nullptr;
        m_device = nullptr;
    }
    else
    {
        qDebug() << "[Camera::~Camera] Nothing to do";
    }
}

void Camera::setGraphicsView(QGraphicsView *graphicsView)
{
    m_cameraView->setGraphicsView(graphicsView);
    m_cameraView->setFixedWidth(m_realCrop.width());
    m_cameraView->setFixedHeight(m_realCrop.height());
}

void Camera::setExposure(double value)
{
    try
    {
        return getExposureNode()->SetValue(value*1000);
    }
    catch (const std::exception& e)
    {
        qDebug() << "[Camera::setExposure()] EXCEPTION: " << e.what();
        return;
    }
}

void Camera::setFrameRate(double value)
{
    try
    {
        return getFrameRateNode()->SetValue(value);
    }
    catch (const std::exception& e)
    {
        qDebug() << "[Camera::setFrameRate()] EXCEPTION: " << e.what();
        return;
    }
}

void Camera::setCrop(QRect crop)
{
    bool restart = false;
    if (m_acquisitionStarted)
    {
        stopAcquisition();
        restart = true;
    }

    try
    {
        setIntParamDown(strWidth, getWidthNode()->Minimum());
        m_realCrop.setX(setIntParamDown(strOffsetX, crop.x()));
        m_virtualCrop.setX(crop.x());
        m_image.setX(m_virtualCrop.x() - m_realCrop.x());

        m_realCrop.setWidth(setIntParamUp(strWidth, crop.width()));
        m_virtualCrop.setWidth(crop.width());
        m_image.setWidth(m_virtualCrop.width());

        setIntParamDown(strHeight, getHeightNode()->Minimum());
        m_realCrop.setY(setIntParamDown(strOffsetY, crop.y()));
        m_virtualCrop.setY(crop.y());
        m_image.setY(m_virtualCrop.y() - m_realCrop.y());

        m_realCrop.setHeight(setIntParamUp(strHeight, crop.height()));
        m_virtualCrop.setHeight(crop.height());
        m_image.setHeight(m_virtualCrop.height());

        // debugAllParams();
    }
    catch (const std::exception& e)
    {
        qDebug() << "[Camera::setROI()] EXCEPTION: " << e.what();
    }

    // restart acquisition if necessary
    if (restart)
    {
        startAcquisition();
    }
    m_cameraView->setFixedWidth(m_realCrop.width());
    m_cameraView->setFixedHeight(m_realCrop.height());
}

void Camera::resetCrop()
{
    setCrop(m_sensor);
}

void Camera::updateCameraViewSize()
{
    if (m_cameraView != nullptr)
    {
        m_cameraView->setFixedWidth(m_realCrop.width());
        m_cameraView->setFixedHeight(m_realCrop.height());
    }
}

std::string Camera::key()
{
    if (m_device)
        return m_device->Key();
    else
        return "";
}

std::shared_ptr<peak::core::NodeMap> Camera::nodeMapRemoteDevice() const
{
    return m_nodeMapRemoteDevice;
}

void Camera::setBufferCountMinSequencer(int bufferCountMinSequencer)
{
    // set the minimum number of buffers for sequencer acquisition, e.g. 2 x sequence count
    m_bufferCountMinSequencer = bufferCountMinSequencer;
    m_converterWorker->setImageCount(bufferCountMinSequencer);
}

void Camera::loadUserSet(const std::string& userSet)
{
    try
    {
        m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("UserSetSelector")->SetCurrentEntry(userSet);
        m_nodeMapRemoteDevice->FindNode<peak::core::nodes::CommandNode>("UserSetLoad")->Execute();
        m_nodeMapRemoteDevice->FindNode<peak::core::nodes::CommandNode>("UserSetLoad")->WaitUntilDone();
    }
    catch (const std::exception& e)
    {
        qDebug() << "[Camera::prepareFreerunAcquisition] EXCEPTION: " << e.what();
        return;
    }
}

void Camera::prepareAcquisition(AcquisitionType type, int param)
{
    try
    {
        switch (type)
        {
        case AcquisitionType::ContinousPwmTrigger:
        {
            // configure the image acquisition to triggered mode with continuous framerate
            // using the PWM to generate a continuous signal with the framerate given in 'param'

            // configure the PWM to be 'always on'
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("PWMSelector")->SetCurrentEntry("PWM0");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("PWMTriggerSource")->SetCurrentEntry("UserOutput0");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("PWMTriggerActivation")->SetCurrentEntry("LevelLow");

            // set the given framerate (or the maximum framerate that can be transmitted) as PWMFrequency
            auto maxFramerateInterface = m_nodeMapRemoteDevice->FindNode<peak::core::nodes::FloatNode>("DeviceLinkAcquisitionFrameRateLimit")->Value();
            auto framerate = std::min(maxFramerateInterface, static_cast<double>(param));
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::FloatNode>("PWMFrequency")->SetValue(framerate);

            // configure the ExposureStart trigger to start at each rising edge of the PWM
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerSelector")->SetCurrentEntry("ExposureStart");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerMode")->SetCurrentEntry("On");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerSource")->SetCurrentEntry("PWM0");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerActivation")->SetCurrentEntry("RisingEdge");

            break;
        }
        case AcquisitionType::CountedBurstTrigger:
        {
            // configure the image acquisition to triggered mode with an image burst of N images as fast as possible
            // using a counter as trigger signal and as limiter for the image burst of N ('param')

            // configure the counter to increment at each ExposureStart, stopping at 'param'
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("CounterSelector")->SetCurrentEntry("Counter0");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("CounterEventSource")->SetCurrentEntry("ExposureStart");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("CounterResetSource")->SetCurrentEntry("Off");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("CounterTriggerSource")->SetCurrentEntry("Off");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::IntegerNode>("CounterDuration")->SetValue(param);

            // configure the ExposureStart trigger to start immediately when ready, als long as the counter has not
            // finished yet
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerSelector")->SetCurrentEntry("ExposureStart");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerMode")->SetCurrentEntry("On");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerSource")->SetCurrentEntry("Counter0Active");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerActivation")->SetCurrentEntry("LevelHigh");

            // set the software trigger to target at the CounterReset command
            m_triggerSelectorNode = m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("CounterSelector");
            m_triggerSelectorEntry = "Counter0";
            m_triggerNode = m_nodeMapRemoteDevice->FindNode<peak::core::nodes::CommandNode>("CounterReset");
            break;
        }
        case AcquisitionType::SoftwareTrigger:
        {
            // configure the image acquisition to triggered mode with each single image triggered separately
            // using the software trigger

            // configure the ExposureStart trigger to start with the software trigger
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerSelector")->SetCurrentEntry("ExposureStart");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerMode")->SetCurrentEntry("On");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerSource")->SetCurrentEntry("Software");

            // set the software trigger to target at the TriggerSoftware command
            m_triggerSelectorNode = m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerSelector");
            m_triggerSelectorEntry = "ExposureStart";
            m_triggerNode = m_nodeMapRemoteDevice->FindNode<peak::core::nodes::CommandNode>("TriggerSoftware");

            break;
        }
        default:
        {
            // configure the image acquisition to freerun mode as default
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerSelector")->SetCurrentEntry("ExposureStart");
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("TriggerMode")->SetCurrentEntry("Off");
            break;
        }
        }
    }
    catch (const std::exception& e)
    {
        qDebug() << "[Camera::prepareFreerunAcquisition] EXCEPTION: " << e.what();
        return;
    }
}

bool Camera::startAcquisition()
{
    // check if the acquisition is not already started
    if (!m_acquisitionStarted)
    {
        try
        {
            // get the payload size for correct buffer allocation
            auto payloadSize = m_nodeMapRemoteDevice->FindNode<peak::core::nodes::IntegerNode>("PayloadSize")->Value();

            // get the minimum number of buffers that must be announced and check that it is not smaller than
            // the minimum buffer count for sequencer acquisition
            auto bufferCountMinDataStream = m_dataStream->NumBuffersAnnouncedMinRequired();
            auto bufferCountMax = std::max(bufferCountMinDataStream, static_cast<size_t>(m_bufferCountMinSequencer));

            // allocate and announce image buffers and queue them
            for (size_t bufferCount = 0; bufferCount < bufferCountMax; ++bufferCount)
            {
                auto buffer = m_dataStream->AllocAndAnnounceBuffer(static_cast<size_t>(payloadSize), nullptr);
                m_dataStream->QueueBuffer(buffer);
            }

            // Lock critical features to prevent them from changing during acquisition
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::IntegerNode>("TLParamsLocked")->SetValue(1);

            // start acquisition
            m_dataStream->StartAcquisition();

            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::CommandNode>("AcquisitionStart")->Execute();
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::CommandNode>("AcquisitionStart")->WaitUntilDone();

            qDebug() << "[Camera::startAcquisition] Device started";

            if(!m_acquisitionThread.isFinished())
            {
                // start the acquisition worker
                if (m_acquisitionWorker->currentState() == AcquisitionWorker::IDLE)
                {
                    m_acquisitionThread.start();
                }
                else if (m_acquisitionWorker->currentState() == AcquisitionWorker::PAUSED)
                {
                    m_acquisitionWorker->Resume();
                }
                m_acquisitionStarted = true;
            }

            return m_acquisitionStarted;
        }
        catch (const std::exception& e)
        {
            qDebug() << "[Camera::startAcquisition] EXCEPTION: " << e.what();
            return m_acquisitionStarted;
        }
    }
    qDebug() << "[Camera::startAcquisition] Start Acquisition was successful...";
    return m_acquisitionStarted;
}

bool Camera::stopAcquisition()
{
    // check if the acquisition is running
    if (m_acquisitionStarted)
    {
        // pause the acquisitionWorker
        if (m_acquisitionThread.isRunning() && m_acquisitionWorker->currentState() == AcquisitionWorker::WorkerState::RUNNING)
        {
            m_acquisitionWorker->Pause();
            m_dataStream->KillWait(); //->KillOneWait();
        }

        // if device was opened, try to stop acquisition
        if (m_device)
        {
            try
            {
                m_nodeMapRemoteDevice->FindNode<peak::core::nodes::CommandNode>("AcquisitionStop")->Execute();
                m_nodeMapRemoteDevice->FindNode<peak::core::nodes::CommandNode>("AcquisitionStop")->WaitUntilDone();
                qDebug() << "[Camera::stopAcquisition] Device stopped";
            }
            catch (const std::exception& e)
            {
                qDebug() << "[BackEnd::stopAcquisition] EXCEPTION: " << e.what();
            }
        }

        // if data stream was opened, try to stop it and revoke its image buffers
        if (m_dataStream)
        {
            try
            {
                m_dataStream->StopAcquisition(peak::core::AcquisitionStopMode::Kill);
                m_dataStream->Flush(peak::core::DataStreamFlushMode::DiscardAll);

                for (const auto& buffer : m_dataStream->AnnouncedBuffers())
                {
                    m_dataStream->RevokeBuffer(buffer);
                }
            }
            catch (const std::exception& e)
            {
                qDebug() << "[Camera::StopAcquisition] EXCEPTION: " << e.what();
            }
        }

        try
        {
            // Unlock parameters after acquisition stop
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::IntegerNode>("TLParamsLocked")->SetValue(0);
        }
        catch (const std::exception& e)
        {
            qDebug() << "[Camera::StopAcquisition] EXCEPTION: " << e.what();
        }

        m_acquisitionStarted = false;
        return m_acquisitionStarted;
    }
    else
    {
        return m_acquisitionStarted;
    }
}

void Camera::enableSequencerConfiguration(bool mode)
{
    try
    {
        if (mode)
        {
            // enable sequencer configuration mode
            auto node = m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("SequencerConfigurationMode");
            node->SetCurrentEntry(node->FindEntry("On"));
        }
        else
        {
            // disable sequencer configuration mode
            auto node = m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("SequencerConfigurationMode");
            node->SetCurrentEntry(node->FindEntry("Off"));
        }
    }
    catch (const std::exception& e)
    {
        qDebug() << "[Camera::enableSequencerConfiguration] EXCEPTION: " << e.what();
    }
}

void Camera::enableSequencer(bool mode)
{
    try
    {
        if (mode)
        {
            // enable sequencer mode
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("SequencerMode")->SetCurrentEntry("On");
        }
        else
        {
            // disable sequencer mode
            m_nodeMapRemoteDevice->FindNode<peak::core::nodes::EnumerationNode>("SequencerMode")->SetCurrentEntry("Off");
        }
    }
    catch (const std::exception& e)
    {
        qDebug() << "[Camera::enableSequencer] EXCEPTION: " << e.what();
    }
}

void Camera::setGreenRect(QRect rect)
{
    int d = greenLineHalfWidth;
    m_greenRectangle->setRect(rect.left()-d, rect.top()-d, rect.width()+d+d, rect.height()+d+d);
}

void Camera::imageReceived(QImage image, unsigned int iterator, unsigned long long timestamp, unsigned long long timestampDelta)
{
    m_cameraView->imageReceived(image,iterator,timestamp,timestampDelta);
}

void Camera::onCounterReceived(const unsigned int imageCounter, const unsigned int errorCounter)
{
    emit counterReceived(imageCounter, errorCounter);
}

void Camera::softwareTrigger()
{
    // do a software trigger on the selected trigger node
    m_triggerSelectorNode->SetCurrentEntry(m_triggerSelectorEntry);
    m_triggerNode->Execute();
}

QRect Camera::virtualCrop() const
{
    return m_virtualCrop;
}

void Camera::setVirtualCrop(const QRect &newVirtualCrop)
{
    m_virtualCrop = newVirtualCrop;
}

QRect Camera::sensor() const
{
    return m_sensor;
}

template<typename T>
void Camera::debugParamFull(std::shared_ptr<T> node)
{
    QString name(node->Name().c_str());
    QString accessStatus;
    switch (node->AccessStatus())
    {
        case peak::core::nodes::NodeAccessStatus::NotImplemented: accessStatus = "NotImplemented"; break;
        case peak::core::nodes::NodeAccessStatus::NotAvailable:   accessStatus = "NotAvailable";   break;
        case peak::core::nodes::NodeAccessStatus::WriteOnly:      accessStatus = "WriteOnly";      break;
        case peak::core::nodes::NodeAccessStatus::ReadOnly:       accessStatus = "ReadOnly";       break;
        case peak::core::nodes::NodeAccessStatus::ReadWrite:      accessStatus = "ReadWrite";      break;
        default:                                                  accessStatus = "???";            break;
    }
    // qDebug().noquote() << name+".DisplayName =" << node->DisplayName().c_str();
    // qDebug().noquote() << name+".AccessStatus = " << accessStatus;;
    // qDebug().noquote() << name+".ToolTip =" << node->ToolTip().c_str();
    // qDebug().noquote() << name+".Description =" << node->Description().c_str();
    qDebug().noquote() << name+".Value =" << node->Value();
    // qDebug().noquote() << name+".Minimum =" << node->Minimum();
    // qDebug().noquote() << name+".Maximum =" << node->Maximum();
    // qDebug().noquote() << name+".Increment =" << node->Increment();

    // qDebug().noquote() << name+".HasConstantIncrement =" << node->HasConstantIncrement();
    // qDebug().noquote() << name+".Namespace =" << int(node->Namespace());
    // qDebug().noquote() << name+".Visibility =" << int(node->Visibility());
    // qDebug().noquote() << name+".Type =" << int(node->Type());
}

void Camera::debugParam(const char *name)
{
    try {
        auto node = m_nodeMapRemoteDevice->FindNode(name);

        if (!node) {
            qWarning() << "Node not found:" << name;
            return;
        }

        switch (node->Type())
        {
        case peak::core::nodes::NodeType::Float:
            debugParamFull(std::dynamic_pointer_cast<peak::core::nodes::FloatNode>(node));
            break;
        case peak::core::nodes::NodeType::Integer:
            debugParamFull(std::dynamic_pointer_cast<peak::core::nodes::IntegerNode>(node));
            break;
        default:
            qWarning() << "Unsupported node type for:" << name;
            break;
        }

    } catch (const std::exception& e)
    {
        qDebug() << "Exception: " << e.what();
    }
}

void Camera::debugAllParams()
{
    // debugParam("ExposureTime");
    // debugParam("Gain");
    // debugParam("AcquisitionFrameRate");
    debugParam("OffsetX");
    debugParam("OffsetY");
    debugParam("Width");
    debugParam("Height");
    // debugParam("PayloadSize");
}

template<typename T>
T Camera::setIntParamUp(const char *name, T value)
{
    return setIntParamDown(name, value); // Wrong !!!
}

template<typename T>
T Camera::setIntParamDown(const char *name, T value)
{
    auto node = m_nodeMapRemoteDevice->FindNode<peak::core::nodes::IntegerNode>(name);
    auto min = node->Minimum();
    auto max = node->Maximum();
    auto inc = node->Increment();
    if( value < min )
        value = min;
    else if( value > max )
        value = max;
    else
        value = ((value-min)/inc)*inc+min;
    // qDebug() << "Old" << name << "=" << node->Value();
    node->SetValue(value);
    // qDebug() << "New" << name << "=" << node->Value();
    return node->Value();
}
