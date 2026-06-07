// src/items/CircleItem.cpp
#include "CircleItem.h"
#include <QPen>
#include <QBrush>

CircleItem::CircleItem(QPointF center, double radius, QGraphicsItem *parent)
    : QGraphicsEllipseItem(
          QRectF(center.x() - radius, center.y() - radius, radius*2, radius*2),
          parent)
{
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setPen(QPen(QColor(0xF38BA8), 2));
    setBrush(QBrush(QColor(0xF38BA8).darker(400).darker(200)));
}

QJsonObject CircleItem::toJson() const
{
    QRectF r = rect();
    QPointF c = mapToScene(r.center());
    return QJsonObject{
        {"type",   "circle"},
        {"cx",     c.x()}, {"cy", c.y()},
        {"radius", r.width() / 2.0},
        {"stroke", pen().color().name()},
        {"fill",   brush().color().name()},
        {"width",  pen().widthF()},
        {"style",  static_cast<int>(pen().style())}
    };
}

CircleItem *CircleItem::fromJson(const QJsonObject &obj)
{
    auto *item = new CircleItem(
        QPointF(obj["cx"].toDouble(), obj["cy"].toDouble()),
        obj["radius"].toDouble());
    QPen pen(QColor(obj["stroke"].toString()), obj["width"].toDouble());
    pen.setStyle(static_cast<Qt::PenStyle>(obj["style"].toInt()));
    item->setPen(pen);
    item->setBrush(QBrush(QColor(obj["fill"].toString())));
    return item;
}
