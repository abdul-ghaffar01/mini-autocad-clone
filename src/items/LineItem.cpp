// src/items/LineItem.cpp
#include "LineItem.h"
#include <QJsonObject>
#include <QPen>

LineItem::LineItem(QLineF line, QGraphicsItem *parent)
    : QGraphicsLineItem(line, parent)
{
    setupFlags();
    setPen(QPen(QColor(0xA6E3A1), 2, Qt::SolidLine, Qt::RoundCap));
}

void LineItem::setupFlags()
{
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
}

QJsonObject LineItem::toJson() const
{
    QLineF l = line();
    auto pen = this->pen();
    return QJsonObject{
        {"type",   "line"},
        {"x1", l.x1()}, {"y1", l.y1()},
        {"x2", l.x2()}, {"y2", l.y2()},
        {"color", pen.color().name()},
        {"width", pen.widthF()},
        {"style", static_cast<int>(pen.style())}
    };
}

LineItem *LineItem::fromJson(const QJsonObject &obj)
{
    QLineF l(obj["x1"].toDouble(), obj["y1"].toDouble(),
             obj["x2"].toDouble(), obj["y2"].toDouble());
    auto *item = new LineItem(l);
    QPen pen(QColor(obj["color"].toString()), obj["width"].toDouble());
    pen.setStyle(static_cast<Qt::PenStyle>(obj["style"].toInt()));
    item->setPen(pen);
    return item;
}
