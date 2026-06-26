#ifndef PARSER_H_
#define PARSER_H_

#include <QString>

// forward declaration so no circular dependency.
class Canvas; 

class SvgParser {
public:
    // takes the raw svg string and the canvas pointer to draw the shapes onto
    static void parse(const QString& content, Canvas* canvas);
};

#endif