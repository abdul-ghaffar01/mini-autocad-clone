// src/tools/LineTool.cpp
#include "LineTool.h"
#include "../Scene.h"
#include "../Canvas.h"
#include "../items/LineItem.h"
#include <QGraphicsSceneMouseEvent>
#include <QCursor>

void LineTool::activate()
{
    m_canvas->setDragMode(QGraphicsView::NoDrag);
    m_canvas->setCursor(Qt::CrossCursor);
}

void LineTool::deactivate()
{
    if (m_preview) { m_scene->removeItem(m_preview); delete m_preview; m_preview = nullptr; }
    m_drawing = false;
}

void LineTool::mousePressEvent(QGraphicsSceneMouseEvent *e)
{
    if (e->button() != Qt::LeftButton) return;
    m_start   = snap(e->scenePos());
    m_preview = new LineItem(QLineF(m_start, m_start));
    m_scene->addItem(m_preview);
    m_drawing = true;
}

void LineTool::mouseMoveEvent(QGraphicsSceneMouseEvent *e)
{
    if (!m_drawing || !m_preview) return;
    m_preview->setLine(QLineF(m_start, snap(e->scenePos())));
}

void LineTool::mouseReleaseEvent(QGraphicsSceneMouseEvent *e)
{
    if (!m_drawing || !m_preview) return;
    QPointF end = snap(e->scenePos());
    if (QLineF(m_start, end).length() < 2.0) {
        m_scene->removeItem(m_preview);
        delete m_preview;
    }
    m_preview = nullptr;
    m_drawing = false;
}
