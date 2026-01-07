#include "camerascene.h"

CameraScene::CameraScene(QWidget *parent)
    : QGraphicsScene(parent)
{
}

void CameraScene::setImage(QImage image)
{
    QMutexLocker lock{ &m_mutex };
    m_image = std::move(image);
    update();
}

void CameraScene::drawBackground(QPainter *painter, const QRectF &rect)
{
    QMutexLocker lock{ &m_mutex };
    painter->drawImage(0, 0, m_image);
}
