// src/tools/BaseTool.cpp  (snap helper)
#include "BaseTool.h"
#include "../Scene.h"

QPointF BaseTool::snap(QPointF p) const
{
    if (!m_snapEnabled) return p;
    return m_scene->snapPoint(p);
}
