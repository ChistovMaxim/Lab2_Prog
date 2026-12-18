#include "Group.hpp"
#include "Validation.hpp"

#include <stdexcept>
#include <utility>

Group::Group(const Group& other) : SVGElement(other) {
    for (const auto& child : other.children_) {
        children_.push_back(child->clone());
    }
}

Group& Group::operator=(const Group& other) {
    if (this != &other) {
        Group copy(other);
        *this = std::move(copy);
    }
    return *this;
}

void Group::add(std::unique_ptr<SVGElement> child) {
    if (!child) {
        throw std::invalid_argument("Пустой дочерний элемент");
    }
    if (children_.size() >= 10000) {
        throw std::out_of_range("Слишком много элементов группы");
    }
    children_.push_back(std::move(child));
}

std::string Group::render(std::size_t indent) const {
    std::string xml = svg::indent(indent) + "<g" + attributes() + ">\n";
    for (const auto& child : children_) {
        xml += child->render(indent + 1);
    }
    return xml + svg::indent(indent) + "</g>\n";
}

std::unique_ptr<SVGElement> Group::clone() const {
    return std::make_unique<Group>(*this);
}
