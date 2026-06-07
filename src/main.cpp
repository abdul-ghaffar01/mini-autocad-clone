// src/main.cpp
#include <QApplication>
#include <QSurfaceFormat>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Mini AutoCAD");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("MiniCAD");

    // High-DPI support
    app.setAttribute(Qt::AA_UseHighDpiPixmaps);

    MainWindow window;
    window.show();

    return app.exec();
}
