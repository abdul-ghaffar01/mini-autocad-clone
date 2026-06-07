// src/FileOps.h
#pragma once
#include <QString>

class Scene;

class FileOps
{
public:
    static void saveJSON(Scene *scene, const QString &filePath);
    static void loadJSON(Scene *scene, const QString &filePath);
    static void exportSVG(Scene *scene, const QString &filePath);
    static void exportPNG(Scene *scene, const QString &filePath);
};
