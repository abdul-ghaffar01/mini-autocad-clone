// src/tools/TextTool.cpp
#include "TextTool.h"
#include "../Scene.h"
#include "../Canvas.h"
#include "../items/TextItem.h"
#include <QGraphicsSceneMouseEvent>
#include <QInputDialog>

void TextTool::activate()
{
    m_canvas->setDragMode(QGraphicsView::NoDrag);
    m_canvas->setCursor(Qt::IBeamCursor);
}

void TextTool::deactivate()
{
    m_canvas->setCursor(Qt::ArrowCursor);
}

void TextTool::mousePressEvent(QGraphicsSceneMouseEvent *e)
{
    if (e->button() != Qt::LeftButton) return;
    QPointF pt = snap(e->scenePos());

    bool ok;
    QString text = QInputDialog::getText(
        m_canvas, "Add Text", "Enter label:", QLineEdit::Normal, "Label", &ok);
    if (ok && !text.trimmed().isEmpty()) {
        auto *item = new TextItem(text, pt);
        m_scene->addItem(item);
    }
}
