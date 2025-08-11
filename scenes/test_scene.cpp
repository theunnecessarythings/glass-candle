#include "test_scene.h"
#include "animation_helpers.h"
#include "scene_helpers.h"
#include "util.h"

using namespace Animations;
using namespace SceneHelpers;
using namespace PaintHelpers;

TestScene::TestScene(const SkRect &world_bounds, ScriptManager &scriptManager)
    : Scene(world_bounds, scriptManager) {
  auto grid_paint = Paint().color(Color(100, 100, 100, 50)).stroke(0.5f);
  auto grid =
      AddNode<GridNode>(this, "Background Grid",
                        Rect(0, 0, world_bounds.width(), world_bounds.height()),
                        50.0f, grid_paint);

  // Glowing Circles
  auto circle_paint =
      Paint().color(Color(255, 0, 255, 150)).antiAlias(true).blur(30.0f);
  auto circle1 =
      AddNode<CircleNode>(this, "Circle 1", Point(250, 250), 120, circle_paint);
  circle1->getPaint().setAlpha(0);

  circle_paint.color(Color(0, 255, 255, 150));
  auto circle2 =
      AddNode<CircleNode>(this, "Circle 2", Point(550, 350), 180, circle_paint);
  getAnimator() << Create(circle2, 2.0f, easing::easeOutBack);
  // Glowing Lines
  auto line_paint =
      Paint().color(SK_ColorCYAN).antiAlias(true).stroke(3.0f).blur(5.0f);
  auto line1 = AddNode<LineNode>(this, "Line 1", Point(100, 100),
                                 Point(700, 500), line_paint);

  // "Glass Candle" Text
  auto font = Font(getFontManager(), "Ubuntu", 128);
  SkPoint gradient_points[] = {{0, 350}, {800, 450}};
  SkColor colors[] = {SK_ColorCYAN, SK_ColorMAGENTA, SK_ColorYELLOW};
  auto text_paint =
      Paint()
          .color(SK_ColorWHITE)
          .antiAlias(true)
          .blur(10.0f)
          .shader(SkGradientShader::MakeLinear(gradient_points, colors, nullptr,
                                               3, SkTileMode::kClamp));

  auto text = AddNode<TextNode>(this, "Text", "Glass Candle", font, text_paint);

  // --- Animations ---
  getAnimator() << (RotateTo(circle1, 360.0f, 5.0f, easing::linear) &
                    FadeIn(circle1, 2.0f, easing::easeOutQuad));
}

void TestScene::render(SkCanvas *canvas) {
  canvas->clear(Color(25, 25, 25));
  Scene::render(canvas);
}

void TestScene::update(float dt, ScriptManager &scriptManager) {
  Scene::update(dt, scriptManager);
  getAnimator().update(dt);
}

TestScene2::TestScene2(const SkRect &world_bounds, ScriptManager &scriptManager)
    : Scene(world_bounds, scriptManager) {

  auto stroke_colors = {SK_ColorBLUE, SK_ColorCYAN};
  auto main_frame =
      AddNode<FrameNode>(this, "Main Frame", Rect(100, 100, 200, 200), 20, 20,
                         Color(44, 44, 44), // Grayish blue fill
                         10.0f,             // High stroke width
                         stroke_colors);    // Gradient stroke colors
  auto paint = Paint().color(SK_ColorWHITE);
  auto moving_circle = AddNode<CircleNode>(main_frame.get(), "Moving Circle",
                                           Point(100, 100), 50, paint);
  auto resizing_circle = AddNode<CircleNode>(
      main_frame.get(), "Resizing Circle", Point(300, 100), 30, paint);
  auto color_rect = AddNode<RectangleNode>(main_frame.get(), "Color Rect",
                                           Rect(100, 300, 80, 80), paint);

  // Example 4: Text Changing Node
  auto font = Font(getFontManager(), "Ubuntu", 24);
  auto text_node =
      AddNode<TextNode>(main_frame.get(), "Dynamic Text", "Hello", font, paint);

  // --- Animations ---
  // main_frame rotation
  getAnimator() << (RotateBy(main_frame, 360.0f, 3.0f, easing::linear) &
                    RotateBy(main_frame, -360.0f, 3.0f, easing::linear));

  // moving_circle position
  getAnimator() << (MoveTo(moving_circle, Point(500, 300), 2.0f,
                           easing::easeInOutQuad) &
                    Shift(moving_circle, Point(-400, -200), 2.0f,
                          easing::easeInOutQuad));

  // resizing_circle radius
  getAnimator() << (Animate(resizing_circle, "Radius", 30.0f, 80.0f, 1.5f,
                            easing::easeOutElastic) &
                    Animate(resizing_circle, "Radius", 80.0f, 30.0f, 1.5f,
                            easing::easeOutElastic));

  // color_rect color
  getAnimator() << (Animate(color_rect, "Color", SK_ColorWHITE, SK_ColorRED,
                            2.0f, easing::easeInOutSine) &
                    Animate(color_rect, "Color", SK_ColorRED, SK_ColorWHITE,
                            2.0f, easing::easeInOutSine));
}

void TestScene2::update(float dt, ScriptManager &scriptManager) {
  Scene::update(dt, scriptManager);
  getAnimator().update(dt);
}

void TestScene2::render(SkCanvas *canvas) {
  canvas->clear(Color(22, 22, 22));
  Scene::render(canvas);
}

TestScene3::TestScene3(const SkRect &world_bounds, ScriptManager &scriptManager)
    : Scene(world_bounds, scriptManager) {
  auto stroke_colors = {SK_ColorBLUE, SK_ColorCYAN};
  auto frame1 =
      AddNode<FrameNode>(this, "Frame 1", Rect(50, 50, 300, 200), 20, 20,
                         Color(0xFF22252E), // Darker fill
                         8.0f,              // High stroke width
                         stroke_colors);    // Gradient stroke colors

  auto stroke_colors2 = {Color(0xffd301ec), Color(0xff5b05c4)};
  auto frame2 =
      AddNode<FrameNode>(this, "Frame 2", Rect(400, 50, 300, 200), 20, 20,
                         Color(0xFF22252E), // Darker fill
                         8.0f,              // High stroke width
                         stroke_colors2);   // Gradient stroke colors

  auto stroke_colors3 = {Color(0xffa90057), Color(0xffe341a7)};
  auto frame3 =
      AddNode<FrameNode>(this, "Frame 3", Rect(225, 300, 300, 200), 20, 20,
                         Color(0xFF22252E), // Darker fill
                         8.0f,              // High stroke width
                         stroke_colors3);   // Gradient stroke colors

  auto stroke_colors4 = {Color(0xff26907c), Color(0xff84bd9f)};
  auto frame4 =
      AddNode<FrameNode>(this, "Frame 4", Rect(225, 550, 300, 200), 20, 20,
                         Color(0xFF22252E), // Darker fill
                         8.0f,              // High stroke width
                         stroke_colors4);   // Gradient stroke colors

  auto gray_gradient = {Color(0xff5d657d), Color(0xff8b95b1)};
  auto top_frame = AddNode<FrameNode>(frame1.get(), "Top Frame",
                                      Rect(75, -25, 150, 50), 4, 4,
                                      Color(0xFF474d5f), // Darker fill
                                      2.0f,              // High stroke width
                                      gray_gradient); // Gradient stroke colors
}

void TestScene3::render(SkCanvas *canvas) {
  canvas->clear(Color(22, 22, 22));
  Scene::render(canvas);
}

void TestScene3::update(float dt, ScriptManager &scriptManager) {
  Scene::update(dt, scriptManager);
  getAnimator().update(dt);
}

class TitleScene : public Scene {
public:
  TitleScene(const SkRect &world_bounds, ScriptManager &scriptManager)
      : Scene(world_bounds, scriptManager) {
    auto title_font = Font(getFontManager(), "Ubuntu", 64);
    auto paint = Paint().color(SK_ColorWHITE);
    auto title = AddNodeAligned<TextNode>(
        this, world_bounds, Directions::CENTER, 0.0f, "Title",
        "Welcome to the Animation Showcase", title_font, paint);

    auto subtitle_font = Font(getFontManager(), "Ubuntu", 32);
    auto subtitle = AddNode<TextNode>(this, "Subtitle", "Animation Groups Demo",
                                      subtitle_font, paint);
    subtitle->next_to(title, Directions::DOWN, 20.0f);

    // 1. Text animation sequence
    auto text_seq =
        Animate(title, "Opacity", 0.0f, 1.0f, 2.0f, easing::easeInOutQuad) &
        Animate(subtitle, "Opacity", 0.0f, 1.0f, 2.0f, easing::easeInOutQuad);

    // 2. Decorative moving circle animation
    auto circle_paint = Paint().color(SK_ColorCYAN).antiAlias(true);
    auto moving_circle = AddNode<CircleNode>(
        this, "Deco Circle", Point(-50, world_bounds.centerY() + 100), 10.0f,
        circle_paint);

    // 3. Group them in parallel
    getAnimator() << (std::move(text_seq) |
                      MoveTo(moving_circle,
                             Point(world_bounds.width() + 50,
                                   world_bounds.centerY() + 100),
                             4.0f, easing::linear));

    auto circle2 = AddNode<CircleNode>(
        this, "Circle 2", Point(world_bounds.centerX(), world_bounds.centerY()),
        100.0f, Paint().color(SK_ColorMAGENTA).antiAlias(true));
    // Explicitly set initial state *before* adding animation
    printf("TitleScene: Explicitly setting circle2 opacity and scale\n");
    circle2->getProperty<float>("Opacity").value = 0.0f;
    if (circle2->getProperty<float>("Opacity").setter) {
        circle2->getProperty<float>("Opacity").setter(0.0f);
    }
    circle2->getProperty<SkPoint>("Scale").value = SkPoint::Make(0.0f, 0.0f);
    if (circle2->getProperty<SkPoint>("Scale").setter) {
        circle2->getProperty<SkPoint>("Scale").setter(SkPoint::Make(0.0f, 0.0f));
    }
    printf("TitleScene: circle2 opacity after explicit set: %f\n", circle2->getProperty<float>("Opacity").value);
    printf("TitleScene: circle2 scale after explicit set: (%f, %f)\n", circle2->getProperty<SkPoint>("Scale").value.x(), circle2->getProperty<SkPoint>("Scale").value.y());

    getAnimator() << Create(circle2, 2.0f, easing::easeOutBack);
  }

  void render(SkCanvas *canvas) override {
    canvas->clear(Color(22, 22, 22));
    Scene::render(canvas);
  }

  void update(float dt, ScriptManager &scriptManager) override {
    Scene::update(dt, scriptManager);
    getAnimator().update(dt);
  }
};

void create_timeline(ScriptManager &script_manager, Timeline &timeline) {
  auto scene = std::make_unique<TitleScene>(SkRect::MakeLTRB(0, 0, 800, 600),
                                            script_manager);
  auto scene1 = std::make_unique<TestScene>(SkRect::MakeLTRB(0, 0, 800, 600),
                                            script_manager);
  auto scene2 = std::make_unique<TestScene2>(SkRect::MakeLTRB(0, 0, 800, 600),
                                             script_manager);
  auto scene3 = std::make_unique<TestScene3>(SkRect::MakeLTRB(0, 0, 800, 600),
                                             script_manager);
  timeline.add_scene(std::move(scene));
  // timeline.add_scene(std::move(scene1));
  // timeline.add_scene(std::move(scene2));
  // timeline.add_scene(std::move(scene3));
}
