#include "Validation.hpp"

#include <cmath>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <locale>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <unordered_set>

namespace svg {
void finite(double value, std::string_view n) {
    if (!std::isfinite(value) || std::abs(value) > 1000000) {
        throw std::invalid_argument(
            std::string(n) + ": число должно быть конечным и по модулю не больше 1000000");
    }
}

void positive(double value, std::string_view n) {
    finite(value, n);
    if (value <= 0) {
        throw std::invalid_argument(std::string(n) + ": требуется положительное число");
    }
}

void nonnegative(double value, std::string_view n) {
    finite(value, n);
    if (value < 0) {
        throw std::invalid_argument(std::string(n) + ": требуется неотрицательное число");
    }
}

void fraction(double value, std::string_view n) {
    finite(value, n);
    if (value < 0 || value > 1) {
        throw std::out_of_range(std::string(n) + ": допустим диапазон [0, 1]");
    }
}

void identifier(const std::string& value) {
    static const std::regex re("[A-Za-z_][A-Za-z0-9_.-]*");
    if (!std::regex_match(value, re)) {
        throw std::invalid_argument("Некорректный идентификатор SVG");
    }
}

void color(const std::string& value) {
    static const std::regex hex("#[[:xdigit:]]{3}([[:xdigit:]]{3})?");
    static const std::regex name("[A-Za-z][A-Za-z-]*");
    static const std::regex rgb(
        "rgb\\( *([0-9]{1,3}) *, *([0-9]{1,3}) *, *([0-9]{1,3}) *\\)");
    std::smatch m;
    if (std::regex_match(value, hex)) {
        return;
    }
    if (std::regex_match(value, name)) {
        static const std::unordered_set<std::string> names = {
            "aliceblue", "antiquewhite", "aqua", "aquamarine",
            "azure", "beige", "bisque", "black",
            "blanchedalmond", "blue", "blueviolet", "brown",
            "burlywood", "cadetblue", "chartreuse", "chocolate",
            "coral", "cornflowerblue", "cornsilk", "crimson",
            "cyan", "darkblue", "darkcyan", "darkgoldenrod",
            "darkgray", "darkgreen", "darkgrey", "darkkhaki",
            "darkmagenta", "darkolivegreen", "darkorange", "darkorchid",
            "darkred", "darksalmon", "darkseagreen", "darkslateblue",
            "darkslategray", "darkslategrey", "darkturquoise", "darkviolet",
            "deeppink", "deepskyblue", "dimgray", "dimgrey",
            "dodgerblue", "firebrick", "floralwhite", "forestgreen",
            "fuchsia", "gainsboro", "ghostwhite", "gold",
            "goldenrod", "gray", "green", "greenyellow",
            "grey", "honeydew", "hotpink", "indianred",
            "indigo", "ivory", "khaki", "lavender",
            "lavenderblush", "lawngreen", "lemonchiffon", "lightblue",
            "lightcoral", "lightcyan", "lightgoldenrodyellow", "lightgray",
            "lightgreen", "lightgrey", "lightpink", "lightsalmon",
            "lightseagreen", "lightskyblue", "lightslategray", "lightslategrey",
            "lightsteelblue", "lightyellow", "lime", "limegreen",
            "linen", "magenta", "maroon", "mediumaquamarine",
            "mediumblue", "mediumorchid", "mediumpurple", "mediumseagreen",
            "mediumslateblue", "mediumspringgreen", "mediumturquoise", "mediumvioletred",
            "midnightblue", "mintcream", "mistyrose", "moccasin",
            "navajowhite", "navy", "none", "oldlace",
            "olive", "olivedrab", "orange", "orangered",
            "orchid", "palegoldenrod", "palegreen", "paleturquoise",
            "palevioletred", "papayawhip", "peachpuff", "peru",
            "pink", "plum", "powderblue", "purple",
            "rebeccapurple", "red", "rosybrown", "royalblue",
            "saddlebrown", "salmon", "sandybrown", "seagreen",
            "seashell", "sienna", "silver", "skyblue",
            "slateblue", "slategray", "slategrey", "snow",
            "springgreen", "steelblue", "tan", "teal",
            "thistle", "tomato", "turquoise", "violet",
            "wheat", "white", "whitesmoke", "yellow",
            "yellowgreen"
        };
        std::string lower = value;
        for (char& letter : lower) {
            letter = static_cast<char>(std::tolower(letter));
        }
        if (names.count(lower)) {
            return;
        }
    }
    if (std::regex_match(value, m, rgb) && std::stoi(m[1]) <= 255 && std::stoi(m[2]) <= 255 &&
        std::stoi(m[3]) <= 255) {
        return;
    }
    if (value.size() > 6 && value.substr(0, 5) == "url(#" && value.back() == ')') {
        identifier(value.substr(5, value.size() - 6));
        return;
    }
    throw std::invalid_argument("Некорректный цвет SVG");
}

std::string number(double value) {
    finite(value, "Число");
    std::ostringstream s;
    s.imbue(std::locale::classic());
    s << std::setprecision(12) << value;
    return s.str();
}

std::string escape(const std::string& value) {
    std::string out;
    for (unsigned char c : value) {
        switch (c) {
            case '&':
                out += "&amp;";
                break;
            case '<':
                out += "&lt;";
                break;
            case '>':
                out += "&gt;";
                break;
            case '"':
                out += "&quot;";
                break;
            case '\'':
                out += "&apos;";
                break;
            default:
                if (c < 32 && c != '\n' && c != '\t' && c != '\r') {
                    throw std::invalid_argument("Недопустимый символ XML");
                }
                out += static_cast<char>(c);
        }
    }
    return out;
}

std::string indent(std::size_t n) {
    return std::string(n * 4, ' ');
}
}
