// src/PropertiesPanel.cpp
#include "PropertiesPanel.h"
#include "Scene.h"
#include <QVBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QPushButton>
#include <QColorDialog>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QPen>
#include <QBrush>
#include <QAbstractGraphicsShapeItem>
#include <QGraphicsLineItem>

PropertiesPanel::PropertiesPanel(Scene *scene, QWidget *parent)
    : QWidget(parent), m_scene(scene)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setAlignment(Qt::AlignTop);

    auto *group = new QGroupBox("Shape Properties", this);
    auto *form = new QFormLayout(group);
    
    m_strokeColorBtn = new QPushButton(this);
    setButtonColor(m_strokeColorBtn, m_currentStroke);
    connect(m_strokeColorBtn, &QPushButton::clicked, this, &PropertiesPanel::onStrokeColorClicked);
    form->addRow("Stroke Color:", m_strokeColorBtn);

    m_fillColorBtn = new QPushButton(this);
    setButtonColor(m_fillColorBtn, m_currentFill);
    connect(m_fillColorBtn, &QPushButton::clicked, this, &PropertiesPanel::onFillColorClicked);
    form->addRow("Fill Color:", m_fillColorBtn);

    m_widthSpin = new QDoubleSpinBox(this);
    m_widthSpin->setRange(0.5, 20.0);
    m_widthSpin->setSingleStep(0.5);
    m_widthSpin->setValue(2.0);
    connect(m_widthSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PropertiesPanel::onWidthChanged);
    form->addRow("Stroke Width:", m_widthSpin);

    m_styleCombo = new QComboBox(this);
    m_styleCombo->addItem("Solid", static_cast<int>(Qt::SolidLine));
    m_styleCombo->addItem("Dashed", static_cast<int>(Qt::DashLine));
    m_styleCombo->addItem("Dotted", static_cast<int>(Qt::DotLine));
    connect(m_styleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PropertiesPanel::onStyleChanged);
    form->addRow("Stroke Style:", m_styleCombo);

    layout->addWidget(group);
}

void PropertiesPanel::setButtonColor(QPushButton *btn, const QColor &color)
{
    btn->setStyleSheet(QString("background-color: %1; border: 1px solid #45475A; border-radius: 4px; height: 20px;").arg(color.name()));
}

void PropertiesPanel::updateFromSelection(const QList<QGraphicsItem*> &selectedItems)
{
    if (selectedItems.isEmpty()) return;
    
    m_updating = true;
    
    auto *first = selectedItems.first();
    QPen pen;
    QBrush brush;
    bool hasBrush = false;

    if (auto *shape = dynamic_cast<QAbstractGraphicsShapeItem*>(first)) {
        pen = shape->pen();
        brush = shape->brush();
        hasBrush = true;
    } else if (auto *line = dynamic_cast<QGraphicsLineItem*>(first)) {
        pen = line->pen();
    }

    if (pen.style() != Qt::NoPen) {
        m_currentStroke = pen.color();
        setButtonColor(m_strokeColorBtn, m_currentStroke);
        m_widthSpin->setValue(pen.widthF());
        
        int idx = m_styleCombo->findData(static_cast<int>(pen.style()));
        if (idx >= 0) m_styleCombo->setCurrentIndex(idx);
    }
    
    if (hasBrush && brush.style() != Qt::NoBrush) {
        m_currentFill = brush.color();
        setButtonColor(m_fillColorBtn, m_currentFill);
    }

    m_updating = false;
}

void PropertiesPanel::applyToSelection(const std::function<void(QGraphicsItem*)> &action)
{
    if (m_updating) return;
    for (auto *item : m_scene->selectedItems()) {
        action(item);
    }
    m_scene->update();
}

void PropertiesPanel::onStrokeColorClicked()
{
    QColor color = QColorDialog::getColor(m_currentStroke, this, "Select Stroke Color");
    if (color.isValid()) {
        m_currentStroke = color;
        setButtonColor(m_strokeColorBtn, m_currentStroke);
        applyToSelection([&](QGraphicsItem *item) {
            if (auto *shape = dynamic_cast<QAbstractGraphicsShapeItem*>(item)) {
                QPen p = shape->pen();
                p.setColor(color);
                shape->setPen(p);
            } else if (auto *line = dynamic_cast<QGraphicsLineItem*>(item)) {
                QPen p = line->pen();
                p.setColor(color);
                line->setPen(p);
            }
        });
    }
}

void PropertiesPanel::onFillColorClicked()
{
    QColor color = QColorDialog::getColor(m_currentFill, this, "Select Fill Color");
    if (color.isValid()) {
        m_currentFill = color;
        setButtonColor(m_fillColorBtn, m_currentFill);
        applyToSelection([&](QGraphicsItem *item) {
            if (auto *shape = dynamic_cast<QAbstractGraphicsShapeItem*>(item)) {
                shape->setBrush(QBrush(color));
            }
        });
    }
}

void PropertiesPanel::onWidthChanged(double width)
{
    applyToSelection([&](QGraphicsItem *item) {
        if (auto *shape = dynamic_cast<QAbstractGraphicsShapeItem*>(item)) {
            QPen p = shape->pen();
            p.setWidthF(width);
            shape->setPen(p);
        } else if (auto *line = dynamic_cast<QGraphicsLineItem*>(item)) {
            QPen p = line->pen();
            p.setWidthF(width);
            line->setPen(p);
        }
    });
}

void PropertiesPanel::onStyleChanged(int index)
{
    Qt::PenStyle style = static_cast<Qt::PenStyle>(m_styleCombo->itemData(index).toInt());
    applyToSelection([&](QGraphicsItem *item) {
        if (auto *shape = dynamic_cast<QAbstractGraphicsShapeItem*>(item)) {
            QPen p = shape->pen();
            p.setStyle(style);
            shape->setPen(p);
        } else if (auto *line = dynamic_cast<QGraphicsLineItem*>(item)) {
            QPen p = line->pen();
            p.setStyle(style);
            line->setPen(p);
        }
    });
}
