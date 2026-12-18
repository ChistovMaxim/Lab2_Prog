#include "Shapes.hpp"
#include "Validation.hpp"

#include <sstream>
#include <stdexcept>
#include <utility>

Rect::Rect(double x, double y, double width, double height, double rx, double ry)
    : x_(x), y_(y), width_(width), height_(height), rx_(rx), ry_(ry) {
    svg::finite(x, "x");
    svg::finite(y, "y");
    svg::positive(width, "Ширина");
    svg::positive(height, "Высота");
    svg::nonnegative(rx, "rx");
    svg::nonnegative(ry, "ry");
    if (rx > width / 2 || ry > height / 2) {
        throw std::out_of_range("Радиус скругления превышает половину размера");
    }
}

std::string Rect::render(std::size_t i) const {
    std::ostringstream stream;
    stream << svg::indent(i) << "<rect"
           << " x=\"" << svg::number(x_) << "\""
           << " y=\"" << svg::number(y_) << "\""
           << " width=\"" << svg::number(width_) << "\""
           << " height=\"" << svg::number(height_) << "\""
           << " rx=\"" << svg::number(rx_) << "\""
           << " ry=\"" << svg::number(ry_) << "\"" << attributes() << "/>\n";
    return stream.str();
}

std::unique_ptr<SVGElement> Rect::clone() const {
    return std::make_unique<Rect>(*this);
}

Circle::Circle(double x, double y, double r) : cx_(x), cy_(y), r_(r) {
    svg::finite(x, "cx");
    svg::finite(y, "cy");
    svg::positive(r, "Радиус");
}

std::string Circle::render(std::size_t i) const {
    std::ostringstream stream;
    stream << svg::indent(i) << "<circle"
           << " cx=\"" << svg::number(cx_) << "\""
           << " cy=\"" << svg::number(cy_) << "\""
           << " r=\"" << svg::number(r_) << "\"" << attributes() << "/>\n";
    return stream.str();
}

std::unique_ptr<SVGElement> Circle::clone() const {
    return std::make_unique<Circle>(*this);
}

Line::Line(double a, double b, double c, double d) : x1_(a), y1_(b), x2_(c), y2_(d) {
    svg::finite(a, "x1");
    svg::finite(b, "y1");
    svg::finite(c, "x2");
    svg::finite(d, "y2");
}

std::string Line::render(std::size_t i) const {
    std::ostringstream stream;
    stream << svg::indent(i) << "<line"
           << " x1=\"" << svg::number(x1_) << "\""
           << " y1=\"" << svg::number(y1_) << "\""
           << " x2=\"" << svg::number(x2_) << "\""
           << " y2=\"" << svg::number(y2_) << "\"" << attributes() << "/>\n";
    return stream.str();
}

std::unique_ptr<SVGElement> Line::clone() const {
    return std::make_unique<Line>(*this);
}

Polyline::Polyline(std::vector<std::pair<double, double>> p) : points_(std::move(p)) {
    if (points_.size() < 2 || points_.size() > 10000) {
        throw std::invalid_argument("Ломаной нужно от 2 до 10000 точек");
    }
    for (const auto& q : points_) {
        svg::finite(q.first, "x");
        svg::finite(q.second, "y");
    }
}

std::string Polyline::render(std::size_t i) const {
    std::string s = svg::indent(i) + "<polyline points=\"";
    for (const auto& p : points_) {
        s += svg::number(p.first) + "," + svg::number(p.second) + " ";
    }
    s += "\"" + attributes() + "/>\n";
    return s;
}

std::unique_ptr<SVGElement> Polyline::clone() const {
    return std::make_unique<Polyline>(*this);
}

Path& Path::moveTo(double x, double y) {
    commands_ += "M " + svg::number(x) + " " + svg::number(y) + " ";
    started_ = true;
    return *this;
}

Path& Path::lineTo(double x, double y) {
    if (!started_) {
        throw std::logic_error("Сначала нужна команда M");
    }
    commands_ += "L " + svg::number(x) + " " + svg::number(y) + " ";
    return *this;
}

Path& Path::cubicTo(double x1, double y1, double x2, double y2, double x, double y) {
    if (!started_) {
        throw std::logic_error("Сначала нужна команда M");
    }
    commands_ += "C " + svg::number(x1) + " " + svg::number(y1) + " " + svg::number(x2) +
                 " " + svg::number(y2) + " " + svg::number(x) + " " + svg::number(y) + " ";
    return *this;
}

Path& Path::quadTo(double x1, double y1, double x, double y) {
    if (!started_) {
        throw std::logic_error("Сначала нужна команда M");
    }
    commands_ += "Q " + svg::number(x1) + " " + svg::number(y1) + " " + svg::number(x) + " " +
                 svg::number(y) + " ";
    return *this;
}

Path& Path::closePath() {
    if (!started_) {
        throw std::logic_error("Сначала нужна команда M");
    }
    commands_ += "Z ";
    return *this;
}

std::string Path::render(std::size_t i) const {
    if (!started_) {
        throw std::logic_error("Пустой Path");
    }
    return svg::indent(i) + "<path d=\"" + commands_ + "\"" + attributes() + "/>\n";
}

std::unique_ptr<SVGElement> Path::clone() const {
    return std::make_unique<Path>(*this);
}

Use::Use(std::string ref, double x, double y) : reference_(std::move(ref)), x_(x), y_(y) {
    svg::identifier(reference_);
    svg::finite(x, "x");
    svg::finite(y, "y");
}

std::string Use::render(std::size_t i) const {
    std::ostringstream stream;
    stream << svg::indent(i) << "<use"
           << " xlink:href=\"#" << svg::escape(reference_) << "\""
           << " href=\"#" << svg::escape(reference_) << "\""
           << " x=\"" << svg::number(x_) << "\""
           << " y=\"" << svg::number(y_) << "\"" << attributes() << "/>\n";
    return stream.str();
}

std::unique_ptr<SVGElement> Use::clone() const {
    return std::make_unique<Use>(*this);
}
