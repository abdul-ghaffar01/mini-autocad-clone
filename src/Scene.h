// src/Scene.h
#pragma once
#include <QGraphicsScene>
#include <QUndoStack>
#include <QJsonObject>
#include <QGraphicsSceneMouseEvent>
#include <QKeyEvent>

class Scene : public QGraphicsScene
{
    Q_OBJECT

public:
    explicit Scene(QUndoStack *undoStack, QObject *parent = nullptr);

    // Grid
    void setGridVisible(bool v);
    bool isGridVisible() const { return m_gridVisible; }
    void setGridSize(double size);
    double gridSize() const { return m_gridSize; }

    // Snap
    QPointF snapPoint(QPointF raw) const;

    // Item management
    void deleteSelectedItems();
    void clearAll();
    void selectAll();

    // Serialization
    QJsonObject toJson() const;
    void fromJson(const QJsonObject &obj);

    QUndoStack *undoStack() const { return m_undoStack; }

signals:
    void selectionChanged();
    void mousePressed      (QGraphicsSceneMouseEvent *e);
    void mouseMoved        (QGraphicsSceneMouseEvent *e);
    void mouseReleased     (QGraphicsSceneMouseEvent *e);
    void mouseDoubleClicked(QGraphicsSceneMouseEvent *e);
    void keyPressed        (QKeyEvent *e);

protected:
    void drawBackground         (QPainter *painter, const QRectF &rect) override;
    void mousePressEvent        (QGraphicsSceneMouseEvent *e) override;
    void mouseMoveEvent         (QGraphicsSceneMouseEvent *e) override;
    void mouseReleaseEvent      (QGraphicsSceneMouseEvent *e) override;
    void mouseDoubleClickEvent  (QGraphicsSceneMouseEvent *e) override;
    void keyPressEvent          (QKeyEvent *e) override;

private:
    QUndoStack *m_undoStack  = nullptr;
    bool        m_gridVisible = true;
    double      m_gridSize    = 20.0;
};
