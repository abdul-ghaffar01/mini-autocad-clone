// src/ToolManager.cpp
#include "ToolManager.h"
#include "Scene.h"
#include "Canvas.h"
#include "tools/BaseTool.h"
#include "tools/SelectTool.h"
#include "tools/LineTool.h"
#include "tools/RectTool.h"
#include "tools/CircleTool.h"
#include "tools/EllipseTool.h"
#include "tools/PolylineTool.h"
#include "tools/TextTool.h"

ToolManager::ToolManager(Scene *scene, Canvas *canvas,
                         QUndoStack *undoStack, QObject *parent)
    : QObject(parent)
    , m_scene(scene)
    , m_canvas(canvas)
    , m_undo(undoStack)
{
    m_tools[0] = new SelectTool  (scene, canvas, this);
    m_tools[1] = new LineTool    (scene, canvas, this);
    m_tools[2] = new RectTool    (scene, canvas, this);
    m_tools[3] = new CircleTool  (scene, canvas, this);
    m_tools[4] = new EllipseTool (scene, canvas, this);
    m_tools[5] = new PolylineTool(scene, canvas, this);
    m_tools[6] = new TextTool    (scene, canvas, this);

    // Wire scene mouse events to active tool
    connect(scene, &Scene::mousePressed,
            this, [this](QGraphicsSceneMouseEvent *e){
                if (m_active) m_active->mousePressEvent(e);
            });
    connect(scene, &Scene::mouseMoved,
            this, [this](QGraphicsSceneMouseEvent *e){
                if (m_active) m_active->mouseMoveEvent(e);
            });
    connect(scene, &Scene::mouseReleased,
            this, [this](QGraphicsSceneMouseEvent *e){
                if (m_active) m_active->mouseReleaseEvent(e);
            });
    connect(scene, &Scene::mouseDoubleClicked,
            this, [this](QGraphicsSceneMouseEvent *e){
                if (m_active) m_active->mouseDoubleClickEvent(e);
            });
    connect(scene, &Scene::keyPressed,
            this, [this](QKeyEvent *e){
                if (m_active) m_active->keyPressEvent(e);
            });
}

ToolManager::~ToolManager() = default;

void ToolManager::setActiveTool(int toolId)
{
    if (m_active) m_active->deactivate();
    m_activeId = toolId;
    m_active   = m_tools.value(toolId, nullptr);
    if (m_active) m_active->activate();
}

void ToolManager::setSnapEnabled(bool v)
{
    for (auto *tool : m_tools) tool->setSnapEnabled(v);
}
