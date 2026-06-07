// src/items/PolylineItem.h
#pragma once
#include <QGraphicsPathItem>
#include <QJsonObject>
#include <QVector>
#include <QPointF>

class PolylineItem : public QGraphicsPathItem
{
public:
    enum { Type = UserType + 5 };
    int type() const override { return Type; }

    explicit PolylineItem(const QVector<QPointF> &points, bool closed = false,
                          QGraphicsItem *parent = nullptr);

    void addPoint(QPointF pt);
    void updateLastPoint(QPointF pt);
    void close();
    bool isClosed() const { return m_closed; }
    const QVector<QPointF> &points() const { return m_points; }

    QJsonObject toJson() const;
    static PolylineItem *fromJson(const QJsonObject &obj);

private:
    void rebuildPath();

    QVector<QPointF> m_points;
    bool             m_closed = false;
};
