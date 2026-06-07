// src/items/CircleItem.h
#pragma once
#include <QGraphicsEllipseItem>
#include <QJsonObject>

class CircleItem : public QGraphicsEllipseItem
{
public:
    enum { Type = UserType + 3 };
    int type() const override { return Type; }

    explicit CircleItem(QPointF center, double radius, QGraphicsItem *parent = nullptr);

    QJsonObject toJson() const;
    static CircleItem *fromJson(const QJsonObject &obj);
};
