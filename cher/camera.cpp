#include "camera.h"

#include <QMessageBox>
#include <QTimer>
#include <peak/peak.hpp>
#include <peak_afl/peak_afl.hpp>
#include <QDebug>

Camera::Camera()
{
    // initialize IDS peak genericAPI library
    peak::Library::Initialize();
    peak::afl::library::Init();
}

Camera::~Camera()
{
    if (m_acquisitionWorker)
    {
        m_acquisitionWorker->Stop();
        m_acquisitionThread.quit();
        m_acquisitionThread.wait();
        // m_acquisitionWorker->SetAutoFeatures(nullptr);
    }

    // m_autoFeatures = nullptr;

    CloseDevice();

    // close IDS peak genericAPI library
    peak::Library::Close();
    peak::afl::library::Exit();
}

bool Camera::init(QMainWindow *window, QGraphicsView *graphicsView, IniFile &iniFile)
{
    try
    {
        OpenDevice();
        // debugAllParams();
        // CreateAutoFeatures();

        // Create worker thread that waits for new images from the camera
        m_acquisitionWorker = new AcquisitionWorker();
        m_acquisitionWorker->SetDataStream(m_device->DataSteam());
        // m_acquisitionWorker->SetAutoFeatures(m_autoFeatures);
        m_acquisitionWorker->moveToThread(&m_acquisitionThread);

        m_mainWindow = window;
        // worker must be started, when the acquisition starts, and deleted, when the worker thread finishes
        m_mainWindow->connect(&m_acquisitionThread, &QThread::started, m_acquisitionWorker, &AcquisitionWorker::Start);
        m_mainWindow->connect(&m_acquisitionThread, &QThread::destroyed, m_acquisitionWorker, &QObject::deleteLater);

        // Connect the 'image received' signal of the acquisition worker with the update slot of the display
        m_cameraView = new CameraView(graphicsView);
        m_mainWindow->connect(m_acquisitionWorker, &AcquisitionWorker::imageReceived, m_cameraView, &CameraView::onImageReceived);

        // Connect the 'counter changed' signal of the acquisition worker with the update slot of the mainwindow
// //////        // m_mainWindow->connect(m_acquisitionWorker, &AcquisitionWorker::counterChanged, mainWindow, &MainWindow::OnCounterChanged);

        // Start thread execution
        m_acquisitionThread.start();
        m_updateTimer = new QTimer(m_mainWindow);
// //////        // m_mainWindow->connect(m_updateTimer, &QTimer::timeout, mainWindow, &MainWindow::UpdateValues);

        // UpdateControls();
        m_updateTimer->start(500);
    }
    catch (const std::exception& e)
    {
        QMessageBox::information(window, "Exception", e.what(), QMessageBox::Ok);
        QTimer::singleShot(0, window, SLOT(close()));
    }
    // setExposure(iniFile.getExposure());
    // setFrameRate(iniFile.getFramerate());
    return true;
}

void Camera::setGraphicsView(QGraphicsView *graphicsView)
{
    m_cameraView->setGraphicsView(graphicsView);
}

// void Camera::updateViewSize()
// {
//     m_cameraView->setFixedWidth(m_acquisitionWorker->getImageWidth());
//     m_cameraView->setFixedHeight(m_acquisitionWorker->getImageHeight());
// }

// size_t Camera::getImageWidth() const
// {
//     return m_acquisitionWorker->getImageWidth();
// }

// size_t Camera::getImageHeight() const
// {
//     return m_acquisitionWorker->getImageHeight();
// }

void Camera::setExposure(double value)
{
    m_device->SetExposure(value);
}

void Camera::setFrameRate(double value)
{
    m_device->SetFrameRate(value);
}

template<typename T>
void Camera::debugParamFull(std::shared_ptr<T> node)
{
    qDebug() << "********************************************";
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
    qDebug().noquote() << name+".AccessStatus = " << accessStatus;;
    // qDebug().noquote() << name+".ToolTip =" << node->ToolTip().c_str();
    // qDebug().noquote() << name+".Description =" << node->Description().c_str();
    qDebug().noquote() << name+".Value =" << node->Value();
    qDebug().noquote() << name+".Minimum =" << node->Minimum();
    qDebug().noquote() << name+".Maximum =" << node->Maximum();
    qDebug().noquote() << name+".Increment =" << node->Increment();

    // qDebug().noquote() << name+".HasConstantIncrement =" << node->HasConstantIncrement();
    // qDebug().noquote() << name+".Namespace =" << int(node->Namespace());
    // qDebug().noquote() << name+".Visibility =" << int(node->Visibility());
    // qDebug().noquote() << name+".Type =" << int(node->Type());
}

void Camera::debugParam(const char *name)
{
    try {
        auto node = m_device->RemoteNodeMap()->FindNode(name);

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
    // debugParam("OffsetX");
    // debugParam("OffsetY");
    debugParam("Width");
    debugParam("PayloadSize");
    // debugParam("Height");
}

void Camera::setOffsetX(int64_t value)
{
    try
    {
        qDebug() << "value_init=" << value;
        auto node = m_device->RemoteNodeMap()->FindNode<peak::core::nodes::IntegerNode>("OffsetX");
        auto min = node->Minimum();
        auto max = node->Maximum();
        auto inc = node->Increment();
        if( value < min )
            value = min;
        else if( value > max )
            value = max;
        else
            value = ((value-min)/inc)*inc+min;
        qDebug() << "value=" << value;
        // debugROI("OffsetX");
        // debugROI("OffsetY");
        // debugROI("Width");
        // debugROI("Height");

        // m_acquisitionWorker->Stop();
        // node->SetValue(value);
        // m_acquisitionWorker->Start();
    }
    catch (const std::exception& e)
    {
        qDebug() << e.what();
    }
}

void Camera::setOffsetY(int64_t value)
{

}

void Camera::setWidth(int64_t value)
{
    try
    {
        auto node = m_device->RemoteNodeMap()->FindNode<peak::core::nodes::IntegerNode>("Width");
        auto min = node->Minimum();
        auto max = node->Maximum();
        auto inc = node->Increment();
        if( value < min )
            value = min;
        else if( value > max )
            value = max;
        else
            value = ((value-min)/inc)*inc+min;
        qDebug() << "value=" << value;

        // debugAllParams();
        // m_acquisitionWorker->Stop();
        // CloseDevice();
        // node->SetValue(value);
        // OpenDevice();
        // m_acquisitionWorker->Start();
    }
    catch (const std::exception& e)
    {
        qDebug() << e.what();
    }
}

void Camera::setHeight(int64_t value)
{

}

void Camera::OpenDevice()
{
    m_device = std::make_unique<Device>();
}

void Camera::CloseDevice()
{
    try
    {
        if (m_device)
        {
            // if device was opened, try to stop acquisition
            m_device->StopAcquisition();
            m_device = nullptr;
        }
    }
    catch (const std::exception& e)
    {
        QMessageBox::information(m_mainWindow, "Exception", e.what(), QMessageBox::Ok);
    }
}

// void Camera::CreateAutoFeatures()
// {
//     m_autoFeatures = std::make_shared<AutoFeatures>(m_device->RemoteNodeMap());
//     m_autoFeatures->RegisterGainCallback([&] { emit AutoGainFinished();});
//     m_autoFeatures->RegisterExposureCallback([&] { emit AutoExposureFinished();});
//     m_autoFeatures->RegisterWhiteBalanceCallback([&] { emit AutoBalanceWhiteFinished();});

//     connect(this, &MainWindow::AutoGainFinished, this, [this](){
//         m_groupGainAuto->button(0)->setChecked(true);
//         m_controlGain->setEnabled(true);
//     });
//     connect(this, &MainWindow::AutoExposureFinished, this, [this](){
//         m_groupExposureAuto->button(0)->setChecked(true);
//         m_controlExposure->setEnabled(true);
//     });
//     connect(this, &MainWindow::AutoBalanceWhiteFinished, this, [this](){
//         m_groupBalanceWhiteAuto->button(0)->setChecked(true);
//     });
// }
