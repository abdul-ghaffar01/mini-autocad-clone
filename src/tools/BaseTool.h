// src/tools/BaseTool.h
#pragma once
#include <QObject>
#include <QGraphicsSceneMouseEvent>
#include <QKeyEvent>

class Scene;
class Canvas;

class BaseTool : public QObject
{
    Q_OBJECT

public:
    explicit BaseTool(Scene *scene, Canvas *canvas, QObject *parent = nullptr)
        : QObject(parent), m_scene(scene), m_canvas(canvas) {}

    virtual ~BaseTool() = default;

    virtual void activate()   {}
    virtual void deactivate() {}

    virtual void mousePressEvent  (QGraphicsSceneMouseEvent *e) { Q_UNUSED(e) }
    virtual void mouseMoveEvent   (QGraphicsSceneMouseEvent *e) { Q_UNUSED(e) }
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *e) { Q_UNUSED(e) }
    virtual void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *e) { Q_UNUSED(e) }
    virtual void keyPressEvent    (QKeyEvent *e)                { Q_UNUSED(e) }

    void setSnapEnabled(bool v) { m_snapEnabled = v; }

protected:
    QPointF snap(QPointF p) const;

    Scene  *m_scene       = nullptr;
    Canvas *m_canvas      = nullptr;
    bool    m_snapEnabled = true;
};
