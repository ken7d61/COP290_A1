//header file for rectangle objects
#ifndef RECTANGLE_H_
#define RECTANGLE_H_
#include "GraphicsObject.h"
#include<QPainter>
class Rectangle : public GraphicsObject {
public:
// parameters
    double x_pos, y_pos; 
    double wid, ht;
// functions
    Rectangle(double x, double y);
    
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    std::string toSvgString() const override;
};

#endif