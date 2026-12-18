#pragma once
#include "SVGDocument.hpp"

SVGDocument rectangleDemo();
SVGDocument nestedDemo(int levels = 5,
                       double step = 0.78,
                       double shift = 18,
                       double dx = 0,
                       double dy = 0,
                       double angle = 0,
                       double width = 800,
                       double height = 600);
                       
SVGDocument bezierDemo();
SVGDocument primitivesDemo();
SVGDocument gradientsDemo();
