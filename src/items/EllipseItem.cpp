// src/items/EllipseItem.cpp
#include "EllipseItem.h"
#include <QPen>
#include <QBrush>

EllipseItem::EllipseItem(QRectF rect, QGraphicsItem *parent)
    : QGraphicsEllipseItem(rect, parent)
{
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setPen(QPen(QColor(0xCBA6F7), 2));
    setBrush(QBrush(QColor(0xCBA6F7).darker(400).darker(200)));
}

QJsonObject EllipseItem::toJson() const
{
    QRectF r = rect();
    QPointF p = pos();
    return QJsonObject{
        {"type",   "ellipse"},
        {"x", r.x()}, {"y", r.y()},
        {"w", r.width()}, {"h", r.height()},
        {"px", p.x()}, {"py", p.y()},
        {"stroke", pen().color().name()},
        {"fill",   brush().color().name()},
        {"width",  pen().widthF()},
        {"style",  static_cast<int>(pen().style())}
    };
}

EllipseItem *EllipseItem::fromJson(const QJsonObject &obj)
{
    QRectF r(obj["x"].toDouble(), obj["y"].toDouble(),
             obj["w"].toDouble(), obj["h"].toDouble());
    auto *item = new EllipseItem(r);
    QPen pen(QColor(obj["stroke"].toString()), obj["width"].toDouble());
    pen.setStyle(static_cast<Qt::PenStyle>(obj["style"].toInt()));
    item->setPen(pen);
    item->setBrush(QBrush(QColor(obj["fill"].toString())));
    item->setPos(obj["px"].toDouble(), obj["py"].toDouble());
    return item;
}
