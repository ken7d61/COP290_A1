// Line.cpp
#include "Line.h"
#include <sstream>
#include <algorithm>
//constructor
Line::Line(double x1, double y1, double x2, double y2) {
    this->x1 = x1;
    this->y1 = y1;
    this->x2 = x2;
    this->y2 = y2;
}
// bounding box having 4 corners
QRectF Line::boundingRect() const {
    double min_x = std::min(x1, x2);
    double min_y = std::min(y1, y2);
    double max_x = std::max(x1, x2);
    double max_y = std::max(y1, y2);
    return QRectF(min_x - 5, min_y - 5, (max_x - min_x) + 10, (max_y - min_y) + 10);
}
// for showing the line on canvas and when selected.
void Line::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPen pen(QColor(QString::fromStdString(sc)));
    pen.setWidthF(sw);
    painter->setPen(pen);
    painter->drawLine(QPointF(x1, y1), QPointF(x2, y2));
    if (this->isSelected()) {
        painter->setBrush(Qt::white);
        // draw handles at both endpoints
        painter->drawRect(x1 - 4, y1 - 4, 8, 8);
        painter->drawRect(x2 - 4, y2 - 4, 8, 8);
    }
}
// svg output for line
std::string Line::toSvgString() const {
    double final_x1 = scenePos().x() + x1;
    double final_y1 = scenePos().y() + y1;
    double final_x2 = scenePos().x() + x2;
    double final_y2 = scenePos().y() + y2;
    return "< line x1 = \" " + std::to_string(final_x1) + " \" y1 = \" " + std::to_string(final_y1) + 
           " \" x2 = \" " + std::to_string(final_x2) + " \" y2 = \" " + std::to_string(final_y2) + 
           " \" stroke = \" " + sc + " \" stroke-width = \" " + std::to_string(sw) + " \" / >";
}