#pragma once

#include "SVGDocument.hpp"

class SVGDocumentBuilder {
private:
    SVGDocument document_;

public:
    SVGDocumentBuilder();
    SVGDocumentBuilder& setSize(double width, double height);
    SVGDocumentBuilder& setViewBox(double x, double y, double width, double height);
    SVGDocumentBuilder& addElement(std::unique_ptr<SVGElement> element);
    SVGDocumentBuilder& addDefinition(std::unique_ptr<SVGElement> definition);
    SVGDocumentBuilder& addGradient(std::unique_ptr<SVGElement> gradient);
    SVGDocument build();
};
