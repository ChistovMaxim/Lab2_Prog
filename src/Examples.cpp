#include "Examples.hpp"
#include "SVGDocumentBuilder.hpp"
#include "Gradient.hpp"
#include "Group.hpp"
#include "Shapes.hpp"
#include <memory>
#include <utility>

SVGDocument rectangleDemo() {
    SVGDocumentBuilder builder;
    builder.setSize(800, 600).setViewBox(0, 0, 800, 600);
    auto background = std::make_unique<Rect>(0, 0, 800, 600);
    background->setFill("#f5f7fb");
    builder.addElement(std::move(background));
    auto rectangle = std::make_unique<Rect>(260, 190, 280, 220, 24, 24);
    rectangle->setFill("#377dd8");
    rectangle->setStroke("#173c70");
    rectangle->setStrokeWidth(5);
    rectangle->translate(35, -20)
        .rotate(27, 400, 300)
        .translate(400, 300)
        .scale(0.9, 0.9)
        .translate(-400, -300);
    builder.addElement(std::move(rectangle));
    return builder.build();
}

SVGDocument nestedDemo(int levels,
                       double step,
                       double shift,
                       double dx,
                       double dy,
                       double angle,
                       double width,
                       double height) {
    SVGDocumentBuilder builder;
    builder.setSize(width, height).setViewBox(0, 0, width, height);
    auto root = std::make_unique<Group>();
    root->translate(dx, dy).rotate(angle, width / 2, height / 2);
    
    Group* current = root.get();
    for (int i = 0; i < levels; ++i) {
        auto square = std::make_unique<Rect>(-85, -85, 170, 170, 12, 12);
        square->setFill(i % 2 ? "#215589" : "#68a8dc");
        square->setStroke("white");
        square->setStrokeWidth(3);
        current->add(std::move(square));
        auto circle = std::make_unique<Circle>(0, 0, 45);
        circle->setFill(i % 2 ? "#ffd166" : "#f15b5b");
        current->add(std::move(circle));
        if (i + 1 < levels) {
            auto child = std::make_unique<Group>();
            child->translate(shift, shift).scale(step, step);
            auto* next = child.get();
            current->add(std::move(child));
            current = next;
        }
    }
    root->translate(width / 2, height / 2);
    builder.addElement(std::move(root));
    return builder.build();
}

SVGDocument bezierDemo() {
    SVGDocumentBuilder builder;
    builder.setSize(800, 600).setViewBox(0, 0, 800, 600);
    auto path = std::make_unique<Path>();
    path->moveTo(90, 400)
        .lineTo(200, 190)
        .cubicTo(320, 40, 470, 510, 590, 160)
        .quadTo(690, 90, 720, 380)
        .closePath();
    path->setFill("#8edbd7");
    path->setStroke("#173c70");
    path->setStrokeWidth(5);
    builder.addElement(std::move(path));
    return builder.build();
}

SVGDocument primitivesDemo() {
    SVGDocumentBuilder builder;
    builder.setSize(800, 600).setViewBox(0, 0, 800, 600);
    auto rectangle = std::make_unique<Rect>(70, 70, 200, 140, 20, 20);
    rectangle->setFill("#e76161");
    builder.addElement(std::move(rectangle));
    auto circle = std::make_unique<Circle>(500, 160, 80);
    circle->setFill("#53bcb4");
    builder.addElement(std::move(circle));
    auto line = std::make_unique<Line>(80, 330, 700, 330);
    line->setStroke("#253a5e");
    line->setStrokeWidth(7);
    builder.addElement(std::move(line));
    auto polyline = std::make_unique<Polyline>(std::vector<std::pair<double, double>>{
        {90, 500}, {200, 370}, {320, 520}, {430, 400}, {560, 510}, {700, 420}});
    polyline->setFill("none");
    polyline->setStroke("#dc8b24");
    polyline->setStrokeWidth(8);
    builder.addElement(std::move(polyline));
    auto path = std::make_unique<Path>();
    path->moveTo(340, 120).quadTo(390, 40, 440, 120).lineTo(390, 220).closePath();
    path->setFill("#9575cf");
    builder.addElement(std::move(path));
    return builder.build();
}

SVGDocument gradientsDemo() {
    SVGDocumentBuilder builder;
    builder.setSize(800, 600).setViewBox(0, 0, 800, 600);
    auto lg = std::make_unique<LinearGradient>("sunset");
    lg->addStop({0, "#ffdd77"});
    lg->addStop({0.45, "#f47570"});
    lg->addStop({1, "#673c9f"});
    builder.addGradient(std::move(lg));
    auto rg = std::make_unique<RadialGradient>("glow");
    rg->addStop({0, "white"});
    rg->addStop({0.5, "#79d7de"});
    rg->addStop({1, "#2461a4"});
    builder.addGradient(std::move(rg));
    auto rectangle = std::make_unique<Rect>(60, 70, 310, 420, 22, 22);
    rectangle->setFill("url(#sunset)");
    builder.addElement(std::move(rectangle));
    auto circle = std::make_unique<Circle>(580, 280, 190);
    circle->setFill("url(#glow)");
    builder.addElement(std::move(circle));
    return builder.build();
}
