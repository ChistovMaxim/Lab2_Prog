#include "Menu.hpp"
#include "Chessboard.hpp"
#include "Examples.hpp"
#include "SVGDocumentBuilder.hpp"
#include "Shapes.hpp"
#include "Validation.hpp"

#include <filesystem>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
struct EndOfInput {};

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw EndOfInput{};
    }
    const auto first = line.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        throw std::invalid_argument("Пустой ввод");
    }
    return line.substr(first, line.find_last_not_of(" \t\r\n") - first + 1);
}

double readNumber(const std::string& prompt, double minimum = -1000000,
                  double maximum = 1000000) {
    while (true) {
        try {
            std::istringstream input(readLine(prompt));
            double value;
            char extra;
            if (!(input >> value) || input >> extra) {
                throw std::invalid_argument("Введите одно число");
            }
            if (std::isfinite(value) && value >= minimum && value <= maximum) {
                return value;
            }
            std::cout << "Введите число от " << minimum << " до " << maximum << '\n';
        } catch (const std::invalid_argument& error) {
            std::cout << error.what() << '\n';
        }
    }
}

double readPositive(const std::string& prompt, double maximum = 1000000) {
    return readNumber(prompt, 0.000001, maximum);
}

int readInt(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        try {
            std::istringstream input(readLine(prompt));
            int value;
            char extra;
            if (!(input >> value) || input >> extra) {
                throw std::invalid_argument("Введите целое число");
            }
            if (value >= minimum && value <= maximum) {
                return value;
            }
            std::cout << "Введите число от " << minimum << " до " << maximum << '\n';
        } catch (const std::invalid_argument& error) {
            std::cout << error.what() << '\n';
        }
    }
}

std::string readChoice(const std::string& prompt, const std::vector<std::string>& choices) {
    while (true) {
        try {
            std::string text = readLine(prompt);
            for (const std::string& choice : choices) {
                if (text == choice) {
                    return text;
                }
            }
            std::cout << "Недопустимое значение\n";
        } catch (const std::invalid_argument& error) {
            std::cout << error.what() << '\n';
        }
    }
}

std::string readColor(const std::string& prompt) {
    while (true) {
        try {
            auto text = readLine(prompt);
            if (text.find("url(") == 0) {
                throw std::invalid_argument("Введите цвет, например #3682ab");
            }
            svg::color(text);
            return text;
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << '\n';
        }
    }
}

std::filesystem::path readFileName() {
    while (true) {
        try {
            auto name = readLine("Имя файла: ");
            if (name == "." || name == ".." ||
                name.find_first_of("/\\:*?\"<>|") != std::string::npos) {
                throw std::invalid_argument("Укажите имя без пути");
            }
            if (name.size() > 100) {
                throw std::out_of_range("Имя файла слишком длинное");
            }
            auto file = std::filesystem::u8path(name);
            if (file.extension().empty()) {
                file.replace_extension(".svg");
            }
            if (file.extension() != ".svg") {
                throw std::invalid_argument("Требуется расширение .svg");
            }
            return std::filesystem::path("output") / file;
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << '\n';
        }
    }
}

void save(const SVGDocument& doc, const std::filesystem::path& path) {
    doc.save(path);
    std::cout << "Сохранено: " << std::filesystem::absolute(path).u8string() << '\n';
}

void drawRectangle() {
    const double canvasWidth = readPositive("Ширина холста: ");
    const double canvasHeight = readPositive("Высота холста: ");
    const double viewX = readNumber("viewBox x: ");
    const double viewY = readNumber("viewBox y: ");
    const double viewWidth = readPositive("viewBox width: ");
    const double viewHeight = readPositive("viewBox height: ");

    const double centerX = readNumber("Центр cx: ");
    const double centerY = readNumber("Центр cy: ");
    const double width = readPositive("Ширина прямоугольника: ");
    const double height = readPositive("Высота прямоугольника: ");
    const double radiusX = readNumber("rx: ", 0, width / 2);
    const double radiusY = readNumber("ry: ", 0, height / 2);
    const double angle = readNumber("Угол: ");
    const double shiftX = readNumber("Сдвиг dx: ");
    const double shiftY = readNumber("Сдвиг dy: ");
    const double scaleX = readPositive("Масштаб sx: ");
    const double scaleY = readPositive("Масштаб sy: ");
    const std::string stroke = readColor("Цвет контура: ");
    const std::string fill = readColor("Цвет заливки: ");
    const double strokeWidth = readNumber("Толщина контура: ", 0);

    const double x = centerX - width / 2;
    const double y = centerY - height / 2;
    auto rectangle = std::make_unique<Rect>(x, y, width, height, radiusX, radiusY);
    rectangle->setFill(fill);
    rectangle->setStroke(stroke);
    rectangle->setStrokeWidth(strokeWidth);

    rectangle->translate(shiftX, shiftY);
    rectangle->rotate(angle, centerX, centerY);
    rectangle->translate(centerX, centerY);
    rectangle->scale(scaleX, scaleY);
    rectangle->translate(-centerX, -centerY);

    SVGDocumentBuilder builder;
    builder.setSize(canvasWidth, canvasHeight);
    builder.setViewBox(viewX, viewY, viewWidth, viewHeight);
    builder.addElement(std::move(rectangle));
    save(builder.build(), readFileName());
}

void drawGroups() {
    const double canvasWidth = readPositive("Ширина холста: ");
    const double canvasHeight = readPositive("Высота холста: ");
    const int levels = readInt("Уровни вложенности (2..12): ", 2, 12);
    const double step = readPositive("Шаг масштаба (0 < k <= 1): ", 1);
    const double shift = readNumber("Шаг сдвига: ");
    const double shiftX = readNumber("Общий dx: ");
    const double shiftY = readNumber("Общий dy: ");
    const double angle = readNumber("Угол главной группы: ");

    save(nestedDemo(levels, step, shift, shiftX, shiftY, angle, canvasWidth, canvasHeight),
         readFileName());
}

void drawPath() {
    const double canvasWidth = readPositive("Ширина холста: ");
    const double canvasHeight = readPositive("Высота холста: ");
    auto path = std::make_unique<Path>();

    const double startX = readNumber("M x: ");
    const double startY = readNumber("M y: ");
    const double lineX = readNumber("L x: ");
    const double lineY = readNumber("L y: ");
    const double cubicX1 = readNumber("C x1: ");
    const double cubicY1 = readNumber("C y1: ");
    const double cubicX2 = readNumber("C x2: ");
    const double cubicY2 = readNumber("C y2: ");
    const double cubicX = readNumber("C x: ");
    const double cubicY = readNumber("C y: ");
    const double quadX1 = readNumber("Q x1: ");
    const double quadY1 = readNumber("Q y1: ");
    const double quadX = readNumber("Q x: ");
    const double quadY = readNumber("Q y: ");

    path->moveTo(startX, startY)
        .lineTo(lineX, lineY)
        .cubicTo(cubicX1, cubicY1, cubicX2, cubicY2, cubicX, cubicY)
        .quadTo(quadX1, quadY1, quadX, quadY);

    const std::string close =
        readChoice("Замкнуть? (да/нет или y/n): ", {"да", "нет", "y", "n"});
    if (close == "да" || close == "y") {
        path->closePath();
    }

    path->setStroke(readColor("Цвет контура: "));
    path->setFill(readColor("Цвет заливки: "));
    path->setStrokeWidth(readNumber("Толщина контура: ", 0));
    while (true) {
        try {
            path->setDashArray(readLine("Штрихи (none или числа через пробел): "));
            break;
        } catch (const std::invalid_argument& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
    path->setLineCap(readChoice("Концы (butt/round/square): ", {"butt", "round", "square"}));
    path->setLineJoin(
        readChoice("Соединения (miter/round/bevel): ", {"miter", "round", "bevel"}));

    SVGDocumentBuilder builder;
    builder.setSize(canvasWidth, canvasHeight)
        .setViewBox(0, 0, canvasWidth, canvasHeight)
        .addElement(std::move(path));
    save(builder.build(), readFileName());
}

void drawBoard() {
    const double canvasWidth = readNumber("Ширина холста: ", 21);
    const double canvasHeight = readNumber("Высота холста: ", 21);
    const int columns = readInt("Столбцы (1..100): ", 1, 100);
    const int maxRows = std::min(100, 5000 / columns);
    const int rows = readInt("Строки (1.." + std::to_string(maxRows) + "): ", 1, maxRows);
    const double cellSize =
        readPositive("Размер клетки: ", 1000000.0 / std::max(rows, columns));
    const std::string light = readColor("Светлые клетки: ");
    const std::string dark = readColor("Тёмные клетки: ");

    const Chessboard board(columns, rows, cellSize, light, dark);
    save(board.create(canvasWidth, canvasHeight), readFileName());
}

void saveExamples() {
    save(rectangleDemo(), "output/rectangle.svg");
    save(nestedDemo(), "output/nested_groups.svg");
    save(bezierDemo(), "output/bezier.svg");
    save(Chessboard(8, 8, 50, "#f2dfbd", "#76544a").create(800, 600),
         "output/chessboard.svg");
    save(primitivesDemo(), "output/primitives.svg");
    save(gradientsDemo(), "output/gradients.svg");
}
}

void runMenu() {
    while (true) {
        try {
            std::cout << "\nЛабораторная работа №2. Генератор SVG\n"
                      << "1. Поворот прямоугольника\n"
                      << "2. Вложенные группы\n"
                      << "3. Контур и кривые Безье\n"
                      << "4. Шахматная доска (вариант 2)\n"
                      << "5. Создать все примеры\n"
                      << "0. Выход\n";
            int choice = readInt("Выберите пункт меню: ", 0, 5);
            if (choice == 0) {
                return;
            }
            switch (choice) {
                case 1:
                    drawRectangle();
                    break;
                case 2:
                    drawGroups();
                    break;
                case 3:
                    drawPath();
                    break;
                case 4:
                    drawBoard();
                    break;
                case 5:
                    saveExamples();
                    break;
                default:
                    break;
            }
        } catch (const EndOfInput&) {
            std::cout << "\nВвод завершён. Выход.\n";
            return;
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << '\n';
        }
    }
}
