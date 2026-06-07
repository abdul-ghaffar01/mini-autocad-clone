// src/Canvas.h
#pragma once
#include <QGraphicsView>

class Scene;

class Canvas : public QGraphicsView
{
    Q_OBJECT

public:
    explicit Canvas(Scene *scene, QWidget *parent = nullptr);

    void zoomBy(double factor);
    void fitAll();
    double currentZoom() const { return m_zoom; }

signals:
    void cursorMoved(QPointF scenePos);
    void zoomChanged(double factor);

protected:
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    Scene  *m_scene     = nullptr;
    double  m_zoom      = 1.0;
    bool    m_panning   = false;
    bool    m_spaceHeld = false;
    QPoint  m_panStart;
};
