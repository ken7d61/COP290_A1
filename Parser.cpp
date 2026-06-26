#include "Parser.h"
#include "Canvas.h"
#include <QTextStream>
#include <sstream>
#include <vector>

// external helpers to keep file small
extern void parseShapeGroup1(const std::string& shape, const std::vector<std::string>& tokens, Canvas* canvas);
extern void parseShapeGroup2(const std::string& shape, const std::vector<std::string>& tokens, Canvas* canvas);

void SvgParser::parse(const QString& content, Canvas* canvas) {
    if (!canvas) return;
    
    // reset canvas state before loading new file
    canvas->clearCanvas();
    canvas->nextZValue = 0; 
    
    QString localContent = content;
    QTextStream in(&localContent);
    bool is_first_line = true;

    // iterate through the string line by line
    while (!in.atEnd()) {
        QString qline = in.readLine();
        
        // skip the main svg wrapper tag
        if (is_first_line) {
            is_first_line = false;
            continue; 
        }
        std::string line = qline.toStdString();
        std::stringstream ss(line);
        std::vector<std::string> tokens;
        std::string temp;
        // extracted words separated by spaces into an array
        while (ss >> temp) {
            tokens.push_back(temp);
        }

        // skipped bad lines
        if (tokens.size() < 2 || tokens[0] != "<") continue; 

        std::string shape = tokens[1];

        // safely delegatted to helpers to prevent crashing on bad data
        try {
            parseShapeGroup1(shape, tokens, canvas);
            parseShapeGroup2(shape, tokens, canvas);
        } catch (...) {
            continue;
        }
    } 
    
    canvas->update();
}