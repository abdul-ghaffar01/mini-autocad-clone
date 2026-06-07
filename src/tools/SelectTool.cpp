// src/tools/SelectTool.cpp
#include "SelectTool.h"
#include "../Canvas.h"
#include <QGraphicsView>
#include <QCursor>

void SelectTool::activate()
{
    m_canvas->setDragMode(QGraphicsView::RubberBandDrag);
    m_canvas->setCursor(Qt::ArrowCursor);
}

void SelectTool::deactivate()
{
    m_canvas->setDragMode(QGraphicsView::NoDrag);
}

void SelectTool::mousePressEvent(QGraphicsSceneMouseEvent *e)
{
    Q_UNUSED(e)
    // rubber-band drag handled by QGraphicsView itself
}
