// MainWindow.h - main application window with toolbar and canvas
#ifndef MAINWINDOW_H_
#define MAINWINDOW_H_
#include<stack>
#include<string>
#include <QMainWindow>
#include <QToolBar>
#include <QPushButton>
#include "Canvas.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    // undo and redo implemented with state snapshot stacks
    std::stack<std::string> undoStack;
    std::stack<std::string> redoStack;
    Canvas *canvas;
public slots:
    void setSelectMode();
    void setRectMode();
    void setCircleMode();
    void setLineMode();
    void chooseStrokeColor();
    void chooseFillColor();
    void saveSvg();
    void setHexagonMode();
    void setTextMode();
    void editText();
    void actionCopy();
    void actionCut();
    void actionPaste();
    void setResizeMode();
    void chooseStrokeWidth();
    void actionNew();
    void actionOpen();
    void setRoundedRectMode();
    void saveCanvasState();
    void actionUndo();
    void actionRedo();
    void setFreehandMode();
    void actionClose();
};
#endif