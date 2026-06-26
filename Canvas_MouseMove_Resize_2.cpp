#include "Canvas.h"
#include "Hexagon.h"
#include "RoundedRect.h"
#include "Freehand.h"
#include <cmath>

void handleMouseMoveResizePart2(Canvas* canvas, QPointF abs_pos, QPointF local_pos) {
    if (Hexagon* hex = dynamic_cast<Hexagon*>(canvas->resizing_shape)) {
        hex->updateGeometry(); 
        double new_x, new_y, new_w, new_h;
        // recalculate hexagon bounding box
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
        
        hex->setPos(new_x, new_y);
        hex->wid = new_w;
        hex->ht = new_h;
    }
    else if (RoundedRect* rr = dynamic_cast<RoundedRect*>(canvas->resizing_shape)) {
        rr->updateGeometry(); 
        
        double new_x, new_y, new_w, new_h;
        
        // recalculate rounded rect bounding box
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
        rr->setPos(new_x, new_y);
        rr->wid = new_w;
        rr->ht = new_h;
    }
    else if (Freehand* f = dynamic_cast<Freehand*>(canvas->resizing_shape)) {
        if (f->points.empty()) return;
        f->updateGeometry(); 
        
        // finding current extremes of the freehand path
        double min_x = f->points[0].x(), max_x = f->points[0].x();
        double min_y = f->points[0].y(), max_y = f->points[0].y();
        for (const auto& p : f->points) {
            if (p.x() < min_x) min_x = p.x();
            if (p.x() > max_x) max_x = p.x();
            if (p.y() < min_y) min_y = p.y();
            if (p.y() > max_y) max_y = p.y();
        }
        double old_w = max_x - min_x;
        double old_h = max_y - min_y;
        
        // preventing division by zero for perfectly straight lines
        if (old_w == 0) old_w = 1;
        if (old_h == 0) old_h = 1;
        
        double new_x, new_y, new_w, new_h;
        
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
        // fixed inverted drags by shifting the top-left position
        if (new_w < 0) { new_w = -new_w; }
        if (new_h < 0) { new_h = -new_h; }
        if (new_w < 10) new_w = 10;
        if (new_h < 10) new_h = 10;
        
        // calculated ratio of new size to old size
        double scale_x = new_w / old_w;
        double scale_y = new_h / old_h;
        
        QPointF local_anchor = f->mapFromScene(canvas->anchor_x, canvas->anchor_y);
        
        // scale each point relative to the fixed anchor
        for (auto& p : f->points) {
            double px = local_anchor.x() + (p.x() - local_anchor.x()) * scale_x;
            double py = local_anchor.y() + (p.y() - local_anchor.y()) * scale_y;
            p.setX(px);
            p.setY(py);
        }
    }
}