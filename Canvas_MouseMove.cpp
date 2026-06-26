#include "Canvas.h"
#include "Rectangle.h"
#include "Circle.h"
#include "RoundedRect.h"
#include "Freehand.h"
#include "Line.h"
#include "Hexagon.h"
#include <cmath>

// forward declaration of the external resize handler
extern void handleMouseMoveResize(Canvas* canvas, QGraphicsSceneMouseEvent *event);
void Canvas::mouseMoveEvent(QGraphicsSceneMouseEvent *event) {
    // routing to external file if actively resizing
    if (current_tool == 9 && resizing_shape != nullptr) {
        handleMouseMoveResize(this, event);
        update(); 
        return;   
    }
    
    // ignoring movement if we aren't currently drawing a shape
    if (temp_shape == nullptr) {
        QGraphicsScene::mouseMoveEvent(event);
        return;
    }

    double current_x = event->scenePos().x();
    double current_y = event->scenePos().y();

    if (current_tool == 1) { 
        Rectangle* rect = dynamic_cast<Rectangle*>(temp_shape);
        rect->updateGeometry(); 
        
        // calculate width and height from initial click
        double w = current_x - start_x;
        double h = current_y - start_y;
        double top_x = start_x;
        double top_y = start_y;

        // adjusting top-left anchor if dragged backwards
        if (w < 0) { 
            w = -w; top_x = current_x; 
        }
        if (h < 0) {
             h = -h; top_y = current_y; 
            }

        rect->setPos(top_x, top_y);
        rect->wid = w;
        rect->ht = h;
    } 
    else if (current_tool == 2) { 
        // circle radius is the distance from the initial click
        Circle* circ = dynamic_cast<Circle*>(temp_shape);
        double dx = current_x - start_x;
        double dy = current_y - start_y;
        circ->r = std::sqrt((dx * dx) + (dy * dy));
    } 
    else if (current_tool == 3) { 
        // line drawing is simply updating the endpoint as the mouse moves
        Line* line = dynamic_cast<Line*>(temp_shape);
        line->x2 = current_x;
        line->y2 = current_y;
    }
    else if (current_tool == 4) { 
        // hex resizing is similar to rect but with a different class
        Hexagon* hex = dynamic_cast<Hexagon*>(temp_shape);
        double w = current_x - start_x;
        double h = current_y - start_y;
        double top_x = start_x;
        double top_y = start_y;

        if (w < 0) { w = -w; top_x = current_x; }
        if (h < 0) { h = -h; top_y = current_y; }

        hex->setPos(top_x, top_y);
        hex->wid = w;
        hex->ht = h;
    }
    else if (current_tool == 6) { 
        // rounded rect resizing is the same as regular rect just with snother class
        RoundedRect* r = dynamic_cast<RoundedRect*>(temp_shape);
        double w = current_x - start_x;
        double h = current_y - start_y;
        double top_x = start_x;
        double top_y = start_y;

        if (w < 0) { w = -w; top_x = current_x; }
        if (h < 0) { h = -h; top_y = current_y; }

        r->setPos(top_x, top_y);
        r->wid = w;
        r->ht = h;
    }
    else if (current_tool == 7) {
        Freehand* f = dynamic_cast<Freehand*>(temp_shape);
        // continuously append points as mouse moves
        f->addPoint(current_x, current_y);
    }
    update();
}