#include "SVGDocument.hpp"
#include "Validation.hpp"

#include <fstream>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <utility>

SVGDocument::SVGDocument(double w, double h)
    : width_(1), height_(1), viewX_(0), viewY_(0), viewWidth_(1), viewHeight_(1) {
    setSize(w, h);
    setViewBox(0, 0, w, h);
}

void SVGDocument::setSize(double w, double h) {
    svg::positive(w, "Ширина холста");
    svg::positive(h, "Высота холста");
    width_ = w;
    height_ = h;
}

void SVGDocument::setViewBox(double x, double y, double w, double h) {
    svg::finite(x, "viewBox x");
    svg::finite(y, "viewBox y");
    svg::positive(w, "viewBox width");
    svg::positive(h, "viewBox height");
    viewX_ = x;
    viewY_ = y;
    viewWidth_ = w;
    viewHeight_ = h;
}

void SVGDocument::addElement(std::unique_ptr<SVGElement> e) {
    if (!e) {
        throw std::invalid_argument("Пустой элемент");
    }
    if (elements_.size() >= 10000) {
        throw std::out_of_range("Слишком много элементов");
    }
    elements_.push_back(std::move(e));
}

void SVGDocument::addDefinition(std::unique_ptr<SVGElement> e) {
    if (!e) {
        throw std::invalid_argument("Пустое определение");
    }
    if (e->id().empty()) {
        throw std::invalid_argument("Определению требуется id");
    }
    if (definitions_.size() >= 10000) {
        throw std::out_of_range("Слишком много определений");
    }
    definitions_.push_back(std::move(e));
}

std::string SVGDocument::render() const {
    std::ostringstream stream;
    stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
           << "<svg xmlns=\"http://www.w3.org/2000/svg\""
           << " xmlns:xlink=\"http://www.w3.org/1999/xlink\""
           << " width=\"" << svg::number(width_) << "\""
           << " height=\"" << svg::number(height_) << "\""
           << " viewBox=\"" << svg::number(viewX_) << " " << svg::number(viewY_) << " "
           << svg::number(viewWidth_) << " " << svg::number(viewHeight_) << "\">\n";

    if (!definitions_.empty()) {
        stream << "    <defs>\n";
        for (const auto& definition : definitions_) {
            stream << definition->render(2);
        }
        stream << "    </defs>\n";
    }
    for (const auto& element : elements_) {
        stream << element->render(1);
    }
    stream << "</svg>\n";

    const std::string xml = stream.str();
    std::set<std::string> ids;
    static const std::regex idre("\\bid=\"([^\"]+)\"");
    for (std::sregex_iterator it(xml.begin(), xml.end(), idre), end; it != end; ++it) {
        if (!ids.insert((*it)[1]).second) {
            throw std::invalid_argument("Повторяющийся id: " + (*it)[1].str());
        }
    }
    static const std::regex refre("(?:href=\"#|url\\(#)([A-Za-z_][A-Za-z0-9_.-]*)");
    for (std::sregex_iterator it(xml.begin(), xml.end(), refre), end; it != end; ++it) {
        if (!ids.count((*it)[1])) {
            throw std::invalid_argument("Не найдена ссылка: " + (*it)[1].str());
        }
    }
    return xml;
}

void SVGDocument::save(const std::filesystem::path& path) const {
    const std::string xml = render();
    if (path.has_parent_path()) {
        std::filesystem::create_directories(path.parent_path());
    }
    std::ofstream f(path, std::ios::binary);
    if (!f) {
        throw std::runtime_error("Не удалось открыть SVG для записи");
    }
    f << xml;
    f.close();
    if (!f) {
        throw std::runtime_error("Ошибка записи SVG");
    }
}
