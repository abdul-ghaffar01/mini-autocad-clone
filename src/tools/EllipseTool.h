// src/tools/EllipseTool.h
#pragma once
#include "BaseTool.h"
class EllipseItem;

class EllipseTool : public BaseTool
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
    EllipseItem *m_preview = nullptr;
    QPointF      m_start;
    bool         m_drawing = false;
};
