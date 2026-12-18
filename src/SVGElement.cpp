#include "SVGElement.hpp"
#include "Validation.hpp"

#include <cmath>
#include <regex>
#include <stdexcept>

void SVGElement::setId(const std::string& value) {
    svg::identifier(value);
    id_ = value;
}

void SVGElement::setClassName(const std::string& value) {
    className_ = value;
}

void SVGElement::setFill(const std::string& value) {
    svg::color(value);
    fill_ = value;
}

void SVGElement::setStroke(const std::string& value) {
    svg::color(value);
    stroke_ = value;
}

void SVGElement::setStrokeWidth(double value) {
    svg::nonnegative(value, "Толщина контура");
    strokeWidth_ = value;
}

void SVGElement::setOpacity(double value) {
    svg::fraction(value, "Непрозрачность");
    opacity_ = value;
}

void SVGElement::setDashArray(const std::string& value) {
    static const std::regex re("[0-9]+(\\.[0-9]+)?(( +| *, *)[0-9]+(\\.[0-9]+)?)*");
    if (value.size() > 200 || (value != "none" && !std::regex_match(value, re))) {
        throw std::invalid_argument("Некорректный stroke-dasharray");
    }
    dashArray_ = value;
}

void SVGElement::setLineCap(const std::string& value) {
    if (value != "butt" && value != "round" && value != "square") {
        throw std::invalid_argument("Некорректный stroke-linecap");
    }
    lineCap_ = value;
}

void SVGElement::setLineJoin(const std::string& value) {
    if (value != "miter" && value != "round" && value != "bevel") {
        throw std::invalid_argument("Некорректный stroke-linejoin");
    }
    lineJoin_ = value;
}

SVGElement& SVGElement::translate(double x, double y) {
    transform_ += " translate(" + svg::number(x) + " " + svg::number(y) + ")";
    return *this;
}

SVGElement& SVGElement::rotate(double a) {
    transform_ += " rotate(" + svg::number(a) + ")";
    return *this;
}

SVGElement& SVGElement::rotate(double a, double x, double y) {
    transform_ +=
        " rotate(" + svg::number(a) + " " + svg::number(x) + " " + svg::number(y) + ")";
    return *this;
}

SVGElement& SVGElement::scale(double x, double y) {
    svg::positive(x, "Масштаб X");
    svg::positive(y, "Масштаб Y");
    transform_ += " scale(" + svg::number(x) + " " + svg::number(y) + ")";
    return *this;
}

SVGElement& SVGElement::matrix(double a, double b, double c, double d, double e, double f) {
    if (a * d == b * c) {
        throw std::invalid_argument("Вырожденная матрица");
    }
    transform_ += " matrix(" + svg::number(a) + " " + svg::number(b) + " " + svg::number(c) +
                  " " + svg::number(d) + " " + svg::number(e) + " " + svg::number(f) + ")";
    return *this;
}

static void addAttribute(std::string& xml, const std::string& name,
                         const std::string& value) {
    if (!value.empty()) {
        xml += " " + name + "=\"" + svg::escape(value) + "\"";
    }
}

std::string SVGElement::attributes() const {
    std::string xml;
    addAttribute(xml, "id", id_);
    addAttribute(xml, "class", className_);
    addAttribute(xml, "fill", fill_);
    addAttribute(xml, "stroke", stroke_);
    if (strokeWidth_ >= 0) {
        addAttribute(xml, "stroke-width", svg::number(strokeWidth_));
    }
    if (opacity_ >= 0) {
        addAttribute(xml, "opacity", svg::number(opacity_));
    }
    addAttribute(xml, "stroke-dasharray", dashArray_);
    addAttribute(xml, "stroke-linecap", lineCap_);
    addAttribute(xml, "stroke-linejoin", lineJoin_);
    if (!transform_.empty()) {
        addAttribute(xml, "transform", transform_.substr(1));
    }
    return xml;
}
