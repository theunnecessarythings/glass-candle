#include "test_scene.h"

TestScene::TestScene(const SkRect &world_bounds, ScriptManager &scriptManager)
    : Scene(world_bounds, scriptManager) {
  // Background Grid
  SkPaint grid_paint;
  grid_paint.setColor(SkColorSetARGB(50, 100, 100, 100));
  grid_paint.setStrokeWidth(0.5f);
  auto grid = std::make_shared<GridNode>("Background Grid", world_bounds, 50.0f,
                                         grid_paint);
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
  auto line1 = std::make_shared<LineNode>("Line 1", SkPoint::Make(100, 100),
                                          SkPoint::Make(700, 500), line_paint);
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
  text_paint.setMaskFilter(SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, 10.0f));

  auto text = std::make_shared<TextNode>("Glass Candle Text", "Glass Candle",
                                         font, text_paint);
  text->setPosition(100, 400);
  getRoot()->addChild(text);

  // --- Animations ---
  getAnimator()->addAnimation(std::make_unique<PropertyAnimation<float>>(
      circle1, "Rotation", 0.0f, 360.0f, 5.0f, easing::linear));
}

void TestScene::render(SkCanvas *canvas) {
  canvas->clear(SkColorSetARGB(255, 25, 25, 25));
  Scene::render(canvas);
}

void TestScene::update(float dt, ScriptManager &scriptManager) {
  Scene::update(dt, scriptManager);
  getAnimator()->update(dt);
}

TestScene2::TestScene2(const SkRect &world_bounds, ScriptManager &scriptManager)
    : Scene(world_bounds, scriptManager) {

  auto stroke_colors = {SK_ColorBLUE, SK_ColorCYAN};
  auto main_frame = std::make_shared<FrameNode>(
      "Main Frame", SkRect::MakeXYWH(100, 100, 200, 200), 20, 20,
      SkColorSetARGB(255, 44, 44, 44), // Grayish blue fill
      10.0f,                           // High stroke width
      stroke_colors);                  // Gradient stroke colors
  getRoot()->addChild(main_frame);

  SkPaint paint;
  paint.setColor(SK_ColorWHITE);
  // Example 1: Moving Circle
  auto moving_circle = std::make_shared<CircleNode>(
      "Moving Circle", SkPoint::Make(100, 100), 50, paint);
  main_frame->addChild(moving_circle);

  // Example 2: Resizing Circle
  auto resizing_circle = std::make_shared<CircleNode>(
      "Resizing Circle", SkPoint::Make(300, 100), 30, paint);
  main_frame->addChild(resizing_circle);

  // Example 3: Color Changing Rectangle
  auto color_rect = std::make_shared<RectangleNode>(
      "Color Rect", SkRect::MakeXYWH(100, 300, 80, 80), paint);
  main_frame->addChild(color_rect);

  // Example 4: Text Changing Node
  auto tf = getFontManager()->matchFamilyStyle("Ubuntu", SkFontStyle());
  SkFont font(tf, 24);
  auto text_node =
      std::make_shared<TextNode>("Dynamic Text", "Hello", font, paint);
  text_node->setPosition(300, 300);
  main_frame->addChild(text_node);

  // --- Animations ---
  // main_frame rotation
  getAnimator()->addAnimation(std::make_unique<PropertyAnimation<float>>(
      main_frame, "Rotation", 0.0f, 360.0f, 3.0f, easing::linear));
  getAnimator()->addAnimation(std::make_unique<PropertyAnimation<float>>(
      main_frame, "Rotation", 360.0f, 0.0f, 3.0f, easing::linear));

  // moving_circle position
  getAnimator()->addAnimation(std::make_unique<PropertyAnimation<SkPoint>>(
      moving_circle, "Position", SkPoint::Make(100, 100),
      SkPoint::Make(500, 300), 2.0f, easing::easeInOutQuad));
  getAnimator()->addAnimation(std::make_unique<PropertyAnimation<SkPoint>>(
      moving_circle, "Position", SkPoint::Make(500, 300),
      SkPoint::Make(100, 100), 2.0f, easing::easeInOutQuad));

  // resizing_circle radius
  getAnimator()->addAnimation(std::make_unique<PropertyAnimation<float>>(
      resizing_circle, "Radius", 30.0f, 80.0f, 1.5f, easing::easeOutElastic));
  getAnimator()->addAnimation(std::make_unique<PropertyAnimation<float>>(
      resizing_circle, "Radius", 80.0f, 30.0f, 1.5f, easing::easeOutElastic));

  // color_rect color
  getAnimator()->addAnimation(std::make_unique<PropertyAnimation<SkColor>>(
      color_rect, "Color", SK_ColorWHITE, SK_ColorRED, 2.0f,
      easing::easeInOutSine));
  getAnimator()->addAnimation(std::make_unique<PropertyAnimation<SkColor>>(
      color_rect, "Color", SK_ColorRED, SK_ColorWHITE, 2.0f,
      easing::easeInOutSine));
}

void TestScene2::update(float dt, ScriptManager &scriptManager) {
  Scene::update(dt, scriptManager);
  getAnimator()->update(dt);
}

void TestScene2::render(SkCanvas *canvas) {
  canvas->clear(SkColorSetARGB(255, 22, 22, 22));
  Scene::render(canvas);
}

TestScene3::TestScene3(const SkRect &world_bounds, ScriptManager &scriptManager)
    : Scene(world_bounds, scriptManager) {
  auto stroke_colors = {SkColor(0xffde617e), SkColor(0xffde9a59)};
  auto frame1 = std::make_shared<FrameNode>(
      "Frame 1", SkRect::MakeXYWH(50, 50, 300, 200), 20, 20,
      SkColor(0xFF22252E), // Darker fill
      8.0f,                // High stroke width
      stroke_colors);
  getRoot()->addChild(frame1);

  auto stroke_colors2 = {SkColor(0xffd301ec), SkColor(0xff5b05c4)};
  auto frame2 = std::make_shared<FrameNode>(
      "Frame 2", SkRect::MakeXYWH(400, 50, 300, 200), 20, 20,
      SkColor(0xFF22252E), // Darker fill
      8.0f,                // High stroke width
      stroke_colors2);
  getRoot()->addChild(frame2);

  auto stroke_colors3 = {SkColor(0xffa90057), SkColor(0xffe341a7)};
  auto frame3 = std::make_shared<FrameNode>(
      "Frame 3", SkRect::MakeXYWH(225, 300, 300, 200), 20, 20,
      SkColor(0xFF22252E), // Darker fill
      8.0f,                // High stroke width
      stroke_colors3);
  getRoot()->addChild(frame3);

  auto stroke_colors4 = {SkColor(0xff26907c), SkColor(0xff84bd9f)};
  auto frame4 = std::make_shared<FrameNode>(
      "Frame 4", SkRect::MakeXYWH(225, 550, 300, 200), 20, 20,
      SkColor(0xFF22252E), // Darker fill
      8.0f,                // High stroke width
      stroke_colors4);
  getRoot()->addChild(frame4);

  auto gray_gradient = {SkColor(0xff5d657d), SkColor(0xff8b95b1)};
  auto top_frame = std::make_shared<FrameNode>(
      "Top Frame", SkRect::MakeXYWH(75, -25, 150, 50), 4, 4,
      SkColor(0xFF474d5f), // Darker fill
      2.0f,                // High stroke width
      gray_gradient);
  frame1->addChild(top_frame);
}

void TestScene3::render(SkCanvas *canvas) {
  canvas->clear(SkColorSetARGB(255, 22, 22, 22));
  Scene::render(canvas);
}

void TestScene3::update(float dt, ScriptManager &scriptManager) {
  Scene::update(dt, scriptManager);
  getAnimator()->update(dt);
}

void create_timeline(ScriptManager &script_manager, Timeline &timeline) {
  auto scene = std::make_unique<TestScene2>(SkRect::MakeLTRB(0, 0, 800, 600),
                                            script_manager);
  auto scene2 = std::make_unique<TestScene>(SkRect::MakeLTRB(0, 0, 800, 600),
                                            script_manager);
  auto scene3 = std::make_unique<TestScene3>(SkRect::MakeLTRB(0, 0, 800, 600),
                                             script_manager);
  timeline.add_scene(std::move(scene));
  timeline.add_scene(std::move(scene2));
}
