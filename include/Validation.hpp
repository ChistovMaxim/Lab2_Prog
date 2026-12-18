#pragma once

#include <string>
#include <string_view>

namespace svg {
void finite(double value, std::string_view name);
void positive(double value, std::string_view name);
void nonnegative(double value, std::string_view name);
void fraction(double value, std::string_view name);
void color(const std::string& value);
void identifier(const std::string& value);
std::string number(double value);
std::string escape(const std::string& value);
std::string indent(std::size_t count);
} 
