// Line.h
#ifndef LINE_H_
#define LINE_H_

#include "GraphicsObject.h"
#include<QPainter>

// Line shape with two endpoints
class Line : public GraphicsObject {
public:
    double x1, y1, x2, y2;

    Line(double x1, double y1, double x2, double y2);
    
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    std::string toSvgString() const override;
};

#endif