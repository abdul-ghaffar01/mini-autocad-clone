#include "TextItem.h"
#include <QFont>

TextItem::TextItem(const QString &text, QPointF pos, QGraphicsItem *parent)
    : QGraphicsTextItem(text, parent)
{
    setPos(pos);
    setDefaultTextColor(QColor(0xFAB387));
    setFont(QFont("Monospace", 12));
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setTextInteractionFlags(Qt::TextEditorInteraction);
}

QJsonObject TextItem::toJson() const
{
    return QJsonObject{
        {"type",     "text"},
        {"text",     toPlainText()},
        {"x",        pos().x()},
        {"y",        pos().y()},
        {"color",    defaultTextColor().name()},
        {"font",     font().family()},
        {"fontSize", font().pointSize()}
    };
}

TextItem *TextItem::fromJson(const QJsonObject &obj)
{
    auto *item = new TextItem(
        obj["text"].toString(),
        QPointF(obj["x"].toDouble(), obj["y"].toDouble()));
    item->setDefaultTextColor(QColor(obj["color"].toString()));
    QFont f(obj["font"].toString(), obj["fontSize"].toInt());
    item->setFont(f);
    return item;
}
