// src/FileOps.cpp
#include "FileOps.h"
#include "Scene.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSvgGenerator>
#include <QImage>
#include <QPainter>
#include <QMessageBox>

void FileOps::saveJSON(Scene *scene, const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return;
    }
    QJsonObject root = scene->toJson();
    QJsonDocument doc(root);
    file.write(doc.toJson());
}

void FileOps::loadJSON(Scene *scene, const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isNull() && doc.isObject()) {
        scene->fromJson(doc.object());
    }
}

void FileOps::exportSVG(Scene *scene, const QString &filePath)
{
    QSvgGenerator generator;
    generator.setFileName(filePath);
    generator.setSize(QSize(800, 600));
    generator.setViewBox(scene->itemsBoundingRect());
    generator.setTitle("Mini AutoCAD Export");
    generator.setDescription("An SVG drawing created with Mini AutoCAD Clone");

    QPainter painter;
    painter.begin(&generator);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Disable grid before exporting
    bool gridVis = scene->isGridVisible();
    scene->setGridVisible(false);
    scene->render(&painter);
    scene->setGridVisible(gridVis);
    
    painter.end();
}

void FileOps::exportPNG(Scene *scene, const QString &filePath)
{
    QRectF bounds = scene->itemsBoundingRect();
    if (bounds.isEmpty()) return;
    
    QImage image(bounds.size().toSize(), QImage::Format_ARGB32);
    image.fill(Qt::transparent);

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    
    bool gridVis = scene->isGridVisible();
    scene->setGridVisible(false);
    scene->render(&painter, QRectF(), bounds);
    scene->setGridVisible(gridVis);

    image.save(filePath);
}
