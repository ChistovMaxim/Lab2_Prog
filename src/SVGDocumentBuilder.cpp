#include "SVGDocumentBuilder.hpp"

#include <utility>

SVGDocumentBuilder::SVGDocumentBuilder() : document_(800, 600) {
}

SVGDocumentBuilder& SVGDocumentBuilder::setSize(double width, double height) {
    document_.setSize(width, height);
    return *this;
}

SVGDocumentBuilder&
SVGDocumentBuilder::setViewBox(double x, double y, double width, double height) {
    document_.setViewBox(x, y, width, height);
    return *this;
}

SVGDocumentBuilder& SVGDocumentBuilder::addElement(std::unique_ptr<SVGElement> element) {
    document_.addElement(std::move(element));
    return *this;
}

SVGDocumentBuilder& SVGDocumentBuilder::addDefinition(std::unique_ptr<SVGElement> element) {
    document_.addDefinition(std::move(element));
    return *this;
}

SVGDocumentBuilder& SVGDocumentBuilder::addGradient(std::unique_ptr<SVGElement> element) {
    return addDefinition(std::move(element));
}

SVGDocument SVGDocumentBuilder::build() {
    return std::move(document_);
}
