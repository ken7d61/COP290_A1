#include "TextObj.h"
#include <QPainter>
#include <QFont>
#include <QFontMetricsF>
//constructor
TextObj::TextObj(double x, double y) {
    this->x_pos = x;
    this->y_pos = y;
    this->content = "Text"; 
    this->font_size = 24;   
}
//bounding box having 4 corners
QRectF TextObj::boundingRect() const {
    QFont font;
    font.setPointSize(font_size);
    QFontMetrics fm(font);
    
    int wid = fm.horizontalAdvance(QString::fromStdString(content));
    int ht = fm.height();
    return QRectF(-6, -6, wid + 12, ht + 12);
}
//for showing the text on canvas and when selected.
void TextObj::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QFont font;
    font.setPointSize(font_size);
    painter->setFont(font);
    painter->setPen(QPen(QColor(QString::fromStdString(sc))));
    
    QFontMetrics fm(font);
    // draw text from the exact bounding box top-left corner
    painter->drawText(0, fm.ascent(), QString::fromStdString(content));

    // Draw the visual handles
    if (this->isSelected()) {
        int wid = fm.horizontalAdvance(QString::fromStdString(content));
        int ht = fm.height();
        
        painter->setBrush(Qt::white);
        painter->setPen(Qt::black); 
        painter->drawRect(-4, -4, 8, 8); 
        painter->drawRect(wid - 4, -4, 8, 8); 
        painter->drawRect(wid - 4, ht - 4, 8, 8); 
        painter->drawRect(-4, ht - 4, 8, 8); 
    }
}
//sending in custom svg format.
std::string TextObj::toSvgString() const {
    double final_x = scenePos().x() + x_pos;
    double final_y = scenePos().y() + y_pos;
    
    return "< text x = \" " + std::to_string(final_x) + " \" y = \" " + std::to_string(final_y + 24.0) + 
           " \" font-family = \" Arial \" font-size = \" 24 \" fill = \" " + sc + 
           " \" > " + content + " < / text >";
}