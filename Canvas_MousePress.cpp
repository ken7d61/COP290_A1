#include "Canvas.h"
#include "Rectangle.h"
#include "Circle.h"
#include "RoundedRect.h"
#include "Freehand.h"
#include "Line.h"
#include "Hexagon.h"
#include "TextObj.h"
#include <memory>

// forward declaration to keep file small
extern void handleMousePressResize(Canvas* canvas, QGraphicsSceneMouseEvent *event);
void Canvas::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    // record base coordinates for pasting actions
    paste_x = event->scenePos().x();
    paste_y = event->scenePos().y();
    
    // record absolute starting coordinates for drawing math
    start_x = event->scenePos().x();
    start_y = event->scenePos().y();

    // instantiate rectangle tool
    if (current_tool == 1) { 
        auto rect = std::make_unique<Rectangle>(0, 0);
        rect->setPos(start_x, start_y);
        rect->sc = active_sc;
        rect->fc = active_fc;
        rect->sw = active_sw;
        rect->setZValue(nextZValue++);
        temp_shape = rect.get(); 
        addItem(rect.release()); 
    } 
    // instantiate circle tool
    else if (current_tool == 2) { 
        auto circ = std::make_unique<Circle>(start_x, start_y, 0);
        circ->sc = active_sc;
        circ->fc = active_fc;
        circ->sw = active_sw;
        circ->setZValue(nextZValue++);
        temp_shape = circ.get();
        addItem(circ.release());
    } 
    // instantiate line tool
    else if (current_tool == 3) { 
        auto line = std::make_unique<Line>(start_x, start_y, start_x, start_y);
        line->sc = active_sc;
        line->fc = active_fc;
        line->sw = active_sw;
        line->setZValue(nextZValue++);
        temp_shape = line.get();
        addItem(line.release());
    }
    // instantiate hexagon tool
    else if (current_tool == 4) { 
        auto hex = std::make_unique<Hexagon>(0, 0);
        hex->setPos(start_x, start_y);
        hex->sc = active_sc;
        hex->fc = active_fc;
        hex->sw = active_sw;
        hex->setZValue(nextZValue++);
        temp_shape = hex.get();
        addItem(hex.release());
    }
    // instantiate text tool
    else if (current_tool == 5) { 
        auto textObj = std::make_unique<TextObj>(0, 0);
        textObj->setPos(start_x, start_y);
        textObj->sc = active_sc; 
        textObj->fc = active_fc;
        textObj->sw = active_sw;
        // set initial font size based on current stroke width
        int new_size=static_cast<int>(active_sw);
        if (new_size < 1) new_size = 1;
        textObj->setZValue(nextZValue++);
        temp_shape = textObj.get();
        addItem(textObj.release());
    }
    // instantiate rounded rect tool
    else if (current_tool == 6) { 
        auto rRect = std::make_unique<RoundedRect>(0, 0);
        rRect->setPos(start_x, start_y);
        rRect->sc = active_sc;
        rRect->fc = active_fc;
        rRect->sw = active_sw;
        rRect->setZValue(nextZValue++);
        temp_shape = rRect.get();
        addItem(rRect.release());
    }
    // instantiate freehand line tool
    else if (current_tool == 7) { 
        auto freehand = std::make_unique<Freehand>(start_x, start_y);
        freehand->sc = active_sc;
        freehand->fc = active_fc;
        freehand->sw = active_sw;
        freehand->setZValue(nextZValue++);
        temp_shape = freehand.get();
        addItem(freehand.release());
    }
    // handle select mode
    else if (current_tool == 0) {
        // find all items exactly under the mouse cursor
        QList<QGraphicsItem*> clicked_items = items(event->scenePos());
        clearSelection(); 
        
        // pull the topmost clicked item to the absolute front layer
        if (!clicked_items.isEmpty()) {
            QGraphicsItem* top_item = clicked_items.first();
            top_item->setSelected(true); 
            top_item->setZValue(nextZValue++);
        }
        QGraphicsScene::mousePressEvent(event);
    }
    // handle resize mode
    else if (current_tool == 9) {
        // delegate complex bounds calculation to external file
        handleMousePressResize(this, event);
    }
}