// src/MainWindow.cpp
#include "MainWindow.h"
#include "Canvas.h"
#include "Scene.h"
#include "ToolManager.h"
#include "PropertiesPanel.h"
#include "FileOps.h"
#include <QMenuBar>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QUndoStack>
#include <QDockWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QToolButton>
#include <QShortcut>
#include <QApplication>
#include <QScreen>
#include <QIcon>
#include <QPixmap>
#include <QPainter>

// ── Helper: create a coloured square icon ────────────────────────────────────
static QIcon makeIcon(const QString &symbol, const QColor &color = QColor(0xA0C4FF))
{
    QPixmap pm(32, 32);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color, 2));
    p.setBrush(Qt::NoBrush);
    p.setFont(QFont("Arial", 16, QFont::Bold));
    p.drawText(pm.rect(), Qt::AlignCenter, symbol);
    return QIcon(pm);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Mini AutoCAD — 2D Shape Editor");
    resize(1400, 900);

    m_undoStack   = new QUndoStack(this);
    m_scene       = new Scene(m_undoStack, this);
    m_canvas      = new Canvas(m_scene, this);
    m_toolManager = new ToolManager(m_scene, m_canvas, m_undoStack, this);

    setCentralWidget(m_canvas);

    applyDarkTheme();
    setupMenuBar();
    setupToolBar();
    setupLeftSidebar();
    setupDocks();
    setupStatusBar();

    // Wire up signals
    connect(m_canvas, &Canvas::cursorMoved,    this, &MainWindow::onCursorMoved);
    connect(m_canvas, &Canvas::zoomChanged,    this, &MainWindow::onZoomChanged);
    connect(m_scene,  &Scene::selectionChanged,this, &MainWindow::onSelectionChanged);

    // Default tool: Select
    onToolChanged(0);

    m_gridLabel->setText("  GRID: ON  ");
    m_snapLabel->setText("  SNAP: ON  ");
    m_zoomLabel->setText("  100%  ");
}

void MainWindow::applyDarkTheme()
{
    qApp->setStyle("Fusion");
    QPalette p;
    p.setColor(QPalette::Window,          QColor(0x1E1E2E));
    p.setColor(QPalette::WindowText,      QColor(0xCDD6F4));
    p.setColor(QPalette::Base,            QColor(0x181825));
    p.setColor(QPalette::AlternateBase,   QColor(0x1E1E2E));
    p.setColor(QPalette::Text,            QColor(0xCDD6F4));
    p.setColor(QPalette::Button,          QColor(0x313244));
    p.setColor(QPalette::ButtonText,      QColor(0xCDD6F4));
    p.setColor(QPalette::Highlight,       QColor(0x89B4FA));
    p.setColor(QPalette::HighlightedText, QColor(0x1E1E2E));
    p.setColor(QPalette::ToolTipBase,     QColor(0x313244));
    p.setColor(QPalette::ToolTipText,     QColor(0xCDD6F4));
    qApp->setPalette(p);

    qApp->setStyleSheet(R"(
        QMainWindow { background: #1E1E2E; }
        QMenuBar {
            background: #181825;
            color: #CDD6F4;
            border-bottom: 1px solid #313244;
            padding: 2px;
        }
        QMenuBar::item:selected { background: #313244; border-radius: 4px; }
        QMenu {
            background: #1E1E2E;
            color: #CDD6F4;
            border: 1px solid #45475A;
        }
        QMenu::item:selected { background: #313244; }
        QMenu::separator { height: 1px; background: #45475A; margin: 2px 8px; }
        QToolBar {
            background: #181825;
            border: none;
            spacing: 4px;
            padding: 4px;
        }
        QToolButton {
            background: transparent;
            color: #CDD6F4;
            border: 1px solid transparent;
            border-radius: 6px;
            padding: 6px 10px;
            font-size: 13px;
        }
        QToolButton:hover  { background: #313244; border-color: #45475A; }
        QToolButton:checked { background: #89B4FA; color: #1E1E2E; border-color: #89B4FA; font-weight: bold; }
        QToolButton:pressed { background: #74C7EC; }
        QDockWidget {
            background: #1E1E2E;
            color: #CDD6F4;
            titlebar-close-icon: none;
        }
        QDockWidget::title {
            background: #313244;
            color: #89B4FA;
            padding: 6px;
            font-weight: bold;
            font-size: 11px;
            letter-spacing: 1px;
            text-transform: uppercase;
        }
        QStatusBar {
            background: #181825;
            color: #6C7086;
            border-top: 1px solid #313244;
            font-size: 11px;
        }
        QStatusBar QLabel {
            color: #A6ADC8;
            padding: 2px 8px;
            border-right: 1px solid #313244;
        }
        QScrollBar:vertical, QScrollBar:horizontal {
            background: #1E1E2E;
            width: 8px; height: 8px;
        }
        QScrollBar::handle:vertical, QScrollBar::handle:horizontal {
            background: #45475A;
            border-radius: 4px;
        }
        QGroupBox {
            color: #89B4FA;
            border: 1px solid #313244;
            border-radius: 6px;
            margin-top: 8px;
            padding-top: 8px;
            font-weight: bold;
            font-size: 11px;
        }
        QGroupBox::title { subcontrol-origin: margin; left: 8px; }
        QLabel  { color: #CDD6F4; }
        QSpinBox, QDoubleSpinBox, QComboBox, QLineEdit {
            background: #313244;
            color: #CDD6F4;
            border: 1px solid #45475A;
            border-radius: 4px;
            padding: 3px 6px;
        }
        QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus, QLineEdit:focus {
            border-color: #89B4FA;
        }
        QPushButton {
            background: #313244;
            color: #CDD6F4;
            border: 1px solid #45475A;
            border-radius: 6px;
            padding: 5px 14px;
        }
        QPushButton:hover  { background: #45475A; }
        QPushButton:pressed { background: #89B4FA; color: #1E1E2E; }
        QSlider::groove:horizontal {
            height: 4px;
            background: #313244;
            border-radius: 2px;
        }
        QSlider::handle:horizontal {
            background: #89B4FA;
            width: 14px; height: 14px;
            margin: -5px 0;
            border-radius: 7px;
        }
        QSlider::sub-page:horizontal { background: #89B4FA; border-radius: 2px; }
        QCheckBox { color: #CDD6F4; spacing: 6px; }
        QCheckBox::indicator {
            width: 14px; height: 14px;
            border: 1px solid #45475A;
            border-radius: 3px;
            background: #313244;
        }
        QCheckBox::indicator:checked { background: #89B4FA; }
    )");
}

void MainWindow::setupMenuBar()
{
    // File menu
    auto *file = menuBar()->addMenu("&File");
    auto *actNew  = file->addAction("&New", QKeySequence::New, this, &MainWindow::onNewFile);
    auto *actOpen = file->addAction("&Open...", QKeySequence::Open, this, &MainWindow::onOpenFile);
    file->addSeparator();
    auto *actSave   = file->addAction("&Save", QKeySequence::Save, this, &MainWindow::onSaveFile);
    auto *actSaveAs = file->addAction("Save &As...", QKeySequence::SaveAs, this, &MainWindow::onSaveAsFile);
    file->addSeparator();
    file->addAction("Export &SVG...", this, &MainWindow::onExportSVG);
    file->addAction("Export &PNG...", this, &MainWindow::onExportPNG);
    file->addSeparator();
    file->addAction("E&xit", QKeySequence::Quit, qApp, &QApplication::quit);
    Q_UNUSED(actNew); Q_UNUSED(actOpen); Q_UNUSED(actSave); Q_UNUSED(actSaveAs);

    // Edit menu
    auto *edit = menuBar()->addMenu("&Edit");
    edit->addAction(m_undoStack->createUndoAction(this, "&Undo"));
    edit->addAction(m_undoStack->createRedoAction(this, "&Redo"));
    edit->addSeparator();
    edit->addAction("Select &All", QKeySequence::SelectAll, m_scene, &Scene::selectAll);
    edit->addAction("&Delete", QKeySequence::Delete, this, [this]{
        auto items = m_scene->selectedItems();
        if (!items.isEmpty()) m_scene->deleteSelectedItems();
    });

    // View menu
    auto *view = menuBar()->addMenu("&View");
    view->addAction("Zoom &In", QKeySequence::ZoomIn, this, &MainWindow::onZoomIn);
    view->addAction("Zoom &Out", QKeySequence::ZoomOut, this, &MainWindow::onZoomOut);
    view->addAction("&Fit View", tr("Ctrl+0"), this, &MainWindow::onZoomFit);
    view->addSeparator();
    view->addAction("Toggle &Grid", tr("G"), this, &MainWindow::onToggleGrid);
    view->addAction("Toggle &Snap", tr("S"), this, &MainWindow::onToggleSnap);

    // Help
    auto *help = menuBar()->addMenu("&Help");
    help->addAction("&About", this, [this]{
        QMessageBox::about(this, "Mini AutoCAD",
            "<h3>Mini AutoCAD Clone</h3>"
            "<p>A 2D CAD application for drawing simple shapes.<br>"
            "Built with C++17 &amp; Qt 6.</p>"
            "<p><b>Shortcuts:</b><br>"
            "V – Select | L – Line | R – Rect | C – Circle<br>"
            "E – Ellipse | P – Polyline | T – Text<br>"
            "G – Grid | S – Snap | Del – Delete | Ctrl+Z – Undo</p>");
    });
}

void MainWindow::setupToolBar()
{
    auto *topBar = addToolBar("Main");
    topBar->setMovable(false);
    topBar->setIconSize(QSize(20, 20));
    topBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

    // Undo / Redo
    auto *undoAct = m_undoStack->createUndoAction(this, " Undo");
    auto *redoAct = m_undoStack->createRedoAction(this, " Redo");
    undoAct->setIcon(makeIcon("↩"));
    redoAct->setIcon(makeIcon("↪"));
    undoAct->setShortcut(QKeySequence::Undo);
    redoAct->setShortcut(QKeySequence::Redo);
    topBar->addAction(undoAct);
    topBar->addAction(redoAct);
    topBar->addSeparator();

    // Zoom
    auto *zoomIn  = topBar->addAction(makeIcon("🔍"), " Zoom In");
    auto *zoomOut = topBar->addAction(makeIcon("🔎"), " Zoom Out");
    auto *zoomFit = topBar->addAction(makeIcon("⊡"), " Fit");
    connect(zoomIn,  &QAction::triggered, this, &MainWindow::onZoomIn);
    connect(zoomOut, &QAction::triggered, this, &MainWindow::onZoomOut);
    connect(zoomFit, &QAction::triggered, this, &MainWindow::onZoomFit);
    topBar->addSeparator();

    // Grid / Snap toggles
    auto *gridAct = topBar->addAction(makeIcon("⊞", QColor(0xA6E3A1)), " Grid");
    auto *snapAct = topBar->addAction(makeIcon("⊕", QColor(0xF9E2AF)), " Snap");
    gridAct->setCheckable(true);
    snapAct->setCheckable(true);
    gridAct->setChecked(true);
    snapAct->setChecked(true);
    connect(gridAct, &QAction::triggered, this, &MainWindow::onToggleGrid);
    connect(snapAct, &QAction::triggered, this, &MainWindow::onToggleSnap);
    topBar->addSeparator();

    // File actions
    topBar->addAction(makeIcon("📂"), " Open",  this, &MainWindow::onOpenFile);
    topBar->addAction(makeIcon("💾"), " Save",  this, &MainWindow::onSaveFile);
    topBar->addAction(makeIcon("📤"), " SVG",   this, &MainWindow::onExportSVG);
    topBar->addAction(makeIcon("🖼"), " PNG",   this, &MainWindow::onExportPNG);
}

void MainWindow::setupLeftSidebar()
{
    m_leftBar = new QToolBar("Tools", this);
    m_leftBar->setMovable(false);
    m_leftBar->setOrientation(Qt::Vertical);
    m_leftBar->setIconSize(QSize(28, 28));
    m_leftBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    m_leftBar->setFixedWidth(80);
    addToolBar(Qt::LeftToolBarArea, m_leftBar);

    m_toolGroup = new QActionGroup(this);
    m_toolGroup->setExclusive(true);

    struct ToolDef { QString sym; QString name; int id; QString shortcut; QColor color; };
    QList<ToolDef> tools = {
        { "⬡", "Select",   0, "V", QColor(0x89B4FA) },
        { "╱", "Line",     1, "L", QColor(0xA6E3A1) },
        { "▭", "Rect",     2, "R", QColor(0xF9E2AF) },
        { "◯", "Circle",   3, "C", QColor(0xF38BA8) },
        { "⬭", "Ellipse",  4, "E", QColor(0xCBA6F7) },
        { "⎇", "Polyline", 5, "P", QColor(0x89DCEB) },
        { "T", "Text",     6, "T", QColor(0xFAB387) },
    };

    for (auto &t : tools) {
        auto *act = new QAction(makeIcon(t.sym, t.color), t.name, this);
        act->setCheckable(true);
        act->setData(t.id);
        act->setShortcut(QKeySequence(t.shortcut));
        act->setToolTip(QString("%1  [%2]").arg(t.name, t.shortcut));
        m_toolGroup->addAction(act);
        m_leftBar->addAction(act);
        connect(act, &QAction::triggered, this, [this, t]{ onToolChanged(t.id); });
    }

    m_leftBar->actions().first()->setChecked(true);
}

void MainWindow::setupDocks()
{
    auto *dock = new QDockWidget("Properties", this);
    dock->setAllowedAreas(Qt::RightDockWidgetArea);
    dock->setFeatures(QDockWidget::NoDockWidgetFeatures);

    m_propPanel = new PropertiesPanel(m_scene, this);
    dock->setWidget(m_propPanel);
    addDockWidget(Qt::RightDockWidgetArea, dock);
    dock->setMinimumWidth(220);
    dock->setMaximumWidth(260);
}

void MainWindow::setupStatusBar()
{
    m_modeLabel  = new QLabel("  SELECT  ");
    m_coordLabel = new QLabel("  X: 0.00   Y: 0.00  ");
    m_zoomLabel  = new QLabel("  100%  ");
    m_gridLabel  = new QLabel("  GRID: ON  ");
    m_snapLabel  = new QLabel("  SNAP: ON  ");

    statusBar()->addPermanentWidget(m_modeLabel);
    statusBar()->addPermanentWidget(m_coordLabel);
    statusBar()->addPermanentWidget(m_zoomLabel);
    statusBar()->addPermanentWidget(m_gridLabel);
    statusBar()->addPermanentWidget(m_snapLabel);
}

// ── Slots ─────────────────────────────────────────────────────────────────────

void MainWindow::onNewFile()
{
    if (QMessageBox::question(this, "New File", "Discard current drawing?") == QMessageBox::Yes) {
        m_scene->clearAll();
        m_undoStack->clear();
        m_currentFile.clear();
        setWindowTitle("Mini AutoCAD — 2D Shape Editor");
    }
}

void MainWindow::onOpenFile()
{
    QString path = QFileDialog::getOpenFileName(this, "Open Project", "", "CAD JSON (*.cad)");
    if (!path.isEmpty()) {
        FileOps::loadJSON(m_scene, path);
        m_currentFile = path;
        setWindowTitle(QString("Mini AutoCAD — %1").arg(path));
    }
}

void MainWindow::onSaveFile()
{
    if (m_currentFile.isEmpty()) { onSaveAsFile(); return; }
    FileOps::saveJSON(m_scene, m_currentFile);
}

void MainWindow::onSaveAsFile()
{
    QString path = QFileDialog::getSaveFileName(this, "Save Project", "untitled.cad", "CAD JSON (*.cad)");
    if (!path.isEmpty()) {
        m_currentFile = path;
        FileOps::saveJSON(m_scene, path);
        setWindowTitle(QString("Mini AutoCAD — %1").arg(path));
    }
}

void MainWindow::onExportSVG()
{
    QString path = QFileDialog::getSaveFileName(this, "Export SVG", "drawing.svg", "SVG (*.svg)");
    if (!path.isEmpty()) FileOps::exportSVG(m_scene, path);
}

void MainWindow::onExportPNG()
{
    QString path = QFileDialog::getSaveFileName(this, "Export PNG", "drawing.png", "PNG (*.png)");
    if (!path.isEmpty()) FileOps::exportPNG(m_scene, path);
}

void MainWindow::onToolChanged(int toolId)
{
    static const QStringList names = {"SELECT","LINE","RECT","CIRCLE","ELLIPSE","POLYLINE","TEXT"};
    if (toolId >= 0 && toolId < names.size())
        m_modeLabel->setText(QString("  %1  ").arg(names[toolId]));
    m_toolManager->setActiveTool(toolId);
}

void MainWindow::onZoomIn()  { m_canvas->zoomBy(1.25); }
void MainWindow::onZoomOut() { m_canvas->zoomBy(0.8);  }
void MainWindow::onZoomFit() { m_canvas->fitAll();     }

void MainWindow::onToggleGrid()
{
    m_gridVisible = !m_gridVisible;
    m_scene->setGridVisible(m_gridVisible);
    m_gridLabel->setText(m_gridVisible ? "  GRID: ON  " : "  GRID: OFF  ");
}

void MainWindow::onToggleSnap()
{
    m_snapEnabled = !m_snapEnabled;
    m_toolManager->setSnapEnabled(m_snapEnabled);
    m_snapLabel->setText(m_snapEnabled ? "  SNAP: ON  " : "  SNAP: OFF  ");
}

void MainWindow::onCursorMoved(QPointF pos)
{
    m_coordLabel->setText(QString("  X: %1   Y: %2  ")
        .arg(pos.x(), 7, 'f', 2).arg(pos.y(), 7, 'f', 2));
}

void MainWindow::onZoomChanged(double factor)
{
    m_zoomLabel->setText(QString("  %1%  ").arg(qRound(factor * 100)));
}

void MainWindow::onSelectionChanged()
{
    m_propPanel->updateFromSelection(m_scene->selectedItems());
}
