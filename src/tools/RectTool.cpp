// src/tools/RectTool.cpp
#include "RectTool.h"
#include "../Scene.h"
#include "../Canvas.h"
#include "../items/RectItem.h"
#include <QGraphicsSceneMouseEvent>

void RectTool::activate()
{
    m_canvas->setDragMode(QGraphicsView::NoDrag);
    m_canvas->setCursor(Qt::CrossCursor);
}

void RectTool::deactivate()
{
    if (m_preview) { m_scene->removeItem(m_preview); delete m_preview; m_preview = nullptr; }
    m_drawing = false;
}

void RectTool::mousePressEvent(QGraphicsSceneMouseEvent *e)
{
    if (e->button() != Qt::LeftButton) return;
    m_start   = snap(e->scenePos());
    m_preview = new RectItem(QRectF(m_start, QSizeF(0,0)));
    m_scene->addItem(m_preview);
    m_drawing = true;
}

void RectTool::mouseMoveEvent(QGraphicsSceneMouseEvent *e)
{
    if (!m_drawing || !m_preview) return;
    QPointF cur = snap(e->scenePos());
    m_preview->setRect(QRectF(m_start, cur).normalized());
}

void RectTool::mouseReleaseEvent(QGraphicsSceneMouseEvent *e)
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
