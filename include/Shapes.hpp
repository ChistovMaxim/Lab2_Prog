#pragma once

#include "SVGElement.hpp"

#include <string>
#include <utility>
#include <vector>

class Rect final : public SVGElement {
private:
    double x_;
    double y_;
    double width_;
    double height_;
    double rx_;
    double ry_;

public:
    Rect(double x, double y, double width, double height, double rx = 0, double ry = 0);

    std::string render(std::size_t indent = 0) const override;
    std::unique_ptr<SVGElement> clone() const override;
};

class Circle final : public SVGElement {
private:
    double cx_;
    double cy_;
    double r_;

public:
    Circle(double cx, double cy, double r);

    std::string render(std::size_t indent = 0) const override;
    std::unique_ptr<SVGElement> clone() const override;
};

class Line final : public SVGElement {
private:
    double x1_;
    double y1_;
    double x2_;
    double y2_;

public:
    Line(double x1, double y1, double x2, double y2);

    std::string render(std::size_t indent = 0) const override;
    std::unique_ptr<SVGElement> clone() const override;
};

class Polyline final : public SVGElement {
private:
    std::vector<std::pair<double, double>> points_;

public:
    explicit Polyline(std::vector<std::pair<double, double>> points);

    std::string render(std::size_t indent = 0) const override;
    std::unique_ptr<SVGElement> clone() const override;
};

class Path final : public SVGElement {
private:
    std::string commands_;
    bool started_ = false;

public:
    Path& moveTo(double x, double y);
    Path& lineTo(double x, double y);
    Path& cubicTo(double x1, double y1, double x2, double y2, double x, double y);
    Path& quadTo(double x1, double y1, double x, double y);
    Path& closePath();
    
    std::string render(std::size_t indent = 0) const override;
    std::unique_ptr<SVGElement> clone() const override;
};

class Use final : public SVGElement {
private:
    std::string reference_;
    double x_;
    double y_;

public:
    Use(std::string reference, double x, double y);
    std::string render(std::size_t indent = 0) const override;
    std::unique_ptr<SVGElement> clone() const override;
};
