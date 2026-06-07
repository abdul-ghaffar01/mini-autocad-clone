// src/MainWindow.h
#pragma once
#include <QMainWindow>
#include <QLabel>
#include <QToolBar>
#include <QDockWidget>
#include <QUndoStack>
#include <QActionGroup>

class Canvas;
class Scene;
class ToolManager;
class PropertiesPanel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private slots:
    void onNewFile();
    void onOpenFile();
    void onSaveFile();
    void onSaveAsFile();
    void onExportSVG();
    void onExportPNG();
    void onToolChanged(int toolId);
    void onZoomIn();
    void onZoomOut();
    void onZoomFit();
    void onToggleGrid();
    void onToggleSnap();
    void onCursorMoved(QPointF scenePos);
    void onZoomChanged(double factor);
    void onSelectionChanged();

private:
    void setupMenuBar();
    void setupToolBar();
    void setupLeftSidebar();
    void setupStatusBar();
    void setupDocks();
    void applyDarkTheme();

    Canvas        *m_canvas       = nullptr;
    Scene         *m_scene        = nullptr;
    ToolManager   *m_toolManager  = nullptr;
    PropertiesPanel *m_propPanel  = nullptr;
    QUndoStack    *m_undoStack    = nullptr;

    // Status bar labels
    QLabel *m_coordLabel  = nullptr;
    QLabel *m_zoomLabel   = nullptr;
    QLabel *m_gridLabel   = nullptr;
    QLabel *m_snapLabel   = nullptr;
    QLabel *m_modeLabel   = nullptr;

    // Tool actions
    QActionGroup  *m_toolGroup    = nullptr;
    QToolBar      *m_leftBar      = nullptr;

    QString        m_currentFile;
    bool           m_gridVisible  = true;
    bool           m_snapEnabled  = true;
};
