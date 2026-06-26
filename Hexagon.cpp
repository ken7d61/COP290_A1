// Hexagon.cpp
#include "Hexagon.h"
#include <QPainter>
#include <QPolygonF>
//constructor
Hexagon::Hexagon(double x, double y) {
    this->x_pos = x;
    this->y_pos = y;
    this->wid = 0;
    this->ht = 0;
}
// bounding box having 4 corners
QRectF Hexagon::boundingRect() const {
    return QRectF(-6, -6, wid + 12, ht + 12);
}
// for showing the hexagon on canvas and when selected.
void Hexagon::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPen pen(QColor(QString::fromStdString(sc)));
    pen.setWidthF(sw);
    painter->setPen(pen);
    if (fc != "none") {
        painter->setBrush(QBrush(QColor(QString::fromStdString(fc))));
    } else {
        painter->setBrush(Qt::NoBrush);
    }
    // create hexagon with 6 points
    QPolygonF hex;
    hex << QPointF(x_pos + (wid / 2.0), y_pos)                
        << QPointF(x_pos + wid, y_pos + (ht * 0.25))          
        << QPointF(x_pos + wid, y_pos + (ht * 0.75))          
        << QPointF(x_pos + (wid / 2.0), y_pos + ht)           
        << QPointF(x_pos, y_pos + (ht * 0.75))                
        << QPointF(x_pos, y_pos + (ht * 0.25));               
    painter->drawPolygon(hex);
    if (this->isSelected()) {
        painter->setBrush(Qt::white);
        painter->setPen(Qt::black);
        painter->drawRect(-4, -4, 8, 8);
        painter->drawRect(wid - 4, -4, 8, 8);
        painter->drawRect(wid - 4, ht - 4, 8, 8);
        painter->drawRect(-4, ht - 4, 8, 8);
    }
}
// sending in custom svg format.
std::string Hexagon::toSvgString() const {
    double final_x = scenePos().x() + x_pos;
    double final_y = scenePos().y() + y_pos;
    std::string pts = 
        std::to_string(final_x + (wid/2.0)) + " , " + std::to_string(final_y) + " " +
        std::to_string(final_x + wid) + " , " + std::to_string(final_y + (ht*0.25)) + " " +
        std::to_string(final_x + wid) + " , " + std::to_string(final_y + (ht*0.75)) + " " +
        std::to_string(final_x + (wid/2.0)) + " , " + std::to_string(final_y + ht) + " " +
        std::to_string(final_x) + " , " + std::to_string(final_y + (ht*0.75)) + " " +
        std::to_string(final_x) + " , " + std::to_string(final_y + (ht*0.25));
    return "< polygon points = \" " + pts + " \" stroke = \" " + sc + 
           " \" stroke-width = \" " + std::to_string(sw) + 
           " \" fill = \" " + fc + " \" / >";
}