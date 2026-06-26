// Circle.cpp
#include "Circle.h"
#include <sstream>
//constructor
Circle::Circle(double x, double y, double radius) {
    this->x_pos = x;
    this->y_pos = y;
    this->r = radius;
}
// bounding box having 4 corners
QRectF Circle::boundingRect() const {
    return QRectF((x_pos - r) - 5, (y_pos - r) - 5, (2 * r) + 10, (2 * r) + 10);
}

void Circle::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPen pen(QColor(QString::fromStdString(sc)));
    pen.setWidthF(sw);
    painter->setPen(pen);
    if (fc != "none") {
        painter->setBrush(QBrush(QColor(QString::fromStdString(fc))));
    } else {
        painter->setBrush(Qt::NoBrush);
    }
    // draw circle at center position
    painter->drawEllipse(QRectF(x_pos - r, y_pos - r, 2 * r, 2 * r));
    if (this->isSelected()) {
        painter->setBrush(Qt::white);
        // draw resize handles at corners
        painter->drawRect((x_pos - r) - 4, (y_pos - r) - 4, 8, 8);
        painter->drawRect((x_pos + r) - 4, (y_pos - r) - 4, 8, 8);
        painter->drawRect((x_pos + r) - 4, (y_pos + r) - 4, 8, 8);
        painter->drawRect((x_pos - r) - 4, (y_pos + r) - 4, 8, 8);
    }
}
// svg output
std::string Circle::toSvgString() const {
    // save absolute coordinates for file
    double final_cx = x_pos + scenePos().x();
    double final_cy = y_pos + scenePos().y();
    return "< circle cx = \" " + std::to_string(final_cx) + " \" cy = \" " + std::to_string(final_cy) + 
           " \" r = \" " + std::to_string(r) + 
           " \" fill = \" " + fc + " \" stroke = \" " + sc + 
           " \" stroke-width = \" " + std::to_string(sw) + " \" / >";
}