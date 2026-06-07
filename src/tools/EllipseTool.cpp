// src/tools/EllipseTool.cpp
#include "EllipseTool.h"
#include "../Scene.h"
#include "../Canvas.h"
#include "../items/EllipseItem.h"
#include <QGraphicsSceneMouseEvent>

void EllipseTool::activate()
{
    m_canvas->setDragMode(QGraphicsView::NoDrag);
    m_canvas->setCursor(Qt::CrossCursor);
}

void EllipseTool::deactivate()
{
    if (m_preview) { m_scene->removeItem(m_preview); delete m_preview; m_preview = nullptr; }
    m_drawing = false;
}

void EllipseTool::mousePressEvent(QGraphicsSceneMouseEvent *e)
{
    if (e->button() != Qt::LeftButton) return;
    m_start   = snap(e->scenePos());
    m_preview = new EllipseItem(QRectF(m_start, QSizeF(0, 0)));
    m_scene->addItem(m_preview);
    m_drawing = true;
}

void EllipseTool::mouseMoveEvent(QGraphicsSceneMouseEvent *e)
{
    if (!m_drawing || !m_preview) return;
    QPointF cur = snap(e->scenePos());
    m_preview->setRect(QRectF(m_start, cur).normalized());
}

void EllipseTool::mouseReleaseEvent(QGraphicsSceneMouseEvent *e)
{
    if (!m_drawing || !m_preview) return;
    QPointF cur = snap(e->scenePos());
    QRectF r    = QRectF(m_start, cur).normalized();
    if (r.width() < 2 || r.height() < 2) {
        m_scene->removeItem(m_preview); delete m_preview;
    }
    m_preview = nullptr;
    m_drawing = false;
}
