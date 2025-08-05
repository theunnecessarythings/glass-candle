#pragma once

#include "include/core/SkColor.h"
#include "include/core/SkPoint.h"
#include "include/effects/SkGradientShader.h"
#include "include/ports/SkFontMgr_directory.h"
#include "nodes.h"
#include "scene.h"

class TestScene : public Scene {
public:
  TestScene(const SkRect &world_bounds) : Scene(world_bounds) {
    // Load the font
    sk_sp<SkTypeface> typeface;
#ifdef __EMSCRIPTEN__
    auto font_path = "fonts";
#else
    auto font_path = "../fonts";
#endif

    sk_sp<SkFontMgr> fontMgr = SkFontMgr_New_Custom_Directory(font_path);
    typeface = fontMgr->matchFamilyStyle("Ubuntu", SkFontStyle());

    // Background Grid
    SkPaint grid_paint;
    grid_paint.setColor(SkColorSetARGB(100, 100, 100, 100));
    grid_paint.setStrokeWidth(1.0f);
    auto grid = std::make_shared<GridNode>(world_bounds, 50.0f, grid_paint);
    getRoot()->addChild(grid);

    // Glowing Circles
    SkPaint circle_paint;
    circle_paint.setAntiAlias(true);
    circle_paint.setColor(SkColorSetARGB(150, 255, 0, 255));
    circle_paint.setMaskFilter(
        SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, 20.0f));
    auto circle1 = std::make_shared<CircleNode>(SkPoint::Make(200, 200), 100,
                                                circle_paint);
    getRoot()->addChild(circle1);

    circle_paint.setColor(SkColorSetARGB(150, 0, 255, 255));
    auto circle2 = std::make_shared<CircleNode>(SkPoint::Make(600, 400), 150,
                                                circle_paint);
    getRoot()->addChild(circle2);

    // Glowing Lines
    SkPaint line_paint;
    line_paint.setAntiAlias(true);
    line_paint.setColor(SK_ColorCYAN);
    line_paint.setStrokeWidth(3.0f);
    line_paint.setMaskFilter(SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, 5.0f));
    auto line1 = std::make_shared<LineNode>(
        SkPoint::Make(50, 50), SkPoint::Make(750, 550), line_paint);
    getRoot()->addChild(line1);

    // "Glass Candle" Text
    SkFont font(typeface, 128);
    SkPaint text_paint;
    text_paint.setAntiAlias(true);

    SkPoint gradient_points[] = {{0, 0}, {800, 0}};
    SkColor colors[] = {SK_ColorCYAN, SK_ColorMAGENTA};
    text_paint.setShader(SkGradientShader::MakeLinear(
        gradient_points, colors, nullptr, 2, SkTileMode::kClamp));
    text_paint.setMaskFilter(
        SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, 10.0f));

    auto text = std::make_shared<TextNode>("Glass Candle", font, text_paint);
    text->setPosition(50, 300);
    getRoot()->addChild(text);
  }

  void render(SkCanvas *canvas) override {
    canvas->clear(SkColorSetARGB(255, 25, 25, 25));
    Scene::render(canvas);
  }
};
