#pragma once

#include "SVGElement.hpp"

#include <vector>

class Group final : public SVGElement {
private:
    std::vector<std::unique_ptr<SVGElement>> children_;

public:
    Group() = default;
    Group(const Group& other);
    Group& operator=(const Group& other);
    Group(Group&&) = default;
    Group& operator=(Group&&) = default;
    
    void add(std::unique_ptr<SVGElement> child);
    std::string render(std::size_t indent = 0) const override;
    std::unique_ptr<SVGElement> clone() const override;

    std::size_t size() const {
        return children_.size();
    }
};
