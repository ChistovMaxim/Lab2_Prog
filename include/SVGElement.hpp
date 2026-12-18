#pragma once

#include <cstddef>
#include <memory>
#include <string>

class SVGElement {
private:
    std::string id_;
    std::string className_;
    std::string fill_;
    std::string stroke_;
    std::string dashArray_;
    std::string lineCap_;
    std::string lineJoin_;
    std::string transform_;
    
    double strokeWidth_ = -1;
    double opacity_ = -1;

public:
    virtual ~SVGElement() = default;
    virtual std::string render(std::size_t indent = 0) const = 0;
    virtual std::unique_ptr<SVGElement> clone() const = 0;

    void setId(const std::string& value);
    void setClassName(const std::string& value);
    void setFill(const std::string& value);
    void setStroke(const std::string& value);
    void setStrokeWidth(double value);
    void setOpacity(double value);
    void setDashArray(const std::string& value);
    void setLineCap(const std::string& value);
    void setLineJoin(const std::string& value);

    SVGElement& translate(double dx, double dy);
    SVGElement& rotate(double angle);
    SVGElement& rotate(double angle, double cx, double cy);
    SVGElement& scale(double sx, double sy);
    SVGElement& matrix(double a, double b, double c, double d, double e, double f);

    const std::string& id() const {
        return id_;
    }

protected:
    std::string attributes() const;
};
