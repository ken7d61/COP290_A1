#include "RoundedRect.h"
#include <QPainter>
// constructor
RoundedRect::RoundedRect(double x, double y) {
    this->x_pos = x;
    this->y_pos = y;
    this->wid = 0;
    this->ht = 0;
}
// bounding box having 4 corners
QRectF RoundedRect::boundingRect() const {
    // Add 6 pixels of padding to account for the handles and prevent smearing
    return QRectF(-6, -6, wid + 12, ht + 12);
}
// for showing the rounded rectangle on canvas and when selected.
void RoundedRect::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPen pen(QColor(QString::fromStdString(sc)));
    pen.setWidthF(sw);
    painter->setPen(pen);

    if (fc != "none") {
        painter->setBrush(QBrush(QColor(QString::fromStdString(fc))));
    } else {
        painter->setBrush(Qt::NoBrush);
    }

    // Qt's function for drawing a rounded rectangle
    double mean_size = (wid + ht) / 2.0;
    double proportional_r = 0.10 * mean_size;
    painter->drawRoundedRect(x_pos, y_pos, wid, ht, proportional_r, proportional_r);
    
    if (this->isSelected()) {
        painter->setBrush(Qt::white);
        painter->setPen(Qt::black);
        
        painter->drawRect(-4, -4, 8, 8);           // Top-Left
        painter->drawRect(wid - 4, -4, 8, 8);      // Top-Right
        painter->drawRect(wid - 4, ht - 4, 8, 8);  // Bottom-Right
        painter->drawRect(-4, ht - 4, 8, 8);       // Bottom-Left
    }
}
// sending in custom svg format.
std::string RoundedRect::toSvgString() const {
    double final_x = scenePos().x() + x_pos;
    double final_y = scenePos().y() + y_pos;
    double mean_size = (wid + ht) / 2.0;
    double proportional_r = 0.10 * mean_size;
    
    return "< rrect x = \" " + std::to_string(final_x) + " \" y = \" " + std::to_string(final_y) + 
           " \" width = \" " + std::to_string(wid) + " \" height = \" " + std::to_string(ht) + 
           " \" rx = \" " + std::to_string(proportional_r) + " \" ry = \" " + std::to_string(proportional_r) +
           " \" stroke = \" " + sc + " \" stroke-width = \" " + std::to_string(sw) + 
           " \" fill = \" " + fc + " \" / >";
}