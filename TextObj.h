//header for text objects
#ifndef TEXTOBJ_H_
#define TEXTOBJ_H_

#include "GraphicsObject.h"
#include <string>

class TextObj : public GraphicsObject {
public:
// paramters
    double x_pos, y_pos;
    std::string content="";
    int font_size=24;
    //functions
    TextObj(double x, double y);
    
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    std::string toSvgString() const override;
};

#endif