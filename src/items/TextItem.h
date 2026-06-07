// src/items/TextItem.h
#pragma once
#include <QGraphicsTextItem>
#include <QJsonObject>

class TextItem : public QGraphicsTextItem
{
public:
    enum { Type = UserType + 6 };
    int type() const override { return Type; }

    explicit TextItem(const QString &text, QPointF pos, QGraphicsItem *parent = nullptr);

    QJsonObject toJson() const;
    static TextItem *fromJson(const QJsonObject &obj);
};
