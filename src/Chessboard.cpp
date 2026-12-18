#include "Chessboard.hpp"
#include "Group.hpp"
#include "Shapes.hpp"
#include "SVGDocumentBuilder.hpp"
#include "Validation.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <utility>

Chessboard::Chessboard(
    int columns, int rows, double size, std::string light, std::string dark)
    : columns_(columns), rows_(rows), cellSize_(size), light_(std::move(light)),
      dark_(std::move(dark)) {
    if (columns < 1 || rows < 1 || columns > 100 || rows > 100 || columns * rows > 5000) {
        throw std::out_of_range("Число клеток должно быть от 1 до 5000");
    }

    svg::positive(size, "Размер клетки");
    svg::color(light_);
    svg::color(dark_);
}

SVGDocument Chessboard::create(double canvasWidth, double canvasHeight) const {
    svg::positive(canvasWidth, "Ширина холста");
    svg::positive(canvasHeight, "Высота холста");

    const double boardWidth = columns_ * cellSize_;
    const double boardHeight = rows_ * cellSize_;

    const double cos45 = std::sqrt(0.5);

    const double projectedWidth = cos45 * (boardWidth + boardHeight);
    const double projectedHeight = cos45 * 0.5 * (boardWidth + boardHeight);

    const double scaleX = (canvasWidth - 20) / projectedWidth;
    const double scaleY = (canvasHeight - 20) / projectedHeight;

    double factor = std::min(scaleX, scaleY);
    if (factor > 1.0) {
        factor = 1.0;
    }
    if (factor <= 0) {
        throw std::invalid_argument("Холст слишком мал для доски");
    }

    const double a = cos45 * factor;
    const double b = cos45 * 0.5 * factor;
    const double c = -a;
    const double d = b;

    const double shiftX = (canvasWidth - projectedWidth * factor) / 2 + a * boardHeight;
    const double shiftY = (canvasHeight - projectedHeight * factor) / 2;

    SVGDocumentBuilder builder;
    builder.setSize(canvasWidth, canvasHeight).setViewBox(0, 0, canvasWidth, canvasHeight);
    auto cell = std::make_unique<Rect>(0, 0, cellSize_, cellSize_);
    cell->setId("cell_id");
    builder.addDefinition(std::move(cell));

    auto root = std::make_unique<Group>();
    root->setId("board");
    root->matrix(a, b, c, d, shiftX, shiftY);

    auto lightCells = std::make_unique<Group>();
    lightCells->setId("light_cells");
    lightCells->setFill(light_);
    auto darkCells = std::make_unique<Group>();
    darkCells->setId("dark_cells");
    darkCells->setFill(dark_);

    for (int row = 0; row < rows_; ++row) {
        for (int col = 0; col < columns_; ++col) {
            const double x = col * cellSize_;
            const double y = row * cellSize_;
            auto cellUse = std::make_unique<Use>("cell_id", x, y);

            if ((row + col) % 2 == 0) {
                const double centerX = (col + 0.5) * cellSize_;
                const double centerY = (row + 0.5) * cellSize_;
                
                cellUse->rotate(90, centerX, centerY);
                lightCells->add(std::move(cellUse));
            } else {
                darkCells->add(std::move(cellUse));
            }
        }
    }

    root->add(std::move(lightCells));
    root->add(std::move(darkCells));
    builder.addElement(std::move(root));
    return builder.build();
}
