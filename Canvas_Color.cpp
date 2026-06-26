#include "Canvas.h"
#include "TextObj.h"

void Canvas::applyStrokeColorToSelection(const std::string& color) {
    // updated the global state for future shapes
    active_sc = color; 
    
    // iterating over all currently selected items
    for (QGraphicsItem* item : selectedItems()) {
        // verify the item is a correct graphics object
        if (GraphicsObject* obj = dynamic_cast<GraphicsObject*>(item)) {
            // apply the new stroke color
            obj->sc = color;
        }
    }
    // refresh canvas to show changes
    update(); 
}

void Canvas::applyStrokeWidthToSelection(double width) {
    // updated the global state for future shapes
    active_sw = width; 
    
    // iterate over all currently selected items
    for (QGraphicsItem* item : selectedItems()) {
        // verify the item is a correct graphics object
        if (GraphicsObject* obj = dynamic_cast<GraphicsObject*>(item)) {
            // apply normal stroke width
            obj->sw = width;
            
            // if the object is text hijack the width for font size
            if (TextObj* txt=dynamic_cast<TextObj*>(obj)){
                int new_size=static_cast<int>(width);
                // enforce a minimum font size to prevent invisible text
                if (new_size < 1) new_size = 1;
                txt->font_size=new_size;
            }
        }
    }
    // refresh canvas to show changes
    update(); 
}

void Canvas::applyFillColorToSelection(const std::string& color) {
    // updated the global state for future shapes
    active_fc = color; 
    
    // iterate over all currently selected items
    for (QGraphicsItem* item : selectedItems()) {
        // verify the item is a valid graphics object
        if (GraphicsObject* obj = dynamic_cast<GraphicsObject*>(item)) {
            // apply the new fill color
            obj->fc = color;
        }
    }
    // refresh canvas to show changes
    update(); 
}