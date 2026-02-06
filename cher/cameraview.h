#ifndef CAMERAVIEW_H
#define CAMERAVIEW_H

#include "camerascene.h"
#include <QGraphicsView>

class CameraView : public QObject
{
    Q_OBJECT
public:
    explicit CameraView();
    void setGraphicsView(QGraphicsView *graphicsView = nullptr);
    void setFixedWidth(int w);
    void setFixedHeight(int h);

    std::shared_ptr<CameraScene> scene() const;

    QGraphicsView *m_view;
private:
    std::shared_ptr<CameraScene> m_scene;

public slots:
    void imageReceived(QImage image, unsigned int iterator, unsigned long long timestamp, unsigned long long timestampDelta);
};

#endif // CAMERAVIEW_H
