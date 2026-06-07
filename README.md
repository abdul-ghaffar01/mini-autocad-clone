# Mini AutoCAD Clone 📐

A powerful, native 2D CAD application built with modern C++17 and the Qt 6 framework. Designed to run blazingly fast while providing a robust suite of tools for precise geometric drawing, interactive canvas manipulation, and project file management.

![Mini AutoCAD User Interface](real_screenshot.png)

## Overview

The Mini AutoCAD Clone provides an infinite, interactive canvas where users can draw, manipulate, and export geometric shapes. It utilizes Qt's Graphics View Framework (`QGraphicsScene` / `QGraphicsView`) for an industry-standard, high-performance rendering pipeline.

The application embraces a sleek, native dark theme aesthetic with custom glassmorphism design elements baked directly into Qt's stylesheets.

---

## 🚀 Features

### 🛠 Drawing & Manipulation Tools
* **Select / Move / Resize:** Interactive handles allow you to drag and scale selected objects seamlessly.
* **Line:** Click-and-drag drawing with live previews.
* **Rectangle:** Draw bounding box constraints effortlessly.
* **Circle / Ellipse:** Center-out radii and bounding box creation.
* **Polyline:** Multi-segment drawing with snapping (double click or `Enter` to finish).
* **Text Labels:** Insert editable, styled text markers anywhere in the coordinate space.

### 🗺 Canvas Engine
* **Infinite Pan & Zoom:** Scroll wheel to zoom to cursor; Middle-mouse drag (or `Space` + drag) to pan freely.
* **Dynamic Grid:** Configurable background grid with visual subdivisions.
* **Coordinate Status:** Real-time X/Y tracking embedded in the bottom status bar.

### 🎨 Properties Panel
* Live editing of selected shape attributes directly from the right-hand dock.
* **Stroke & Fill:** Hex/RGB color pickers for outline and fill backgrounds.
* **Stroke Width:** Real-time thickness adjustment.
* **Line Styles:** Support for Solid, Dashed, and Dotted lines.

### 💾 File Operations
* **Save / Load (`.cad`):** Lossless project persistence using Qt's JSON serialization formats.
* **Export SVG:** High fidelity vector outputs using `QSvgGenerator`.
* **Export PNG:** Rasterize your drawing directly to image files.

### 🕰 Undo/Redo Engine
* Built-in `QUndoStack` tracks every addition, deletion, and property change natively.

---

## ⚙️ Technical Stack

* **Language:** C++17
* **Framework:** Qt 6 (Core, Gui, Widgets, Svg, PrintSupport)
* **Build System:** CMake 3.x
* **Compiler Support:** Clang / GCC / MSVC
* **Architecture:** Custom `QGraphicsItem` subclasses for entity serialization and rendering.

---

## 🛠 Building from Source

### Prerequisites (macOS example via Homebrew)
```bash
brew install cmake qt
```

### Compile Instructions
```bash
# 1. Clone the repository
git clone https://github.com/abdul-ghaffar01/mini-autocad-clone.git
cd mini-autocad-clone

# 2. Configure with CMake
cmake -S . -B build -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt

# 3. Build the binary
cmake --build build

# 4. Run the application!
./build/MiniAutoCAD.app/Contents/MacOS/MiniAutoCAD
```

---

## ⌨️ Keyboard Shortcuts

| Action | Shortcut |
| :--- | :--- |
| **Select Tool** | `V` |
| **Line Tool** | `L` |
| **Rectangle Tool** | `R` |
| **Circle Tool** | `C` |
| **Ellipse Tool** | `E` |
| **Polyline Tool** | `P` |
| **Text Tool** | `T` |
| **Undo / Redo** | `Ctrl+Z` / `Ctrl+Y` |
| **Select All** | `Ctrl+A` |
| **Delete Selected** | `Del` |
| **Pan Canvas** | `Space` + Drag / Middle-Click Drag |
| **Toggle Grid** | `G` |
| **Toggle Snap** | `S` |
