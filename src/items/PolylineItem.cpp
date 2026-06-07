// src/items/PolylineItem.cpp
#include "PolylineItem.h"
#include <QPen>
#include <QBrush>
#include <QJsonArray>

PolylineItem::PolylineItem(const QVector<QPointF> &points, bool closed, QGraphicsItem *parent)
    : QGraphicsPathItem(parent)
    , m_points(points)
    , m_closed(closed)
{
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setPen(QPen(QColor(0x89DCEB), 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    setBrush(m_closed ? QBrush(QColor(0x89DCEB).darker(400).darker(200)) : Qt::NoBrush);
    rebuildPath();
}

void PolylineItem::addPoint(QPointF pt)
{
    m_points.append(pt);
    rebuildPath();
}

void PolylineItem::updateLastPoint(QPointF pt)
{
    if (!m_points.isEmpty())
        m_points.last() = pt;
    rebuildPath();
}

void PolylineItem::close()
{
    m_closed = true;
    setBrush(QBrush(QColor(0x89DCEB).darker(400).darker(200)));
    rebuildPath();
}

void PolylineItem::rebuildPath()
{
    if (m_points.isEmpty()) { setPath({}); return; }
    QPainterPath path;
    path.moveTo(m_points[0]);
    for (int i = 1; i < m_points.size(); ++i)
        path.lineTo(m_points[i]);
    if (m_closed) path.closeSubpath();
    setPath(path);
}

QJsonObject PolylineItem::toJson() const
{
    QJsonArray pts;
    for (auto &p : m_points) pts.append(QJsonObject{{"x", p.x()}, {"y", p.y()}});
    return QJsonObject{
        {"type",   "polyline"},
        {"closed", m_closed},
        {"points", pts},
        {"stroke", pen().color().name()},
        {"fill",   brush().color().name()},
        {"width",  pen().widthF()},
        {"style",  static_cast<int>(pen().style())}
    };
}

PolylineItem *PolylineItem::fromJson(const QJsonObject &obj)
{
    QVector<QPointF> pts;
    for (auto v : obj["points"].toArray()) {
        auto o = v.toObject();
        pts.append({o["x"].toDouble(), o["y"].toDouble()});
    }
    bool closed = obj["closed"].toBool();
    auto *item = new PolylineItem(pts, closed);
    QPen pen(QColor(obj["stroke"].toString()), obj["width"].toDouble());
    pen.setStyle(static_cast<Qt::PenStyle>(obj["style"].toInt()));
    item->setPen(pen);
    item->setBrush(QBrush(QColor(obj["fill"].toString())));
    return item;
}
