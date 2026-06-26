#include "Rectangle.h"
#include <sstream> 
//constructor
Rectangle::Rectangle(double x, double y) {
    this->x_pos = x;
    this->y_pos = y;
}
//bounding box having 4 corners
QRectF Rectangle::boundingRect() const {
    return QRectF(-5, -5, wid + 10, ht + 10);
}
//for showing the rectangle on canvas and when selected.
void Rectangle::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPen pen(QColor(QString::fromStdString(sc)));
    pen.setWidthF(sw);
    painter->setPen(pen);
    if (fc != "none") {
        painter->setBrush(QBrush(QColor(QString::fromStdString(fc))));
    } else {
        painter->setBrush(Qt::NoBrush);
    }

    painter->drawRect(QRectF(0, 0, wid, ht));
    if (this->isSelected()) {
        painter->setBrush(Qt::white);
        // Top-Left 
        painter->drawRect(0 - 4, 0 - 4, 8, 8);
        // Top-Right 
        painter->drawRect(wid - 4, 0 - 4, 8, 8);
        // Bottom-Right 
        painter->drawRect(wid - 4, ht - 4, 8, 8);
        // Bottom-Left 
        painter->drawRect(0 - 4, ht - 4, 8, 8);
    }
}
// returning the custom svg format.
std::string Rectangle::toSvgString() const {
    double final_x = scenePos().x() + x_pos;
    double final_y = scenePos().y() + y_pos;
    return "< rect x = \" " + std::to_string(final_x) + " \" y = \" " + std::to_string(final_y) + 
           " \" width = \" " + std::to_string(wid) + " \" height = \" " + std::to_string(ht) + 
           " \" stroke = \" " + sc + " \" stroke-width = \" " + std::to_string(sw) + 
           " \" fill = \" " + fc + " \" / >";
}