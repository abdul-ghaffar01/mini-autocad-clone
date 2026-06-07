// src/tools/SelectTool.h
#pragma once
#include "BaseTool.h"

class SelectTool : public BaseTool
{
    Q_OBJECT
public:
    using BaseTool::BaseTool;
    void activate()   override;
    void deactivate() override;
    void mousePressEvent(QGraphicsSceneMouseEvent *e) override;
};
