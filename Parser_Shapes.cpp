#include "Canvas.h"
#include "Rectangle.h"
#include "Circle.h"
#include "RoundedRect.h"
#include "TextObj.h"
#include <string>
#include <vector>
#include <memory>

void parseShapeGroup1(const std::string& shape, const std::vector<std::string>& tokens, Canvas* canvas) {
    // extract rect data from fixed indices
    if (shape == "rect") {
        auto r = std::make_unique<Rectangle>(0, 0);
        double read_x = std::stod(tokens[5]);
        double read_y = std::stod(tokens[10]);
        r->x_pos = 0; 
        r->y_pos = 0; 
        r->wid   = std::stod(tokens[15]);
        r->ht    = std::stod(tokens[20]);
        r->sc    = tokens[25];
        r->sw    = std::stod(tokens[30]);
        r->fc    = tokens[35];
        r->setPos(read_x, read_y);
        // maintain original layer order
        r->setZValue(canvas->nextZValue++); 
        canvas->addItem(r.release());
    } 
    // extract circle data from fixed indices
    else if (shape == "circle") {
        auto c = std::make_unique<Circle>(0, 0, 0);
        double read_x = std::stod(tokens[5]);
        double read_y = std::stod(tokens[10]);
        c->x_pos = 0; 
        c->y_pos = 0; 
        c->r     = std::stod(tokens[15]);
        c->fc    = tokens[20];            
        c->sc    = tokens[25];            
        c->sw    = std::stod(tokens[30]); 
        c->setPos(read_x, read_y);
        c->setZValue(canvas->nextZValue++);
        canvas->addItem(c.release());
    }
    // extract rounded rect data from fixed indices
    else if (shape == "rrect") {
        auto rr = std::make_unique<RoundedRect>(0, 0);
        double read_x = std::stod(tokens[5]);
        double read_y = std::stod(tokens[10]);
        rr->x_pos = 0;
        rr->y_pos = 0;
        rr->wid   = std::stod(tokens[15]);
        rr->ht    = std::stod(tokens[20]);
        rr->sc    = tokens[35];
        rr->sw    = std::stod(tokens[40]);
        rr->fc    = tokens[45];
        rr->setPos(read_x, read_y);
        rr->setZValue(canvas->nextZValue++);
        canvas->addItem(rr.release());
    }
    // extract text data and adjust baseline offset
    else if (shape == "text") {
        auto t = std::make_unique<TextObj>(0, 0);
        double read_x = std::stod(tokens[5]);
        double read_y = std::stod(tokens[10]) - 24.0; 
        t->x_pos = 0;
        t->y_pos = 0;
        t->sc    = tokens[25];
        t->content = tokens[28];
        t->setPos(read_x, read_y);
        t->setZValue(canvas->nextZValue++);
        canvas->addItem(t.release());
    }
}