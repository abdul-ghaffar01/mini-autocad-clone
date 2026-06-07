// src/ToolManager.h
#pragma once
#include <QObject>
#include <QMap>

class BaseTool;
class Scene;
class Canvas;
class QUndoStack;

class ToolManager : public QObject
{
    Q_OBJECT
public:
    explicit ToolManager(Scene *scene, Canvas *canvas,
                         QUndoStack *undoStack, QObject *parent = nullptr);
    ~ToolManager();

    void setActiveTool(int toolId);
    void setSnapEnabled(bool v);

    int activeToolId() const { return m_activeId; }

private:
    Scene      *m_scene    = nullptr;
    Canvas     *m_canvas   = nullptr;
    QUndoStack *m_undo     = nullptr;
    BaseTool   *m_active   = nullptr;
    int         m_activeId = -1;

    QMap<int, BaseTool*> m_tools;
};
