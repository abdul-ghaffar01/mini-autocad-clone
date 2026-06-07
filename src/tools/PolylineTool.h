// src/tools/PolylineTool.h
#pragma once
#include "BaseTool.h"
class PolylineItem;

class PolylineTool : public BaseTool
{
    Q_OBJECT
public:
    using BaseTool::BaseTool;
    void activate()   override;
    void deactivate() override;
    void mousePressEvent      (QGraphicsSceneMouseEvent *e) override;
    void mouseMoveEvent       (QGraphicsSceneMouseEvent *e) override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *e) override;
    void keyPressEvent        (QKeyEvent *e)                override;

private:
    void finish(bool close);

    PolylineItem *m_preview = nullptr;
    bool          m_drawing = false;
};
