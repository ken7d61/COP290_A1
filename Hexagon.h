// Hexagon.h
#ifndef HEXAGON_H_
#define HEXAGON_H_

#include "GraphicsObject.h"

// Hexagon shape 
class Hexagon : public GraphicsObject {
public:
    double x_pos, y_pos; 
    double wid, ht;//parameters

    Hexagon(double x, double y);
    
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    std::string toSvgString() const override;
};

#endif