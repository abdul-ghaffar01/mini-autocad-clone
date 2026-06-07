// src/SnapEngine.h
#pragma once
#include <QObject>
#include <QPointF>

// Future extension point for endpoint / midpoint / intersection snapping.
// Currently grid-snap lives in Scene; this class is wired in for later use.
class SnapEngine : public QObject
{
    Q_OBJECT
public:
    explicit SnapEngine(QObject *parent = nullptr) : QObject(parent) {}

    void setGridSize(double g) { m_gridSize = g; }
    void setEnabled(bool v)    { m_enabled  = v; }

    QPointF snap(QPointF p) const;

private:
    double m_gridSize = 20.0;
    bool   m_enabled  = true;
};
