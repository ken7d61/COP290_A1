//header file for rounded rectangle objects
#ifndef ROUNDEDRECT_H_
#define ROUNDEDRECT_H_

#include "GraphicsObject.h"

class RoundedRect : public GraphicsObject {
public:
//paramters
    double x_pos, y_pos;
    double wid, ht;
    // functions
    RoundedRect(double x, double y);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    std::string toSvgString() const override;
};

#endif