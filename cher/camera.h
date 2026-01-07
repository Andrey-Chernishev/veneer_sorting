#ifndef CAMERA_H
#define CAMERA_H

#include "cameraview.h"
#include <QMainWindow>
#include <QThread>
#include "ids/autofeatures.h"
#include "ids/device.h"
#include "cher/acquisitionworker.h"
#include "cher/inifile.h"

class Camera
{
public:
    Camera();
    ~Camera();
    template<typename T>
    void debugParamFull(std::shared_ptr<T> node);
    void debugParam(const char *name);
    void debugAllParams();
    bool init(QMainWindow *mainWindow, QGraphicsView *graphicsView, IniFile &iniFile);
    void setGraphicsView(QGraphicsView *graphicsView=nullptr);
    // void updateViewSize();
    // size_t getImageWidth() const;
    // size_t getImageHeight() const;
    void setExposure(double value);
    void setFrameRate(double value);
    void setOffsetX(int64_t value);
    void setOffsetY(int64_t value);
    void setWidth(int64_t value);
    void setHeight(int64_t value);

private:
    QMainWindow *m_mainWindow;
    std::unique_ptr<Device> m_device;
    std::shared_ptr<AutoFeatures> m_autoFeatures;
    CameraView* m_cameraView{};
    AcquisitionWorker* m_acquisitionWorker{};
    QThread m_acquisitionThread{};
    QTimer* m_updateTimer{};
    void OpenDevice();
    void CloseDevice();
    // void CreateAutoFeatures();

signals:
    // void AutoExposureFinished();
    // void AutoGainFinished();
    void AutoBalanceWhiteFinished();
};

#endif // CAMERA_H
