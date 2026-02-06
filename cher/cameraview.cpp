#include "cameraview.h"
#include <QGraphicsView>
#include <QDebug>
#include <QGraphicsRectItem>

CameraView::CameraView()
    : m_view(nullptr),
    m_scene(std::make_shared<CameraScene>())
{
}

void CameraView::setGraphicsView(QGraphicsView *graphicsView)
{
    if( m_view != nullptr )
        m_view->setScene(nullptr);
    m_view = graphicsView;
    if( m_view != nullptr )
    {
        m_view->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        m_view->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        m_view->setScene(m_scene.get());
    }
}

void CameraView::setFixedWidth(int w)
{
    if( m_view != nullptr )
        m_view->setFixedWidth(w);
}

void CameraView::setFixedHeight(int h)
{
    if( m_view != nullptr )
        m_view->setFixedHeight(h);
}

std::shared_ptr<CameraScene> CameraView::scene() const
{
    return m_scene;
}

void CameraView::imageReceived(QImage image, unsigned int iterator, unsigned long long timestamp, unsigned long long timestampDelta)
{
    if( m_view == nullptr ) return;
    m_scene->setSceneRect(image.rect());
    // m_view->fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);

    m_scene->setImage(std::move(image));
}
