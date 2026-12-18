#pragma once

#include "SVGElement.hpp"

#include <filesystem>
#include <vector>

class SVGDocument {
private:
    double width_;
    double height_;
    double viewX_;
    double viewY_;
    double viewWidth_;
    double viewHeight_;
    
    std::vector<std::unique_ptr<SVGElement>> elements_;
    std::vector<std::unique_ptr<SVGElement>> definitions_;

public:
    SVGDocument(double width, double height);
    void setSize(double width, double height);
    void setViewBox(double x, double y, double width, double height);
    void addElement(std::unique_ptr<SVGElement> element);
    void addDefinition(std::unique_ptr<SVGElement> definition);
    std::string render() const;
    void save(const std::filesystem::path& path) const;
};
