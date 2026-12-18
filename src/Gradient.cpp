#include "Gradient.hpp"
#include "Validation.hpp"

#include <stdexcept>
#include <utility>

GradientStop::GradientStop(double o, std::string c, double a)
    : offset(o), color(std::move(c)), opacity(a) {
    svg::fraction(o, "Позиция остановки");
    svg::color(color);
    svg::fraction(a, "Непрозрачность остановки");
}

std::string GradientStop::render(std::size_t i) const {
    return svg::indent(i) + "<stop offset=\"" + svg::number(offset * 100) +
           "%\" stop-color=\"" + svg::escape(color) + "\" stop-opacity=\"" +
           svg::number(opacity) + "\"/>\n";
}

LinearGradient::LinearGradient(std::string id, double a, double b, double c, double d)
    : x1_(a), y1_(b), x2_(c), y2_(d) {
    setId(id);
    svg::fraction(a, "x1");
    svg::fraction(b, "y1");
    svg::fraction(c, "x2");
    svg::fraction(d, "y2");
}

void LinearGradient::addStop(GradientStop s) {
    if (!stops_.empty() && s.offset < stops_.back().offset) {
        throw std::invalid_argument("Остановки градиента должны идти по порядку");
    }
    stops_.push_back(std::move(s));
}

std::string LinearGradient::render(std::size_t i) const {
    if (stops_.empty()) {
        throw std::logic_error("Градиент без остановок");
    }
    std::string s = svg::indent(i) + "<linearGradient" + attributes() + " x1=\"" +
                    svg::number(x1_ * 100) + "%\" y1=\"" + svg::number(y1_ * 100) +
                    "%\" x2=\"" + svg::number(x2_ * 100) + "%\" y2=\"" +
                    svg::number(y2_ * 100) + "%\">\n";
    for (const auto& p : stops_) {
        s += p.render(i + 1);
    }
    return s + svg::indent(i) + "</linearGradient>\n";
}

std::unique_ptr<SVGElement> LinearGradient::clone() const {
    return std::make_unique<LinearGradient>(*this);
}

RadialGradient::RadialGradient(std::string id, double x, double y, double r)
    : cx_(x), cy_(y), r_(r) {
    setId(id);
    svg::fraction(x, "cx");
    svg::fraction(y, "cy");
    svg::positive(r, "Радиус градиента");
    if (r > 1) {
        throw std::out_of_range("Радиус градиента больше 1");
    }
}

void RadialGradient::addStop(GradientStop s) {
    if (!stops_.empty() && s.offset < stops_.back().offset) {
        throw std::invalid_argument("Остановки градиента должны идти по порядку");
    }
    stops_.push_back(std::move(s));
}

std::string RadialGradient::render(std::size_t i) const {
    if (stops_.empty()) {
        throw std::logic_error("Градиент без остановок");
    }
    std::string s = svg::indent(i) + "<radialGradient" + attributes() + " cx=\"" +
                    svg::number(cx_ * 100) + "%\" cy=\"" + svg::number(cy_ * 100) +
                    "%\" r=\"" + svg::number(r_ * 100) + "%\">\n";
    for (const auto& p : stops_) {
        s += p.render(i + 1);
    }
    return s + svg::indent(i) + "</radialGradient>\n";
}

std::unique_ptr<SVGElement> RadialGradient::clone() const {
    return std::make_unique<RadialGradient>(*this);
}
