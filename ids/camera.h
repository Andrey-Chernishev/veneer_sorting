/*!
 * \file    camera.h
 * \author  IDS Imaging Development Systems GmbH
 * \date    2022-06-01
 * \since   1.1.6
 *
 * \brief   The Camera class is used to configure, start and stop the camera's
 *          image acquisition.
 *
 * \version 1.0.1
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

#ifndef CAMERA_H
#define CAMERA_H

#include "acquisitionworker.h"
#include "imageconverterworker.h"

#include <peak/data_stream/peak_data_stream.hpp>
#include <peak/device/peak_device.hpp>
#include <peak/device/peak_device_descriptor.hpp>
#include <peak/node_map/peak_node_map.hpp>

#include <QGraphicsView>
#include <QImage>
#include <QObject>
#include <QThread>

#include <string>

#include "cher/cameraview.h"

enum AcquisitionType
{
    Freerun = 0,
    SoftwareTrigger,
    ContinousPwmTrigger,
    CountedBurstTrigger
};

class Camera : public QObject
{
    Q_OBJECT
public:
    explicit Camera();
    ~Camera();
    void openCamera(int index = -1);
    void closeCamera();
    void setGraphicsView(QGraphicsView *graphicsView=nullptr);
    template<typename T>
    T setIntParamUp(const char *name, T value);
    template<typename T>
    T setIntParamDown(const char *name, T value);

    void setExposure(double value);
    void setFrameRate(double value);
    void setCrop(QRect crop);
    void resetCrop();
    void updateCameraViewSize();

    template<typename T>
    void debugParamFull(std::shared_ptr<T> node);
    void debugParam(const char *name);
    void debugAllParams();

    std::string key();
    std::shared_ptr<peak::core::NodeMap> nodeMapRemoteDevice() const;

    void setBufferCountMinSequencer(int bufferCountMinSequencer);

    void loadUserSet(const std::string& userSet = "Default");
    void prepareAcquisition(AcquisitionType type = AcquisitionType::Freerun, int param = 0);
    bool startAcquisition();
    bool stopAcquisition();
    void enableSequencerConfiguration(bool mode);
    void enableSequencer(bool mode);
    void setGreenRect(QRect rect);

    std::shared_ptr<CameraView> m_cameraView;
    std::shared_ptr<QGraphicsRectItem> m_greenRectangle = nullptr;
    static const int greenLineHalfWidth = 2;

    const char *const strFrameRate = "AcquisitionFrameRate";
    const char *const strExposureTime = "ExposureTime";
    const char *const strGain = "Gain";
    const char *const strOffsetX = "OffsetX";
    const char *const strOffsetY = "OffsetY";
    const char *const strWidth = "Width";
    const char *const strHeight = "Height";

    QRect sensor() const;

    void setVirtualCrop(const QRect &newVirtualCrop);

    QRect virtualCrop() const;

signals:
    void counterReceived(const unsigned int, const unsigned int);
    void error(QString message);

public slots:
    void imageReceived(QImage image, unsigned int iterator, unsigned long long timestamp, unsigned long long timestampDelta);
    void onCounterReceived(unsigned int, unsigned int);
    void softwareTrigger();

private:
    inline auto getFrameRateNode() {return m_nodeMapRemoteDevice->FindNode<peak::core::nodes::FloatNode>(strFrameRate);}
    inline auto getExposureNode()  {return m_nodeMapRemoteDevice->FindNode<peak::core::nodes::FloatNode>(strExposureTime);}
    inline auto getGainNode()      {return m_nodeMapRemoteDevice->FindNode<peak::core::nodes::FloatNode>(strGain);}
    inline auto getOffsetXNode()   {return m_nodeMapRemoteDevice->FindNode<peak::core::nodes::IntegerNode>(strOffsetX);}
    inline auto getOffsetYNode()   {return m_nodeMapRemoteDevice->FindNode<peak::core::nodes::IntegerNode>(strOffsetY);}
    inline auto getWidthNode()     {return m_nodeMapRemoteDevice->FindNode<peak::core::nodes::IntegerNode>(strWidth);}
    inline auto getHeightNode()    {return m_nodeMapRemoteDevice->FindNode<peak::core::nodes::IntegerNode>(strHeight);}

    static int m_instances;
    QRect m_sensor;      // Физический размер матрицы камеры
    QRect m_realCrop;    // Координаты и размеры ROI - реально получаемой из камеры картинки (кратны .Increment(), часто чуть шире, чем нужно)
    QRect m_virtualCrop; // Координаты и размеры нужного кропа на сенсоре
    QRect m_image;       // Координаты и размеры нужной картинки внутри получаемого кропа (m_realCrop, использовать при обработке чистовой картинки)

    std::shared_ptr<peak::core::Device> m_device;
    std::shared_ptr<peak::core::DataStream> m_dataStream;
    std::shared_ptr<peak::core::NodeMap> m_nodeMapRemoteDevice;

    AcquisitionWorker* m_acquisitionWorker;
    QThread m_acquisitionThread;
    ImageConverterWorker* m_converterWorker;
    QThread m_converterThread;

    int m_bufferCountMinSequencer = 8;
    bool m_acquisitionStarted;
    std::shared_ptr<peak::core::nodes::EnumerationNode> m_triggerSelectorNode;
    std::string m_triggerSelectorEntry;
    std::shared_ptr<peak::core::nodes::CommandNode> m_triggerNode;
};

#endif // CAMERA_H
