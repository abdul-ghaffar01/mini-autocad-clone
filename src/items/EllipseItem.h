// src/items/EllipseItem.h
#pragma once
#include <QGraphicsEllipseItem>
#include <QJsonObject>

class EllipseItem : public QGraphicsEllipseItem
{
public:
    enum { Type = UserType + 4 };
    int type() const override { return Type; }

    explicit EllipseItem(QRectF rect, QGraphicsItem *parent = nullptr);

    QJsonObject toJson() const;
    static EllipseItem *fromJson(const QJsonObject &obj);
};
