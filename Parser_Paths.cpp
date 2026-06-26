#include "Canvas.h"
#include "Hexagon.h"
#include "Line.h"
#include "Freehand.h"
#include <string>
#include <vector>
#include <memory>

void parseShapeGroup2(const std::string& shape, const std::vector<std::string>& tokens, Canvas* canvas) {
    // calculated hexagon bounds from polygon string
    if (shape == "polygon") {
        auto h = std::make_unique<Hexagon>(0, 0);
        double read_x = std::stod(tokens[17]); 
        double read_y = std::stod(tokens[7]);  
        h->x_pos = 0;
        h->y_pos = 0;
        h->wid   = std::stod(tokens[8]) - read_x; 
        h->ht    = std::stod(tokens[16]) - read_y;
        h->sc    = tokens[27];
        h->sw    = std::stod(tokens[32]);
        h->fc    = tokens[37];
        h->setPos(read_x, read_y);
        h->setZValue(canvas->nextZValue++);
        canvas->addItem(h.release());
    }
    // calculated relative endpoints for line
    else if (shape == "line") {
        auto l = std::make_unique<Line>(0, 0, 0, 0);
        double read_x1 = std::stod(tokens[5]);
        double read_y1 = std::stod(tokens[10]);
        l->x1 = 0; 
        l->y1 = 0;
        l->x2 = std::stod(tokens[15]) - read_x1; 
        l->y2 = std::stod(tokens[20]) - read_y1;
        l->sc = tokens[25];
        l->sw = std::stod(tokens[30]);
        l->setPos(read_x1, read_y1); 
        l->setZValue(canvas->nextZValue++);
        canvas->addItem(l.release());
    }
    // read freehand point arrays in order
    else if (shape == "polyline") {
        auto f = std::make_unique<Freehand>(0, 0);
        f->points.clear();
        int i = 5;
        // extract all coordinate pairs until quote ends
        while (i < tokens.size() && tokens[i] != "\"") {
            f->points.push_back(QPointF(std::stod(tokens[i]), std::stod(tokens[i+2])));
            i += 3;
        }
        if (i + 9 < tokens.size()) {
            f->sc = tokens[i+4];
            f->sw = std::stod(tokens[i+9]);
        }
        f->setPos(0, 0); 
        f->setZValue(canvas->nextZValue++);
        canvas->addItem(f.release());
    }
}