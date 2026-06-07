// src/Canvas.cpp
#include "Canvas.h"
#include "Scene.h"
#include <QMouseEvent>
#include <QWheelEvent>
#include <QScrollBar>
#include <QApplication>

Canvas::Canvas(Scene *scene, QWidget *parent)
    : QGraphicsView(scene, parent)
    , m_scene(scene)
{
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setDragMode(QGraphicsView::NoDrag);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorViewCenter);
    setMouseTracking(true);
    setFrameStyle(QFrame::NoFrame);
    setFocusPolicy(Qt::StrongFocus);

    // Initial view centred on origin
    centerOn(0, 0);
}

void Canvas::zoomBy(double factor)
{
    double newZoom = m_zoom * factor;
    if (newZoom < 0.05 || newZoom > 50.0) return;
    m_zoom = newZoom;
    scale(factor, factor);
    emit zoomChanged(m_zoom);
}

void Canvas::fitAll()
{
    QRectF bounds = m_scene->itemsBoundingRect();
    if (bounds.isEmpty())
        bounds = QRectF(-200, -200, 400, 400);
    fitInView(bounds.adjusted(-40,-40,40,40), Qt::KeepAspectRatio);
    m_zoom = transform().m11();
    emit zoomChanged(m_zoom);
}

void Canvas::mouseMoveEvent(QMouseEvent *event)
{
    QPointF scenePos = mapToScene(event->pos());
    emit cursorMoved(m_scene->snapPoint(scenePos));

    if (m_panning) {
        QPoint delta = event->pos() - m_panStart;
        m_panStart   = event->pos();
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        return;
    }

    QGraphicsView::mouseMoveEvent(event);
}

void Canvas::wheelEvent(QWheelEvent *event)
{
    if (event->angleDelta().y() > 0) zoomBy(1.15);
    else                              zoomBy(1.0 / 1.15);
}

void Canvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton || (m_spaceHeld && event->button() == Qt::LeftButton)) {
        m_panning  = true;
        m_panStart = event->pos();
        setCursor(Qt::ClosedHandCursor);
        return;
    }
    QGraphicsView::mousePressEvent(event);
}

void Canvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_panning) {
        m_panning = false;
        setCursor(m_spaceHeld ? Qt::OpenHandCursor : Qt::ArrowCursor);
        return;
    }
    QGraphicsView::mouseReleaseEvent(event);
}

void Canvas::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space && !event->isAutoRepeat()) {
        m_spaceHeld = true;
        setCursor(Qt::OpenHandCursor);
    }
    QGraphicsView::keyPressEvent(event);
}

void Canvas::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space && !event->isAutoRepeat()) {
        m_spaceHeld = false;
        if (!m_panning) setCursor(Qt::ArrowCursor);
    }
    QGraphicsView::keyReleaseEvent(event);
}
