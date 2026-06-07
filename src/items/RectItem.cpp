// src/items/RectItem.cpp
#include "RectItem.h"
#include <QPen>
#include <QBrush>

RectItem::RectItem(QRectF rect, QGraphicsItem *parent)
    : QGraphicsRectItem(rect, parent)
{
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setPen(QPen(QColor(0xF9E2AF), 2));
    setBrush(QBrush(QColor(0xF9E2AF).darker(400).darker(150)));
}

QJsonObject RectItem::toJson() const
{
    QRectF r = rect();
    auto p = pos();
    return QJsonObject{
        {"type",   "rect"},
        {"x", r.x()}, {"y", r.y()},
        {"w", r.width()}, {"h", r.height()},
        {"px", p.x()}, {"py", p.y()},
        {"stroke", pen().color().name()},
        {"fill",   brush().color().name()},
        {"width",  pen().widthF()},
        {"style",  static_cast<int>(pen().style())}
    };
}

RectItem *RectItem::fromJson(const QJsonObject &obj)
{
    QRectF r(obj["x"].toDouble(), obj["y"].toDouble(),
             obj["w"].toDouble(), obj["h"].toDouble());
    auto *item = new RectItem(r);
    QPen pen(QColor(obj["stroke"].toString()), obj["width"].toDouble());
    pen.setStyle(static_cast<Qt::PenStyle>(obj["style"].toInt()));
    item->setPen(pen);
    item->setBrush(QBrush(QColor(obj["fill"].toString())));
    item->setPos(obj["px"].toDouble(), obj["py"].toDouble());
    return item;
}
