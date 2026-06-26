// Freehand.cpp
#include "Freehand.h"
#include <QPainter>
#include <algorithm>
// constructor
Freehand::Freehand(double start_x, double start_y) {
    points.push_back(QPointF(start_x, start_y));
    this->fc = "none";
}
// adding point to path
void Freehand::addPoint(double x, double y) {
    prepareGeometryChange();
    points.push_back(QPointF(x, y));
}
// bounding box for freehand path
QRectF Freehand::boundingRect() const {
    if (points.empty()) return QRectF();
    double min_x = points[0].x(), max_x = points[0].x();
    double min_y = points[0].y(), max_y = points[0].y();
    for (const auto& p : points) {
        if (p.x() < min_x) min_x = p.x();
        if (p.x() > max_x) max_x = p.x();
        if (p.y() < min_y) min_y = p.y();
        if (p.y() > max_y) max_y = p.y();
    }
    return QRectF(min_x - 6, min_y - 6, (max_x - min_x) + 12, (max_y - min_y) + 12);
}
void Freehand::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QPen pen(QColor(QString::fromStdString(sc)));
    pen.setWidthF(sw);
    pen.setCapStyle(Qt::RoundCap); 
    pen.setJoinStyle(Qt::RoundJoin);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
    // connecting all points in path
    for (size_t i = 1; i < points.size(); ++i) {
        painter->drawLine(points[i-1], points[i]);
    }
    if (this->isSelected() && !points.empty()) {
        double min_x = points[0].x(), max_x = points[0].x();
        double min_y = points[0].y(), max_y = points[0].y();
        for (const auto& p : points) {
            if (p.x() < min_x) min_x = p.x();
            if (p.x() > max_x) max_x = p.x();
            if (p.y() < min_y) min_y = p.y();
            if (p.y() > max_y) max_y = p.y();
        }
        painter->setBrush(Qt::white);
        painter->setPen(Qt::black);
        painter->drawRect(min_x - 4, min_y - 4, 8, 8);
        painter->drawRect(max_x - 4, min_y - 4, 8, 8);
        painter->drawRect(max_x - 4, max_y - 4, 8, 8);
        painter->drawRect(min_x - 4, max_y - 4, 8, 8);
    }
}
// svg output for path
std::string Freehand::toSvgString() const {
    std::string pts_str = "";
    for (const auto& p : points) {
        double final_px = scenePos().x() + p.x();
        double final_py = scenePos().y() + p.y();
        pts_str += std::to_string(final_px) + " , " + std::to_string(final_py) + " ";
    }
    return "< polyline points = \" " + pts_str + " \" stroke = \" " + sc + 
           " \" stroke-width = \" " + std::to_string(sw) + " \" fill = \" none \" / >";
}