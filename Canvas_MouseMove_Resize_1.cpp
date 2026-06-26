#include "Canvas.h"
#include "Rectangle.h"
#include "Circle.h"
#include "Line.h"
#include "TextObj.h"
#include <cmath>
// forward declaration to link to the second half of the checks
extern void handleMouseMoveResizePart2(Canvas* canvas, QPointF abs_pos, QPointF local_pos);
void handleMouseMoveResize(Canvas* canvas, QGraphicsSceneMouseEvent *event) {
    QPointF abs_pos = event->scenePos();
    QPointF local_pos = canvas->resizing_shape->mapFromScene(abs_pos);
    if (Rectangle* r = dynamic_cast<Rectangle*>(canvas->resizing_shape)) {
        r->updateGeometry(); 
        double new_x, new_y, new_w, new_h;
        // calculate new dimensions based on which corner is being dragged
        if (canvas->resize_handle == 1) { 
            new_x = abs_pos.x(); new_y = abs_pos.y();
            new_w = canvas->anchor_x - new_x; new_h = canvas->anchor_y - new_y;
        } else if (canvas->resize_handle == 2) { 
            new_x = canvas->anchor_x; new_y = abs_pos.y();
            new_w = abs_pos.x() - canvas->anchor_x; new_h = canvas->anchor_y - new_y;
        } else if (canvas->resize_handle == 3) { 
            new_x = canvas->anchor_x; new_y = canvas->anchor_y;
            new_w = abs_pos.x() - canvas->anchor_x; new_h = abs_pos.y() - canvas->anchor_y;
        } else { 
            new_x = abs_pos.x(); new_y = canvas->anchor_y;
            new_w = canvas->anchor_x - new_x; new_h = abs_pos.y() - canvas->anchor_y;
        }
        
        // fix inverted drags by shifting the top-left position
        if (new_w < 0) { new_x = new_x + new_w; new_w = -new_w; }
        if (new_h < 0) { new_y = new_y + new_h; new_h = -new_h; }
        
        // prevent shape from collapsing completely
        if (new_w < 10) new_w = 10;
        if (new_h < 10) new_h = 10;
        
        r->setPos(new_x, new_y);
        r->wid = new_w;
        r->ht = new_h;
    }
    else if (Circle* c = dynamic_cast<Circle*>(canvas->resizing_shape)) {
        c->updateGeometry(); 
        
        // circle radius is the distance from the fixed center
        double dx = local_pos.x() - 0;
        double dy = local_pos.y() - 0;
        double new_r = std::sqrt((dx * dx) + (dy * dy));
        
        if (new_r < 5) new_r = 5; 
        c->r = new_r;
    }
    else if (Line* l = dynamic_cast<Line*>(canvas->resizing_shape)) {
        l->updateGeometry(); 
        
        // updating only the endpoint that was grabbed
        if (canvas->resize_handle == 1) {
            l->x1 = local_pos.x();
            l->y1 = local_pos.y();
        } else {
            l->x2 = local_pos.x();
            l->y2 = local_pos.y();
        }
    }
    else if (TextObj* t = dynamic_cast<TextObj*>(canvas->resizing_shape)) {
        t->updateGeometry(); 
        
        double new_x, new_y, new_h;
        
        // text keeps aspect ratio, so we only care about the vertical drag for size
        if (canvas->resize_handle == 1) { 
            new_x = abs_pos.x(); new_y = abs_pos.y();
            new_h = canvas->anchor_y - new_y;
        } else if (canvas->resize_handle == 2) { 
            new_x = canvas->anchor_x; new_y = abs_pos.y();
            new_h = canvas->anchor_y - new_y;
        } else if (canvas->resize_handle == 3) { 
            new_x = canvas->anchor_x; new_y = canvas->anchor_y;
            new_h = abs_pos.y() - canvas->anchor_y;
        } else { 
            new_x = abs_pos.x(); new_y = canvas->anchor_y;
            new_h = abs_pos.y() - canvas->anchor_y;
        }
        
        if (new_h < 0) { new_y = new_y + new_h; new_h = -new_h; }
        if (new_h < 10) new_h = 10; 
        
        // map the dragged box height directly to font size
        t->font_size = static_cast<int>(new_h);
        
        QFont font; font.setPointSize(t->font_size);
        QFontMetrics fm(font);
        double new_w = fm.horizontalAdvance(QString::fromStdString(t->content));
        
        // shift x backwards if dragging from the left to keep the right side anchored
        if (canvas->resize_handle == 1 || canvas->resize_handle == 4) {
            new_x = canvas->anchor_x - new_w; 
        }
        
        t->setPos(new_x, new_y);
    }
    else {
        // hand off to the second file to check the remaining shape types
        handleMouseMoveResizePart2(canvas, abs_pos, local_pos);
    }
}