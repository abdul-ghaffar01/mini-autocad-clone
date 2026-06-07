// src/tools/PolylineTool.cpp
#include "PolylineTool.h"
#include "../Scene.h"
#include "../Canvas.h"
#include "../items/PolylineItem.h"
#include <QGraphicsSceneMouseEvent>
#include <QKeyEvent>

void PolylineTool::activate()
{
    m_canvas->setDragMode(QGraphicsView::NoDrag);
    m_canvas->setCursor(Qt::CrossCursor);
}

void PolylineTool::deactivate()
{
    if (m_preview) {
        if (m_preview->points().size() < 2) {
            m_scene->removeItem(m_preview);
            delete m_preview;
        }
        m_preview = nullptr;
    }
    m_drawing = false;
}

void PolylineTool::mousePressEvent(QGraphicsSceneMouseEvent *e)
{
    if (e->button() != Qt::LeftButton) return;

    QPointF pt = snap(e->scenePos());

    if (!m_drawing) {
        // Start new polyline with two points (second tracks mouse)
        m_preview = new PolylineItem({pt, pt}, false);
        m_scene->addItem(m_preview);
        m_drawing = true;
    } else {
        // Confirm current point, add next (tracking) point
        m_preview->addPoint(pt);
    }
}

void PolylineTool::mouseMoveEvent(QGraphicsSceneMouseEvent *e)
{
    if (!m_drawing || !m_preview) return;
    m_preview->updateLastPoint(snap(e->scenePos()));
}

void PolylineTool::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *e)
{
    if (!m_drawing) return;
    // Close on double-click with Shift, open otherwise
    finish(e->modifiers() & Qt::ShiftModifier);
}

void PolylineTool::keyPressEvent(QKeyEvent *e)
{
    if (!m_drawing) return;
    if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter)
        finish(false);
    else if (e->key() == Qt::Key_C)
        finish(true);
    else if (e->key() == Qt::Key_Escape)
        deactivate();
}

void PolylineTool::finish(bool close)
{
    if (!m_preview) return;
    // Remove the trailing tracking point
    auto pts = m_preview->points();
    if (pts.size() > 1) pts.removeLast();
    if (pts.size() < 2) {
        m_scene->removeItem(m_preview);
        delete m_preview;
    } else {
        // Rebuild final item
        m_scene->removeItem(m_preview);
        delete m_preview;
        auto *final = new PolylineItem(pts, close);
        m_scene->addItem(final);
    }
    m_preview = nullptr;
    m_drawing = false;
}
