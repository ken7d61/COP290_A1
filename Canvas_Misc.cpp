#include "Canvas.h"

void Canvas::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) {
    // check if we just finished a resize operation.
    if (current_tool == 9 && resizing_shape != nullptr) {
        // let go of the target shape
        resizing_shape = nullptr; 
        
        // trigger the undo or redo snapshot save
        if (onShapeDrawnCallback) {
            onShapeDrawnCallback(); 
        }
    }
    // check if we just finished drawing a new shape
    else if (temp_shape != nullptr) {
        // let go of the temporary pointer
        temp_shape = nullptr; 
        
        // trigger the undo/redo snapshot save
        if (onShapeDrawnCallback) {
            onShapeDrawnCallback(); 
        }
    } 
    // otherwise qt takes over
    else {
        QGraphicsScene::mouseReleaseEvent(event);
    }
}

void Canvas::clearCanvas() {
    // wipe all qt graphics items from memory
    clear(); 
    // reset active pointers
    temp_shape = nullptr; 
    // visually refresh the screen
    update();
}