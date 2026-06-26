#include "Canvas.h"
#include "Rectangle.h"
#include "Circle.h"
#include "RoundedRect.h"
#include "Freehand.h"
#include "Line.h"
#include "Hexagon.h"
#include "TextObj.h"
#include <cmath>
void handleMousePressResize(Canvas* canvas, QGraphicsSceneMouseEvent *event) {
    // locating items under the cursor
    QList<QGraphicsItem*> clicked_items = canvas->items(event->scenePos());
    if (clicked_items.isEmpty()) return;
    // cast to custom graphics object
    GraphicsObject* obj = dynamic_cast<GraphicsObject*>(clicked_items.first());
    if (!obj) return;
    // assigning target to the canvas state
    canvas->resizing_shape = obj;
    // convert absolute scene click to object's local coordinates
    QPointF local_click = obj->mapFromScene(event->scenePos());
    // calculate resize handles for rectangle
    if (Rectangle* r = dynamic_cast<Rectangle*>(obj)) {
        // calculate euclidean distance from click to all four corners
        double dx1 = local_click.x() - 0;      double dy1 = local_click.y() - 0;
        double dx2 = local_click.x() - r->wid; double dy2 = local_click.y() - 0;
        double dx3 = local_click.x() - r->wid; double dy3 = local_click.y() - r->ht;
        double dx4 = local_click.x() - 0;      double dy4 = local_click.y() - r->ht;
        double d1 = std::sqrt((dx1 * dx1) + (dy1 * dy1));
        double d2 = std::sqrt((dx2 * dx2) + (dy2 * dy2));
        double d3 = std::sqrt((dx3 * dx3) + (dy3 * dy3));
        double d4 = std::sqrt((dx4 * dx4) + (dy4 * dy4));
        // identify the nearest corner (1=tl, 2=tr, 3=br, 4=bl)
        double min_d = d1; canvas->resize_handle = 1; 
        if (d2 < min_d) { min_d = d2; canvas->resize_handle = 2; } 
        if (d3 < min_d) { min_d = d3; canvas->resize_handle = 3; } 
        if (d4 < min_d) { min_d = d4; canvas->resize_handle = 4; } 
        // anchor the opposite diagonal corner so the shape scales correctly
        if (canvas->resize_handle == 1) { canvas->anchor_x = r->scenePos().x() + r->wid; canvas->anchor_y = r->scenePos().y() + r->ht; }
        else if (canvas->resize_handle == 2) { canvas->anchor_x = r->scenePos().x(); canvas->anchor_y = r->scenePos().y() + r->ht; }
        else if (canvas->resize_handle == 3) { canvas->anchor_x = r->scenePos().x(); canvas->anchor_y = r->scenePos().y(); }
        else if (canvas->resize_handle == 4) { canvas->anchor_x = r->scenePos().x() + r->wid; canvas->anchor_y = r->scenePos().y(); }
    }// circles from centre
    else if (Circle* c = dynamic_cast<Circle*>(obj)) {
        canvas->resize_handle = 1; 
    }
    // lines use specific endpoints 
    else if (Line* l = dynamic_cast<Line*>(obj)) {
        // find distance to both end points
        double dx1 = local_click.x() - l->x1; double dy1 = local_click.y() - l->y1;
        double dx2 = local_click.x() - l->x2; double dy2 = local_click.y() - l->y2;
        double d1 = std::sqrt((dx1 * dx1) + (dy1 * dy1));
        double d2 = std::sqrt((dx2 * dx2) + (dy2 * dy2));
        // assigned closest point as the active handle
        if (d1 < d2) { canvas->resize_handle = 1; }
        else { canvas->resize_handle = 2; }
    }
    // calculate resize handles for text
    else if (TextObj* t = dynamic_cast<TextObj*>(obj)) {
        // determined actual rendered pixel width of the current font
        QFont font; font.setPointSize(t->font_size);
        QFontMetrics fm(font);
        double wid = fm.horizontalAdvance(QString::fromStdString(t->content));
        double ht = fm.height();
        // calculate distance to the four bounds of box
        double dx1 = local_click.x() - 0;      double dy1 = local_click.y() - 0;
        double dx2 = local_click.x() - wid;    double dy2 = local_click.y() - 0;
        double dx3 = local_click.x() - wid;    double dy3 = local_click.y() - ht;
        double dx4 = local_click.x() - 0;      double dy4 = local_click.y() - ht;
        double d1 = std::sqrt((dx1 * dx1) + (dy1 * dy1));
        double d2 = std::sqrt((dx2 * dx2) + (dy2 * dy2));
        double d3 = std::sqrt((dx3 * dx3) + (dy3 * dy3));
        double d4 = std::sqrt((dx4 * dx4) + (dy4 * dy4));
        // identify the nearest corner
        double min_d = d1; canvas->resize_handle = 1; 
        if (d2 < min_d) { min_d = d2; canvas->resize_handle = 2; } 
        if (d3 < min_d) { min_d = d3; canvas->resize_handle = 3; } 
        if (d4 < min_d) { min_d = d4; canvas->resize_handle = 4; } 
        // anchor the opposite diagonal corner
        if (canvas->resize_handle == 1) { canvas->anchor_x = t->scenePos().x() + wid; canvas->anchor_y = t->scenePos().y() + ht; }
        else if (canvas->resize_handle == 2) { canvas->anchor_x = t->scenePos().x(); canvas->anchor_y = t->scenePos().y() + ht; }
        else if (canvas->resize_handle == 3) { canvas->anchor_x = t->scenePos().x(); canvas->anchor_y = t->scenePos().y(); }
        else if (canvas->resize_handle == 4) { canvas->anchor_x = t->scenePos().x() + wid; canvas->anchor_y = t->scenePos().y(); }
    }
    // calculate resize handles for hexagon
    else if (Hexagon* hex = dynamic_cast<Hexagon*>(obj)) {
        // calculate euclidean distance from click to all four bounding box corners
        double dx1 = local_click.x() - 0;        double dy1 = local_click.y() - 0;
        double dx2 = local_click.x() - hex->wid; double dy2 = local_click.y() - 0;
        double dx3 = local_click.x() - hex->wid; double dy3 = local_click.y() - hex->ht;
        double dx4 = local_click.x() - 0;        double dy4 = local_click.y() - hex->ht;
        double d1 = std::sqrt((dx1 * dx1) + (dy1 * dy1));
        double d2 = std::sqrt((dx2 * dx2) + (dy2 * dy2));
        double d3 = std::sqrt((dx3 * dx3) + (dy3 * dy3));
        double d4 = std::sqrt((dx4 * dx4) + (dy4 * dy4));
        // identify the nearest corner
        double min_d = d1; canvas->resize_handle = 1; 
        if (d2 < min_d) { min_d = d2; canvas->resize_handle = 2; } 
        if (d3 < min_d) { min_d = d3; canvas->resize_handle = 3; } 
        if (d4 < min_d) { min_d = d4; canvas->resize_handle = 4; } 
        // anchor the opposite diagonal corner
        if (canvas->resize_handle == 1) { canvas->anchor_x = hex->scenePos().x() + hex->wid; canvas->anchor_y = hex->scenePos().y() + hex->ht; }
        else if (canvas->resize_handle == 2) { canvas->anchor_x = hex->scenePos().x(); canvas->anchor_y = hex->scenePos().y() + hex->ht; }
        else if (canvas->resize_handle == 3) { canvas->anchor_x = hex->scenePos().x(); canvas->anchor_y = hex->scenePos().y(); }
        else if (canvas->resize_handle == 4) { canvas->anchor_x = hex->scenePos().x() + hex->wid; canvas->anchor_y = hex->scenePos().y(); }
    }
    // calculate resize handles for rounded rect
    else if (RoundedRect* rr = dynamic_cast<RoundedRect*>(obj)) {
        // calculate euclidean distance from click to all four bounding box corners
        double dx1 = local_click.x() - 0;       double dy1 = local_click.y() - 0;
        double dx2 = local_click.x() - rr->wid; double dy2 = local_click.y() - 0;
        double dx3 = local_click.x() - rr->wid; double dy3 = local_click.y() - rr->ht;
        double dx4 = local_click.x() - 0;       double dy4 = local_click.y() - rr->ht;
        double d1 = std::sqrt((dx1 * dx1) + (dy1 * dy1));
        double d2 = std::sqrt((dx2 * dx2) + (dy2 * dy2));
        double d3 = std::sqrt((dx3 * dx3) + (dy3 * dy3));
        double d4 = std::sqrt((dx4 * dx4) + (dy4 * dy4));
        // identify the nearest corner
        double min_d = d1; canvas->resize_handle = 1; 
        if (d2 < min_d) { min_d = d2; canvas->resize_handle = 2; } 
        if (d3 < min_d) { min_d = d3; canvas->resize_handle = 3; } 
        if (d4 < min_d) { min_d = d4; canvas->resize_handle = 4; } 
        // anchor the opposite diagonal corner
        if (canvas->resize_handle == 1) { canvas->anchor_x = rr->scenePos().x() + rr->wid; canvas->anchor_y = rr->scenePos().y() + rr->ht; }
        else if (canvas->resize_handle == 2) { canvas->anchor_x = rr->scenePos().x(); canvas->anchor_y = rr->scenePos().y() + rr->ht; }
        else if (canvas->resize_handle == 3) { canvas->anchor_x = rr->scenePos().x(); canvas->anchor_y = rr->scenePos().y(); }
        else if (canvas->resize_handle == 4) { canvas->anchor_x = rr->scenePos().x() + rr->wid; canvas->anchor_y = rr->scenePos().y(); }
    }
    // calculate resize handles for freehand paths
    else if (Freehand* f = dynamic_cast<Freehand*>(obj)) {
        // safety check for empty arrays
        if (f->points.empty()) return;
        // dynamically scan the path to find its current bounding box limits
        double min_x = f->points[0].x(), max_x = f->points[0].x();
        double min_y = f->points[0].y(), max_y = f->points[0].y();
        for (const auto& p : f->points) {
            if (p.x() < min_x) min_x = p.x();
            if (p.x() > max_x) max_x = p.x();
            if (p.y() < min_y) min_y = p.y();
            if (p.y() > max_y) max_y = p.y();
        }
        // calculate euclidean distance from click to the four extremes of the path
        double dx1 = local_click.x() - min_x; double dy1 = local_click.y() - min_y;
        double dx2 = local_click.x() - max_x; double dy2 = local_click.y() - min_y;
        double dx3 = local_click.x() - max_x; double dy3 = local_click.y() - max_y;
        double dx4 = local_click.x() - min_x; double dy4 = local_click.y() - max_y;
        double d1 = std::sqrt((dx1 * dx1) + (dy1 * dy1));
        double d2 = std::sqrt((dx2 * dx2) + (dy2 * dy2));
        double d3 = std::sqrt((dx3 * dx3) + (dy3 * dy3));
        double d4 = std::sqrt((dx4 * dx4) + (dy4 * dy4));
        // identify the nearest extreme corner
        double min_d = d1; canvas->resize_handle = 1; 
        if (d2 < min_d) { min_d = d2; canvas->resize_handle = 2; } 
        if (d3 < min_d) { min_d = d3; canvas->resize_handle = 3; } 
        if (d4 < min_d) { min_d = d4; canvas->resize_handle = 4; } 
        // anchor the opposite bounding box corner to anchor the transformation
        if (canvas->resize_handle == 1) { canvas->anchor_x = f->scenePos().x() + max_x; canvas->anchor_y = f->scenePos().y() + max_y; }
        else if (canvas->resize_handle == 2) { canvas->anchor_x = f->scenePos().x() + min_x; canvas->anchor_y = f->scenePos().y() + max_y; }
        else if (canvas->resize_handle == 3) { canvas->anchor_x = f->scenePos().x() + min_x; canvas->anchor_y = f->scenePos().y() + min_y; }
        else if (canvas->resize_handle == 4) { canvas->anchor_x = f->scenePos().x() + max_x; canvas->anchor_y = f->scenePos().y() + min_y; }
    }
}