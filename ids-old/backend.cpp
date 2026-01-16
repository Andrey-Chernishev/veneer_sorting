/*!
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

#include "backend.h"

#include <peak/library/peak_library.hpp>
#include <peak_icv/library/peak_icv_library.hpp>

#include <QDebug>
#include <QThread>

#define VERSION "1.2"


BackEnd::BackEnd(QObject* parent)
    : QObject(parent)
{
    // open IDS peak genericAPI
    peak::Library::Initialize();
    peak::icv::library::Init();
    m_cameraView = std::make_shared<CameraView>();
}

BackEnd::~BackEnd()
{
    // emit signal, that BackEnd is closing
    emit closing();

    // close camera, if it is still open
    closeCamera();

    // close IDS peak genericAPI
    try
    {
        peak::Library::Close();
        peak::icv::library::Exit();
    }
    catch (const std::exception& e)
    {
        qDebug() << "[BackEnd::~BackEnd] EXCEPTION: " << e.what();
    }
    qDebug() << "[BackEnd::~BackEnd]";
}

void BackEnd::init()
{
    // open first available camera
    openCamera();

    if (!m_camera)
    {
        qDebug() << "[BackEnd::init] No camera found...";
        return;
    }

    // emit signal that camera has been opened
    emit cameraOpened();

    //    cameraSettingsStartup();
}

void BackEnd::setGraphicsView(QGraphicsView *graphicsView)
{
    m_cameraView->setGraphicsView(graphicsView);
}

void BackEnd::cameraSettingsStartup()
{
    if(!m_camera)
    {
        return;
    }

    // prepare for continuously triggered acquisition using the pwm as trigger source
    // m_camera->prepareAcquisition(AcquisitionType::ContinousPwmTrigger, 25);

    // start image acquisition of the camera
    startAcquisition();
    emit startupFinished();
}

void BackEnd::updateCameraList()
{
    try
    {
        // Create instance of the device manager
        auto& deviceManager = peak::DeviceManager::Instance();

        // Update the device manager
        deviceManager.Update();

        m_devices = deviceManager.Devices();
    }
    catch (std::exception& e)
    {
        qDebug() << "[BackEnd::BackEnd] EXCEPTION: " << e.what();
    }
}

void BackEnd::openCamera(int index)
{
    try
    {
        bool openable = false;

        // if no index was entered, automatically open first openable device
        if (index == -1)
        {
            // search for connected cameras
            updateCameraList();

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
            qDebug() << "[BackEnd::openCamera]: Could not find camera or it was not openable";
            return;
        }

        // open the camera
        m_camera = std::make_shared<Camera>(m_devices.at(static_cast<unsigned int>(index)));
        if (m_camera->key().empty())
        {
            emit error("Failed to open camera ...");
            m_camera.reset();
            return;
        }
        m_openedCamera = m_camera->key();

        // connect the camera signals to the corresponding signals of the backend
        // connect(m_camera.get(), &Camera::imageReceived, m_cameraView.get(), &CameraView::imageReceived);

        // update the nodemap
        m_nodeMap = m_camera->nodeMapRemoteDevice();

        qDebug() << "[BackEnd::openCamera] camera opened";
    }
    catch (const std::exception& e)
    {
        qDebug() << "[BackEnd::openCamera] EXCEPTION: " << e.what();
        return;
    }
}

void BackEnd::closeCamera()
{
    // check if there is an opened camera object
    if (m_camera)
    {
        // emit signal that camera is about to close, so that GUI might react to it
        emit cameraAboutToClose();

        // stop image acquisition
        stopAcquisition();

        m_nodeMap = nullptr;

        // close the camera
        m_camera->close();
        m_camera = nullptr;

        // emit signal, that camera has been closed
        emit cameraClosed();

        // update the camera list
        updateCameraList();
    }
    else
    {
        qDebug() << "[BackEnd::closeCamera] Nothing to do";
    }
}

void BackEnd::startAcquisition()
{
    if(!m_camera)
    {
        return;
    }
    // start the image acquisition of the camera
    bool b = m_camera->startAcquisition();

    // if the Q_PROPERTY acquisitionRunning has changed, emit the corresponding signal
    if (b != m_acquisitionRunning)
    {
        m_acquisitionRunning = b;
        emit acquisitionRunningChanged();
    }
}

void BackEnd::stopAcquisition()
{
    if(!m_camera)
    {
        return;
    }

    // stop the image acquisition of the camera
    bool b = m_camera->stopAcquisition();

    // if the Q_PROPERTY acquisitionRunning has changed, emit the corresponding signal
    if (b != m_acquisitionRunning)
    {
        m_acquisitionRunning = b;
        emit acquisitionRunningChanged();
    }
}

void BackEnd::applyPixelFormat(int index)
{
    if(!m_nodeMap || !m_camera)
    {
        return;
    }

    // check if the acquisition should be restarted after applying the PixelFormat
    bool restart = false;
    if (m_acquisitionRunning)
    {
        stopAcquisition();
        restart = true;
    }

    // restart acquisition if necessary
    if (restart)
    {
        startAcquisition();
    }
}

void BackEnd::applyRoi(QRect roi)
{
    if(!m_nodeMap || !m_camera)
    {
        return;
    }

    // check if the acquisition should be restarted after applying the ROI
    bool restart = false;
    if (m_acquisitionRunning)
    {
        stopAcquisition();
        restart = true;
    }

    // apply the ROI, starting with width and height
    m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("Width")->SetValue(roi.width());
    m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("Height")->SetValue(roi.height());
    m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("OffsetX")->SetValue(roi.x());
    m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("OffsetY")->SetValue(roi.y());

    // restart acquisition if necessary
    if (restart)
    {
        startAcquisition();
    }
}

void BackEnd::resetRoi()
{
    if(!m_nodeMap || !m_camera)
    {
        return;
    }

    // check if the acquisition should be restarted after resetting the ROI
    bool restart = false;
    if (m_acquisitionRunning)
    {
        stopAcquisition();
        restart = true;
    }

    // reset the ROI, starting with the offsets
    m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("OffsetX")->SetValue(0);
    m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("OffsetY")->SetValue(0);
    auto maxWidth = m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("Width")->Maximum();
    m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("Width")->SetValue(maxWidth);
    auto maxHeight = m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("Height")->Maximum();
    m_nodeMap->FindNode<peak::core::nodes::IntegerNode>("Height")->SetValue(maxHeight);

    // restart acquisition if necessary
    if (restart)
    {
        startAcquisition();
    }
}

// void BackEnd::softwareTrigger()
// {
//     if (m_acquisitionRunning && m_camera)
//     {
//         m_camera->softwareTrigger();
//     }
// }

bool BackEnd::acquisitionRunning() const
{
    return m_acquisitionRunning;
}

QString BackEnd::Version()
{
    return VERSION;
}

QString BackEnd::QtVersion()
{
    return qVersion();
}

bool BackEnd::isQt6()
{
    return QT_VERSION_MAJOR == 6;
}
