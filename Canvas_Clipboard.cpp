#include "Canvas.h"
#include "Rectangle.h"
#include "Circle.h"
#include "RoundedRect.h"
#include "Freehand.h"
#include "Line.h"
#include "Hexagon.h"
#include "TextObj.h"
#include <memory>
void Canvas::copySelected() {
    QList<QGraphicsItem*> items = selectedItems();
    // leave if nothing is selected
    if (items.isEmpty()) return;
    GraphicsObject* obj = dynamic_cast<GraphicsObject*>(items.first());
    if (!obj) return;
    // saving the basic appearance traits
    clip_sc = obj->sc;
    clip_fc = obj->fc;
    clip_sw = obj->sw;
    // saving the original position 
    paste_x = obj->scenePos().x();
    paste_y = obj->scenePos().y();

    // figure out what shape and save dimensions
    if (Rectangle* r = dynamic_cast<Rectangle*>(obj)) {
        clip_type = 1;
        clip_wid = r->wid;
        clip_ht = r->ht;
    } 
    else if (Circle* c = dynamic_cast<Circle*>(obj)) {
        clip_type = 2;
        clip_r = c->r;
    } 
    else if (Line* l = dynamic_cast<Line*>(obj)) {
        clip_type = 3;
        clip_wid = l->x2 - l->x1; 
        clip_ht = l->y2 - l->y1;
    } 
    else if (Hexagon* h = dynamic_cast<Hexagon*>(obj)) {
        clip_type = 4;
        clip_wid = h->wid;
        clip_ht = h->ht;
    } 
    else if (TextObj* t = dynamic_cast<TextObj*>(obj)) {
        clip_type = 5;
        clip_text = t->content;
    } 
    else if (RoundedRect* rr = dynamic_cast<RoundedRect*>(obj)) {
        clip_type = 6;
        clip_wid = rr->wid;
        clip_ht = rr->ht;
    } 
    else if (Freehand* f = dynamic_cast<Freehand*>(obj)) {
        clip_type = 7;
        clip_points = f->points;
    }
}

void Canvas::cutSelected() {
    QList<QGraphicsItem*> selected = selectedItems();
    if (selected.isEmpty()) return;

    // copy the item data 
    copySelected(); 

    // remove from canvas and free memory
    QGraphicsItem* item = selected.first();
    removeItem(item);
    delete item; 
    update();
}

void Canvas::pasteClipboard() {
    // do nothing if clipboard is empty
    if (clip_type == 0) return; 
    // shift the paste location down and right so it does nott overlap perfectly
    paste_x += 20;
    paste_y += 20;
    // make asmart pointer for the new shape
    std::unique_ptr<GraphicsObject> new_shape_ptr = nullptr;
    // reconstruct the shape based on saved id
    if (clip_type == 1) {
        auto r = std::make_unique<Rectangle>(0, 0);
        r->wid = clip_wid;
        r->ht = clip_ht;
        new_shape_ptr = std::move(r);
    } 
    else if (clip_type == 2) {
        auto c = std::make_unique<Circle>(paste_x, paste_y, clip_r);
        new_shape_ptr = std::move(c);
    } 
    else if (clip_type == 3) {
        auto l = std::make_unique<Line>(paste_x, paste_y, paste_x + clip_wid, paste_y + clip_ht);
        new_shape_ptr = std::move(l);
    } 
    else if (clip_type == 4) {
        auto h = std::make_unique<Hexagon>(0, 0);
        h->wid = clip_wid;
        h->ht = clip_ht;
        new_shape_ptr = std::move(h);
    } 
    else if (clip_type == 5) {
        auto t = std::make_unique<TextObj>(0, 0);
        t->content = clip_text;
        new_shape_ptr = std::move(t);
    } 
    else if (clip_type == 6) {
        auto rr = std::make_unique<RoundedRect>(0, 0);
        rr->wid = clip_wid;
        rr->ht = clip_ht;
        new_shape_ptr = std::move(rr);
    } 
    else if (clip_type == 7) {
        auto f = std::make_unique<Freehand>(0, 0);
        f->points = clip_points;
        new_shape_ptr = std::move(f);
    }
    // if we successfully made a shape,apply the remaining stats
    if (new_shape_ptr) {
        new_shape_ptr->sc = clip_sc;
        new_shape_ptr->fc = clip_fc;
        new_shape_ptr->sw = clip_sw;
        // forced the pasted item to top layer
        new_shape_ptr->setZValue(nextZValue++);
        double next_z = 1.0;
        QList<QGraphicsItem*> canvas_items = items();
        if (!canvas_items.isEmpty()) {
            next_z = canvas_items.first()->zValue() + 1.0;
        }
        new_shape_ptr->setZValue(next_z);
        
        // lines and circles handle their own coordinates during creation
        if (clip_type != 2 && clip_type != 3 ) {
            new_shape_ptr->setPos(paste_x, paste_y);
        }
        
        // release ownership to qt scene
        addItem(new_shape_ptr.release());
    }
}