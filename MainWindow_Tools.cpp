// MainWindow_Tools.cpp - tool mode setters and color/width selection
#include "MainWindow.h"
#include "TextObj.h"
#include <QColorDialog>
#include <QInputDialog>

// tool mode functions
void MainWindow::setSelectMode() { 
    canvas->current_tool = 0; }
void MainWindow::setRectMode()   { 
    canvas->current_tool = 1; }
void MainWindow::setCircleMode() { 
    canvas->current_tool = 2; }
void MainWindow::setLineMode()   { 
    canvas->current_tool = 3; }
void MainWindow::setHexagonMode() { 
    canvas->current_tool = 4; }
void MainWindow::setTextMode() { 
    canvas->current_tool = 5; }
void MainWindow::setRoundedRectMode() { 
    canvas->current_tool = 6; }
void MainWindow::setFreehandMode() { 
    canvas->current_tool = 7; }
void MainWindow::setResizeMode() { 
    canvas->current_tool = 9; }
// for stroke color
void MainWindow::chooseStrokeColor() {
    QColor color = QColorDialog::getColor(Qt::black, this, "Pick Stroke Color");
    if (color.isValid()) {
        canvas->applyStrokeColorToSelection(color.name().toStdString());
        saveCanvasState();
    }
}
// for stroke width
void MainWindow::chooseStrokeWidth() {
    bool ok;
    double newWidth = QInputDialog::getDouble(this, "Pick Stroke Width", 
                                              "Enter new stroke width (px):", 
                                              canvas->active_sw, 1.0, 50.0, 1, &ok);
    if (ok) {
        canvas->applyStrokeWidthToSelection(newWidth);
        saveCanvasState();
    }
}
// for fill color
void MainWindow::chooseFillColor() {
    QColor color = QColorDialog::getColor(Qt::white, this, "Pick Fill Color");
    if (color.isValid()) {
        canvas->applyFillColorToSelection(color.name().toStdString());
        saveCanvasState();
    }
}
// for text editing 
void MainWindow::editText() {
    QList<QGraphicsItem*> selected = canvas->selectedItems();
    if (selected.isEmpty()) return;
    for (QGraphicsItem* item : selected) {
        TextObj* txtObj = dynamic_cast<TextObj*>(item);
        if (txtObj) {
            bool ok;
            QString newText = QInputDialog::getText(this, "Edit Text", 
                                                    "Enter new text:", 
                                                    QLineEdit::Normal, 
                                                    QString::fromStdString(txtObj->content), 
                                                    &ok);
            if (ok && !newText.isEmpty()) {
                txtObj->content = newText.toStdString();
                canvas->update();
                saveCanvasState();
            }
        }
    }
}