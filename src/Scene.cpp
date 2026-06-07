// src/Scene.cpp
#include "Scene.h"
#include "items/LineItem.h"
#include "items/RectItem.h"
#include "items/CircleItem.h"
#include "items/EllipseItem.h"
#include "items/PolylineItem.h"
#include "items/TextItem.h"
#include <QPainter>
#include <QGraphicsItem>
#include <QJsonArray>
#include <cmath>

Scene::Scene(QUndoStack *undoStack, QObject *parent)
    : QGraphicsScene(parent)
    , m_undoStack(undoStack)
{
    setSceneRect(-5000, -5000, 10000, 10000);
    setBackgroundBrush(QColor(0x1E1E2E));

    // Forward internal selection changed signal
    connect(this, &QGraphicsScene::selectionChanged, this, &Scene::selectionChanged);
}

void Scene::setGridVisible(bool v)
{
    m_gridVisible = v;
    update();
}

void Scene::setGridSize(double size)
{
    m_gridSize = size;
    update();
}

QPointF Scene::snapPoint(QPointF raw) const
{
    if (!m_gridVisible) return raw;
    double x = std::round(raw.x() / m_gridSize) * m_gridSize;
    double y = std::round(raw.y() / m_gridSize) * m_gridSize;
    return { x, y };
}

void Scene::deleteSelectedItems()
{
    auto sel = selectedItems();
    for (auto *item : sel) {
        removeItem(item);
        delete item;
    }
}

void Scene::clearAll()
{
    clear();
}

void Scene::selectAll()
{
    for (auto *item : items())
        item->setSelected(true);
}

// ── Background Grid ────────────────────────────────────────────────────────────
void Scene::drawBackground(QPainter *painter, const QRectF &rect)
{
    QGraphicsScene::drawBackground(painter, rect);
    if (!m_gridVisible) return;

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, false);

    // Minor grid lines
    QPen minorPen(QColor(0x313244), 0);
    painter->setPen(minorPen);

    double left   = std::floor(rect.left()   / m_gridSize) * m_gridSize;
    double top    = std::floor(rect.top()    / m_gridSize) * m_gridSize;
    double right  = std::ceil (rect.right()  / m_gridSize) * m_gridSize;
    double bottom = std::ceil (rect.bottom() / m_gridSize) * m_gridSize;

    for (double x = left; x <= right; x += m_gridSize)
        painter->drawLine(QLineF(x, top, x, bottom));
    for (double y = top; y <= bottom; y += m_gridSize)
        painter->drawLine(QLineF(left, y, right, y));

    // Major grid lines (every 5 cells)
    double major = m_gridSize * 5.0;
    QPen majorPen(QColor(0x45475A), 0);
    painter->setPen(majorPen);

    double ml = std::floor(rect.left()   / major) * major;
    double mt = std::floor(rect.top()    / major) * major;
    double mr = std::ceil (rect.right()  / major) * major;
    double mb = std::ceil (rect.bottom() / major) * major;

    for (double x = ml; x <= mr; x += major)
        painter->drawLine(QLineF(x, mt, x, mb));
    for (double y = mt; y <= mb; y += major)
        painter->drawLine(QLineF(ml, y, mr, y));

    // Origin cross
    QPen originPen(QColor(0x585B70), 0);
    painter->setPen(originPen);
    painter->drawLine(QLineF(rect.left(), 0, rect.right(), 0));
    painter->drawLine(QLineF(0, rect.top(), 0, rect.bottom()));

    painter->restore();
}

// ── Serialization ─────────────────────────────────────────────────────────────
QJsonObject Scene::toJson() const
{
    QJsonArray arr;
    for (auto *item : items()) {
        QJsonObject obj;
        if (auto *li = qgraphicsitem_cast<LineItem*>(item))
            obj = li->toJson();
        else if (auto *ri = qgraphicsitem_cast<RectItem*>(item))
            obj = ri->toJson();
        else if (auto *ci = qgraphicsitem_cast<CircleItem*>(item))
            obj = ci->toJson();
        else if (auto *ei = qgraphicsitem_cast<EllipseItem*>(item))
            obj = ei->toJson();
        else if (auto *pi = qgraphicsitem_cast<PolylineItem*>(item))
            obj = pi->toJson();
        else if (auto *ti = qgraphicsitem_cast<TextItem*>(item))
            obj = ti->toJson();
        if (!obj.isEmpty()) arr.append(obj);
    }
    return QJsonObject{{"items", arr}};
}

// ── Event forwarding ──────────────────────────────────────────────────────────
void Scene::mousePressEvent(QGraphicsSceneMouseEvent *e)
{
    emit mousePressed(e);
    if (!e->isAccepted())
        QGraphicsScene::mousePressEvent(e);
}

void Scene::mouseMoveEvent(QGraphicsSceneMouseEvent *e)
{
    emit mouseMoved(e);
    QGraphicsScene::mouseMoveEvent(e);
}

void Scene::mouseReleaseEvent(QGraphicsSceneMouseEvent *e)
{
    emit mouseReleased(e);
    if (!e->isAccepted())
        QGraphicsScene::mouseReleaseEvent(e);
}

void Scene::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *e)
{
    emit mouseDoubleClicked(e);
    QGraphicsScene::mouseDoubleClickEvent(e);
}

void Scene::keyPressEvent(QKeyEvent *e)
{
    emit keyPressed(e);
    QGraphicsScene::keyPressEvent(e);
}

void Scene::fromJson(const QJsonObject &obj)
{
    clearAll();
    QJsonArray arr = obj["items"].toArray();
    for (const auto &val : arr) {
        QJsonObject o = val.toObject();
        QString type = o["type"].toString();
        QGraphicsItem *item = nullptr;
        if (type == "line")     item = LineItem::fromJson(o);
        else if (type == "rect")     item = RectItem::fromJson(o);
        else if (type == "circle")   item = CircleItem::fromJson(o);
        else if (type == "ellipse")  item = EllipseItem::fromJson(o);
        else if (type == "polyline") item = PolylineItem::fromJson(o);
        else if (type == "text")     item = TextItem::fromJson(o);
        if (item) addItem(item);
    }
}
