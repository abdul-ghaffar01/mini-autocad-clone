// src/items/RectItem.h
#pragma once
#include <QGraphicsRectItem>
#include <QJsonObject>

class RectItem : public QGraphicsRectItem
{
public:
    enum { Type = UserType + 2 };
    int type() const override { return Type; }

    explicit RectItem(QRectF rect, QGraphicsItem *parent = nullptr);

    QJsonObject toJson() const;
    static RectItem *fromJson(const QJsonObject &obj);
};
