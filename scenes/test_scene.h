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
    auto grid = std::make_shared<GridNode>("Background Grid", world_bounds, 50.0f, grid_paint);
    getRoot()->addChild(grid);

    // Glowing Circles
    SkPaint circle_paint;
    circle_paint.setAntiAlias(true);
    circle_paint.setColor(SkColorSetARGB(150, 255, 0, 255));
    circle_paint.setMaskFilter(
        SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, 30.0f));
    auto circle1 = std::make_shared<CircleNode>("Circle 1", SkPoint::Make(250, 250), 120,
                                                circle_paint);
    getRoot()->addChild(circle1);

    circle_paint.setColor(SkColorSetARGB(150, 0, 255, 255));
    auto circle2 = std::make_shared<CircleNode>("Circle 2", SkPoint::Make(550, 350), 180,
                                                circle_paint);
    getRoot()->addChild(circle2);

    // Glowing Lines
    SkPaint line_paint;
    line_paint.setAntiAlias(true);
    line_paint.setColor(SK_ColorCYAN);
    line_paint.setStrokeWidth(3.0f);
    line_paint.setMaskFilter(SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, 5.0f));
    auto line1 = std::make_shared<LineNode>("Line 1",
        SkPoint::Make(100, 100), SkPoint::Make(700, 500), line_paint);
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

    auto text = std::make_shared<TextNode>("Glass Candle Text", "Glass Candle", font, text_paint);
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

    // Glow Frame
    auto glow_frame = std::make_shared<FrameNode>("Glow Frame",
        SkRect::MakeXYWH(100, 100, 200, 200), 20, 20,
        SkColorSetARGB(100, 255, 0, 255), // Semi-transparent magenta for glow
        10.0f,                            // High stroke width
        stroke_colors, 2);
    glow_frame->getPaint().setMaskFilter(SkMaskFilter::MakeBlur(
        kNormal_SkBlurStyle, 25.0f)); // Stronger blur for glow
    getRoot()->addChild(glow_frame);

    // Main Frame (crisp)
    auto main_frame = std::make_shared<FrameNode>("Main Frame",
        SkRect::MakeXYWH(100, 100, 200, 200), 20, 20,
        SkColorSetARGB(255, 44, 44, 44), // Grayish blue fill
        10.0f,                           // High stroke width
        stroke_colors, 2);
    getRoot()->addChild(main_frame);
  }

  void render(SkCanvas *canvas) override {
    canvas->clear(SkColorSetARGB(255, 22, 22, 22));
    Scene::render(canvas);
  }
};
