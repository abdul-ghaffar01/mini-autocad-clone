// src/tools/CircleTool.h
#pragma once
#include "BaseTool.h"
class CircleItem;

class CircleTool : public BaseTool
{
    Q_OBJECT
public:
    using BaseTool::BaseTool;
    void activate()   override;
    void deactivate() override;
    void mousePressEvent  (QGraphicsSceneMouseEvent *e) override;
    void mouseMoveEvent   (QGraphicsSceneMouseEvent *e) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *e) override;

private:
    CircleItem *m_preview = nullptr;
    QPointF     m_center;
    bool        m_drawing = false;
};
