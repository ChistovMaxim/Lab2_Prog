#pragma once

#include "SVGDocument.hpp"

#include <string>

class Chessboard {

private:

    int columns_;
    int rows_;
    double cellSize_;
    std::string light_;
    std::string dark_;

public:
    Chessboard(int columns, int rows, double cellSize, std::string light, std::string dark);
    
    SVGDocument create(double canvasWidth, double canvasHeight) const;
};
