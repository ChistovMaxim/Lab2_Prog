#pragma once

#include "SVGElement.hpp"

#include <vector>

struct GradientStop {
    double offset;
    std::string color;
    double opacity;

    GradientStop(double offset, std::string color, double opacity = 1);
    std::string render(std::size_t indent) const;
};

class LinearGradient final : public SVGElement {
private:
    double x1_;
    double y1_;
    double x2_;
    double y2_;
    std::vector<GradientStop> stops_;

public:
    LinearGradient(
        std::string id, double x1 = 0, double y1 = 0, double x2 = 1, double y2 = 0);

    void addStop(GradientStop stop);
    std::string render(std::size_t indent = 0) const override;
    std::unique_ptr<SVGElement> clone() const override;
};

class RadialGradient final : public SVGElement {
private:
    double cx_;
    double cy_;
    double r_;
    std::vector<GradientStop> stops_;

public:
    RadialGradient(std::string id, double cx = 0.5, double cy = 0.5, double r = 0.5);
    void addStop(GradientStop stop);
    
    std::string render(std::size_t indent = 0) const override;
    std::unique_ptr<SVGElement> clone() const override;
};
