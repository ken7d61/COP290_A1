// MainWindow_Actions.cpp - handles file operations and undo/redo
#include "MainWindow.h"
#include "Parser.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <vector>
// file operations
void MainWindow::actionNew() { 
    canvas->clearCanvas(); 
    saveCanvasState(); 
}
void MainWindow::actionClose() { 
    this->close(); 
}
void MainWindow::actionCut() { 
    canvas->cutSelected(); 
    saveCanvasState(); 
}
void MainWindow::actionCopy() {
    canvas->copySelected();
}
void MainWindow::actionPaste() { 
    canvas->pasteClipboard(); 
    saveCanvasState(); 
}
// saving svg
void MainWindow::saveSvg() {
    QString defaultPath = QDir::homePath() + "/Desktop/my_drawing.svg";
    QString fileName = QFileDialog::getSaveFileName(this, "Save SVG", defaultPath, "SVG Files (*.svg)", nullptr, QFileDialog::DontUseNativeDialog);
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return; 
    QTextStream out(&file);
    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"800\" height=\"600\">\n";
    // write shapes in ascending z-order (bottom to top)
    for (QGraphicsItem* item : canvas->items(Qt::AscendingOrder)) {
        GraphicsObject* obj = dynamic_cast<GraphicsObject*>(item);
        if (obj) {
            out << QString::fromStdString(obj->toSvgString()) << "\n";
        }
    }
    out << "</svg>\n";
    file.close();
}

void MainWindow::actionOpen() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open SVG", "", "SVG Files (*.svg)", nullptr, QFileDialog::DontUseNativeDialog);
    if (fileName.isEmpty()) return; 
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    QString svgContent = in.readAll();
    file.close();
    SvgParser::parse(svgContent, canvas);
    // clear undo/redo stacks when loading new file
    while(!undoStack.empty()) undoStack.pop();
    while(!redoStack.empty()) redoStack.pop();
    saveCanvasState();
}

// saves current canvas as SVG string in undo stack
void MainWindow::saveCanvasState() {
    std::string currentState = "<svg>\n";
    QList<QGraphicsItem*> raw_items = canvas->items(Qt::AscendingOrder);
    for (QGraphicsItem* item : raw_items) {
        if (GraphicsObject* obj = dynamic_cast<GraphicsObject*>(item)) {
            currentState += obj->toSvgString() + "\n";
        }
    }
    currentState += "</svg>";
    // avoid duplicate states
    if (!undoStack.empty() && undoStack.top() == currentState) return; 
    undoStack.push(currentState);   
    while(!redoStack.empty()) redoStack.pop();
}
// undo and redo
void MainWindow::actionUndo() {
    if (undoStack.size() <= 1) return; 
    redoStack.push(undoStack.top());
    undoStack.pop();
    SvgParser::parse(QString::fromStdString(undoStack.top()), canvas);
}
void MainWindow::actionRedo() {
    if (redoStack.empty()) return;
    undoStack.push(redoStack.top());
    SvgParser::parse(QString::fromStdString(redoStack.top()), canvas);
    redoStack.pop();
}