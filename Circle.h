// Circle.h
#ifndef CIRCLE_H_
#define CIRCLE_H_

#include "GraphicsObject.h"
#include<QPainter>

// Circle shape with center and radius
class Circle : public GraphicsObject {
public:
    double x_pos, y_pos; // Center coordinates
    double r;            // Radius

    Circle(double x, double y, double radius);
    
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    std::string toSvgString() const override;
};

#endif