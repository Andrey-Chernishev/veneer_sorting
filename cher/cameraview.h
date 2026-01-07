#ifndef CAMERAVIEW_H
#define CAMERAVIEW_H

#include "camerascene.h"
#include <QGraphicsView>

class CameraView : public QWidget
{
    Q_OBJECT
public:
    explicit CameraView(QGraphicsView *graphicsView, QWidget *parent = nullptr);
    void setGraphicsView(QGraphicsView *graphicsView = nullptr);
    void setFixedWidth(int w);
    void setFixedHeight(int h);

private:
    CameraScene *m_scene;
    QGraphicsView *m_view;

public slots:
    void onImageReceived(QImage image);
};

#endif // CAMERAVIEW_H
