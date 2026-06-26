//header file for graphics objects
#ifndef GRAPHICS_OBJECT_H_
#define GRAPHICS_OBJECT_H_

#include <QGraphicsItem>
#include <string>

class GraphicsObject : public QGraphicsItem {
public:
void updateGeometry() {
        prepareGeometryChange();
    }
    double wid = 0.0;
    double ht = 0.0;
    double sw = 2.0;
    std::string sc = "black";
    std::string fc = "none";
    //defining the paramters
    //defining functions
    GraphicsObject(QGraphicsItem *parent = nullptr) : QGraphicsItem(parent) {
        setFlag(QGraphicsItem::ItemIsMovable);
        setFlag(QGraphicsItem::ItemIsSelectable);
    }

    virtual ~GraphicsObject() {}
    virtual std::string toSvgString() const = 0;
};
#endif