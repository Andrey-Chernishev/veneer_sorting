#include "cameraview.h"
#include <QGraphicsView>

CameraView::CameraView(QGraphicsView *graphicsView, QWidget *parent)
    : QWidget(parent),
    m_view(graphicsView)
{
    m_scene = new CameraScene();
    m_view->setScene(m_scene);
}

void CameraView::setGraphicsView(QGraphicsView *graphicsView)
{
    if( m_view != nullptr )
        m_view->setScene(nullptr);
    m_view = graphicsView;
    if( m_view != nullptr )
        m_view->setScene(m_scene);
}

void CameraView::setFixedWidth(int w)
{
    m_view->setFixedWidth(w);
}

void CameraView::setFixedHeight(int h)
{
    m_view->setFixedHeight(h);
}

void CameraView::onImageReceived(QImage image)
{
    if( m_view == nullptr ) return;
    m_scene->setSceneRect(image.rect());
    m_view->fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);

    m_scene->setImage(std::move(image));
}
