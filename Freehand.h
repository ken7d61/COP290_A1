// Freehand.h
#ifndef FREEHAND_H_
#define FREEHAND_H_

#include "GraphicsObject.h"
#include <vector>
#include <QPointF>

// freehand drawing tool -storing  path as series of points
class Freehand : public GraphicsObject {
public:
    std::vector<QPointF> points;

    Freehand(double start_x, double start_y);
    
    void addPoint(double x, double y);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    std::string toSvgString() const override;
};

#endif