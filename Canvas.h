// Canvas.h
#ifndef CANVAS_H_
#define CANVAS_H_

#include <vector>
#include <QPointF>
#include <memory> 
#include <functional>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include "GraphicsObject.h"

// main drawing canvas - manages shapes and handles user interactions
class Canvas : public QGraphicsScene {
public:
    // tool modes: 0=select, 1=rect, 2=circle, 3=line, 4=hex, 5=text, 6=roundRect, 7=freehand, 9=resize
    int current_tool = 0; 
    int nextZValue = 0;
    double active_sw = 1.0;

    // mouse interaction tracking
    double start_x = 0.0;
    double start_y = 0.0;

    // shape being drawn or resized
    GraphicsObject* temp_shape = nullptr;
    GraphicsObject* resizing_shape = nullptr;
    int resize_handle = 0;
    double anchor_x = 0;
    double anchor_y = 0;

    Canvas(QObject* parent = nullptr) : QGraphicsScene(parent) {}
    
    // callback for undo and redo state saving
    std::function<void()> onShapeDrawnCallback = nullptr;
    std::string active_sc = "black";
    std::string active_fc = "none";

    void applyStrokeColorToSelection(const std::string& color);
    void applyFillColorToSelection(const std::string& color);
    
    // clipboard 
    double paste_x = 0;
    double paste_y = 0;
    int clip_type = 0;
    std::string clip_sc = "black";
    std::string clip_fc = "none";
    double clip_sw = 2.0;
    
    double clip_wid = 0;
    double clip_ht = 0;
    double clip_r = 0;
    double clip_x2 = 0;
    double clip_y2 = 0;
    std::string clip_text = "";
    std::vector<QPointF> clip_points; 

    void copySelected();
    void cutSelected();
    void pasteClipboard();
    void applyStrokeWidthToSelection(double width);
    void clearCanvas();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
};

#endif