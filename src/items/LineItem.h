// src/items/LineItem.h
#pragma once
#include <QGraphicsLineItem>
#include <QJsonObject>

class LineItem : public QGraphicsLineItem
{
public:
    enum { Type = UserType + 1 };
    int type() const override { return Type; }

    explicit LineItem(QLineF line, QGraphicsItem *parent = nullptr);

    QJsonObject toJson() const;
    static LineItem *fromJson(const QJsonObject &obj);

    // Make selectable and movable
    void setupFlags();
};
