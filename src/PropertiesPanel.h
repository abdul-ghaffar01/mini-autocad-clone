// src/PropertiesPanel.h
#pragma once
#include <QWidget>
#include <QGraphicsItem>
#include <QList>

class Scene;
class QComboBox;
class QDoubleSpinBox;
class QPushButton;

class PropertiesPanel : public QWidget
{
    Q_OBJECT
public:
    explicit PropertiesPanel(Scene *scene, QWidget *parent = nullptr);
    void updateFromSelection(const QList<QGraphicsItem*> &selectedItems);

private slots:
    void onStrokeColorClicked();
    void onFillColorClicked();
    void onWidthChanged(double width);
    void onStyleChanged(int index);

private:
    void applyToSelection(const std::function<void(QGraphicsItem*)> &action);
    void setButtonColor(QPushButton *btn, const QColor &color);

    Scene *m_scene = nullptr;
    QPushButton *m_strokeColorBtn = nullptr;
    QPushButton *m_fillColorBtn = nullptr;
    QDoubleSpinBox *m_widthSpin = nullptr;
    QComboBox *m_styleCombo = nullptr;
    
    QColor m_currentStroke = QColor(0xA6E3A1);
    QColor m_currentFill = QColor(0x1E1E2E); // Darker default
    bool m_updating = false;
};
