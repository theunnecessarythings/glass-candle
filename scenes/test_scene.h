#pragma once

#include "include/core/SkColor.h"
#include "include/core/SkPoint.h"
#include "include/effects/SkGradientShader.h"
#include "nodes.h"
#include "scene.h"

class TestScene : public Scene {
public:
  TestScene(const SkRect &world_bounds) : Scene(world_bounds) {
    // Background Grid
    SkPaint grid_paint;
    grid_paint.setColor(SkColorSetARGB(50, 100, 100, 100));
    grid_paint.setStrokeWidth(0.5f);
    auto grid = std::make_shared<GridNode>("Background Grid", world_bounds,
                                           50.0f, grid_paint);
    getRoot()->addChild(grid);

    // Glowing Circles
    SkPaint circle_paint;
    circle_paint.setAntiAlias(true);
    circle_paint.setColor(SkColorSetARGB(150, 255, 0, 255));
    circle_paint.setMaskFilter(
        SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, 30.0f));
    auto circle1 = std::make_shared<CircleNode>(
        "Circle 1", SkPoint::Make(250, 250), 120, circle_paint);
    getRoot()->addChild(circle1);

    circle_paint.setColor(SkColorSetARGB(150, 0, 255, 255));
    auto circle2 = std::make_shared<CircleNode>(
        "Circle 2", SkPoint::Make(550, 350), 180, circle_paint);
    getRoot()->addChild(circle2);

    // Glowing Lines
    SkPaint line_paint;
    line_paint.setAntiAlias(true);
    line_paint.setColor(SK_ColorCYAN);
    line_paint.setStrokeWidth(3.0f);
    line_paint.setMaskFilter(SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, 5.0f));
    auto line1 = std::make_shared<LineNode>(
        "Line 1", SkPoint::Make(100, 100), SkPoint::Make(700, 500), line_paint);
    getRoot()->addChild(line1);

    // "Glass Candle" Text
    auto tf = getFontManager()->matchFamilyStyle("Ubuntu", SkFontStyle());
    SkFont font(tf, 128);
    SkPaint text_paint;
    text_paint.setAntiAlias(true);

    SkPoint gradient_points[] = {{0, 350}, {800, 450}};
    SkColor colors[] = {SK_ColorCYAN, SK_ColorMAGENTA, SK_ColorYELLOW};
    text_paint.setShader(SkGradientShader::MakeLinear(
        gradient_points, colors, nullptr, 3, SkTileMode::kClamp));
    text_paint.setMaskFilter(
        SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, 10.0f));

    auto text = std::make_shared<TextNode>("Glass Candle Text", "Glass Candle",
                                           font, text_paint);
    text->setPosition(100, 400);
    getRoot()->addChild(text);
  }

  void render(SkCanvas *canvas) override {
    canvas->clear(SkColorSetARGB(255, 25, 25, 25));
    Scene::render(canvas);
  }
};

class TestScene2 : public Scene {
public:
  TestScene2(const SkRect &world_bounds) : Scene(world_bounds) {
    SkColor stroke_colors[] = {SK_ColorMAGENTA, SK_ColorYELLOW};

    auto main_frame = std::make_shared<FrameNode>(
        "Main Frame", SkRect::MakeXYWH(100, 100, 200, 200), 20, 20,
        SkColorSetARGB(255, 44, 44, 44), // Grayish blue fill
        10.0f,                           // High stroke width
        stroke_colors, 2);
    getRoot()->addChild(main_frame);

    SkPaint paint;
    // Example 1: Moving Circle
    auto moving_circle = std::make_shared<CircleNode>(
        "Moving Circle", SkPoint::Make(100, 100), 50, paint);
    moving_circle->setScriptCode(
        "node.set(\"Position\", SkPoint(node.get(\"Position\").x + 1.0f, "
        "node.get(\"Position\").y));");
    main_frame->addChild(moving_circle);

    // Example 2: Resizing Circle
    auto resizing_circle = std::make_shared<CircleNode>(
        "Resizing Circle", SkPoint::Make(300, 100), 30, paint);
    resizing_circle->setScriptCode(
        "node.set(\"Radius\", fmod(node.get(\"Radius\") + 0.5f, 100.0f) + "
        "10.0f);");
    main_frame->addChild(resizing_circle);

    // Example 3: Color Changing Rectangle
    auto color_rect = std::make_shared<RectangleNode>(
        "Color Rect", SkRect::MakeXYWH(100, 300, 80, 80), paint);
    color_rect->setScriptCode("node.set(\"Paint\", SkPaint(SkColor(255, "
                              "fmod(SkColorGetR(node.get(\"Paint\").color) + "
                              "5.0f, 256.0f), 0, 255)));");
    main_frame->addChild(color_rect);

    // Example 4: Text Changing Node
    auto tf = getFontManager()->matchFamilyStyle("Ubuntu", SkFontStyle());
    SkFont font(tf, 24);
    auto text_node =
        std::make_shared<TextNode>("Dynamic Text", "Hello", font, paint);
    text_node->setPosition(300, 300);
    text_node->setScriptCode(
        "if (node.get(\"Text\") == \"Hello\") { node.set(\"Text\", \"World\"); "
        "} else { node.set(\"Text\", \"Hello\"); }");
    main_frame->addChild(text_node);
  }

  void render(SkCanvas *canvas) override {
    canvas->clear(SkColorSetARGB(255, 22, 22, 22));
    Scene::render(canvas);
  }
};
