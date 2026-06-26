// MainWindow.cpp - sets up main window with toolbar and canvas
#include "MainWindow.h"
#include <QGraphicsView>
#include <memory>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Micro-Vector Editor");
    resize(800, 600);
    canvas = std::make_unique<Canvas>(this).release(); 
    canvas->setSceneRect(0, 0, 800, 600);
    // callback to save state after drawing
    canvas->onShapeDrawnCallback = [this]() {
        this->saveCanvasState();
    };
    auto view = std::make_unique<QGraphicsView>(canvas, this);
    view->setBackgroundBrush(Qt::white);
    setCentralWidget(view.release()); 
    QToolBar *toolbar = addToolBar("Main Toolbar");
    // file operations
    // all the buttons
    auto btnNew = std::make_unique<QPushButton>("New", this);
    connect(btnNew.get(), SIGNAL(clicked()), this, SLOT(actionNew()));
    toolbar->addWidget(btnNew.release());
    auto btnOpen = std::make_unique<QPushButton>("Open", this);
    connect(btnOpen.get(), SIGNAL(clicked()), this, SLOT(actionOpen()));
    toolbar->addWidget(btnOpen.release());
    auto btnSave = std::make_unique<QPushButton>("Save SVG", this);
    connect(btnSave.get(), SIGNAL(clicked()), this, SLOT(saveSvg()));
    toolbar->addWidget(btnSave.release());
    auto btnClose = std::make_unique<QPushButton>("Close", this);
    connect(btnClose.get(), SIGNAL(clicked()), this, SLOT(actionClose()));
    toolbar->addWidget(btnClose.release());
    toolbar->addSeparator();
    // clipboard operations
    auto btnCut = std::make_unique<QPushButton>("Cut", this);
    connect(btnCut.get(), SIGNAL(clicked()), this, SLOT(actionCut()));
    toolbar->addWidget(btnCut.release());
    auto btnCopy = std::make_unique<QPushButton>("Copy", this);
    connect(btnCopy.get(), SIGNAL(clicked()), this, SLOT(actionCopy()));
    toolbar->addWidget(btnCopy.release());
    auto btnPaste = std::make_unique<QPushButton>("Paste", this);
    connect(btnPaste.get(), SIGNAL(clicked()), this, SLOT(actionPaste()));
    toolbar->addWidget(btnPaste.release());
    toolbar->addSeparator();
    auto btnUndo = std::make_unique<QPushButton>("Undo", this);
    connect(btnUndo.get(), SIGNAL(clicked()), this, SLOT(actionUndo()));
    toolbar->addWidget(btnUndo.release());
    auto btnRedo = std::make_unique<QPushButton>("Redo", this);
    connect(btnRedo.get(), SIGNAL(clicked()), this, SLOT(actionRedo()));
    toolbar->addWidget(btnRedo.release());
    toolbar->addSeparator();
    // drawing tools
    auto btnSelect = std::make_unique<QPushButton>("Select", this);
    connect(btnSelect.get(), SIGNAL(clicked()), this, SLOT(setSelectMode()));
    toolbar->addWidget(btnSelect.release());
    auto btnResize = std::make_unique<QPushButton>("Resize", this);
    connect(btnResize.get(), SIGNAL(clicked()), this, SLOT(setResizeMode()));
    toolbar->addWidget(btnResize.release());
    auto btnRect = std::make_unique<QPushButton>("Rectangle", this);
    connect(btnRect.get(), SIGNAL(clicked()), this, SLOT(setRectMode()));
    toolbar->addWidget(btnRect.release());
    auto btnRounded = std::make_unique<QPushButton>("Round Rect", this);
    connect(btnRounded.get(), SIGNAL(clicked()), this, SLOT(setRoundedRectMode()));
    toolbar->addWidget(btnRounded.release());
    auto btnCircle = std::make_unique<QPushButton>("Circle", this);
    connect(btnCircle.get(), SIGNAL(clicked()), this, SLOT(setCircleMode()));
    toolbar->addWidget(btnCircle.release());
    auto btnLine = std::make_unique<QPushButton>("Line", this);
    connect(btnLine.get(), SIGNAL(clicked()), this, SLOT(setLineMode()));
    toolbar->addWidget(btnLine.release());
    auto btnHexagon = std::make_unique<QPushButton>("Hexagon", this);
    connect(btnHexagon.get(), SIGNAL(clicked()), this, SLOT(setHexagonMode()));
    toolbar->addWidget(btnHexagon.release());
    auto btnFreehand = std::make_unique<QPushButton>("Pencil", this);
    connect(btnFreehand.get(), SIGNAL(clicked()), this, SLOT(setFreehandMode()));
    toolbar->addWidget(btnFreehand.release());
    auto btnText = std::make_unique<QPushButton>("Text", this);
    connect(btnText.get(), SIGNAL(clicked()), this, SLOT(setTextMode()));
    toolbar->addWidget(btnText.release());
    auto btnEditText = std::make_unique<QPushButton>("Edit Text", this);
    connect(btnEditText.get(), SIGNAL(clicked()), this, SLOT(editText()));
    toolbar->addWidget(btnEditText.release());
    toolbar->addSeparator();
    // color and width controls
    auto btnStrokeColor = std::make_unique<QPushButton>("Pick Stroke Color", this);
    connect(btnStrokeColor.get(), SIGNAL(clicked()), this, SLOT(chooseStrokeColor()));
    toolbar->addWidget(btnStrokeColor.release());
    auto btnStrokeWidth = std::make_unique<QPushButton>("Stroke Width", this);
    connect(btnStrokeWidth.get(), SIGNAL(clicked()), this, SLOT(chooseStrokeWidth()));
    toolbar->addWidget(btnStrokeWidth.release());
    auto btnFillColor = std::make_unique<QPushButton>("Pick Fill Color", this);
    connect(btnFillColor.get(), SIGNAL(clicked()), this, SLOT(chooseFillColor()));
    toolbar->addWidget(btnFillColor.release());
    saveCanvasState();
}