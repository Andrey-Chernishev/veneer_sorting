#ifndef CAMERASCENE_H
#define CAMERASCENE_H

#include <QGraphicsScene>
#include <QPainter>
#include <QWidget>
#include <QImage>
#include <QRect>
#include <QMutex>

class CameraScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit CameraScene(QWidget* parent = nullptr);
    void setImage(QImage image);

private:
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    QMutex m_mutex{};
    QImage m_image;
};

#endif // CAMERASCENE_H
