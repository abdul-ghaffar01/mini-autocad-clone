// src/tools/CircleTool.cpp
#include "CircleTool.h"
#include "../Scene.h"
#include "../Canvas.h"
#include "../items/CircleItem.h"
#include <QGraphicsSceneMouseEvent>
#include <cmath>

void CircleTool::activate()
{
    m_canvas->setDragMode(QGraphicsView::NoDrag);
    m_canvas->setCursor(Qt::CrossCursor);
}

void CircleTool::deactivate()
{
    if (m_preview) { m_scene->removeItem(m_preview); delete m_preview; m_preview = nullptr; }
    m_drawing = false;
}

void CircleTool::mousePressEvent(QGraphicsSceneMouseEvent *e)
{
    if (e->button() != Qt::LeftButton) return;
    m_center  = snap(e->scenePos());
    m_preview = new CircleItem(m_center, 1.0);
    m_scene->addItem(m_preview);
    m_drawing = true;
}

void CircleTool::mouseMoveEvent(QGraphicsSceneMouseEvent *e)
{
    if (!m_drawing || !m_preview) return;
    QPointF cur = snap(e->scenePos());
    double r = std::hypot(cur.x() - m_center.x(), cur.y() - m_center.y());
    if (r < 1.0) r = 1.0;
    m_preview->setRect(QRectF(m_center.x()-r, m_center.y()-r, r*2, r*2));
}

void CircleTool::mouseReleaseEvent(QGraphicsSceneMouseEvent *e)
{
    if (!m_drawing || !m_preview) return;
    QPointF cur = snap(e->scenePos());
    double r = std::hypot(cur.x() - m_center.x(), cur.y() - m_center.y());
    if (r < 2.0) { m_scene->removeItem(m_preview); delete m_preview; }
    m_preview = nullptr;
    m_drawing = false;
}
