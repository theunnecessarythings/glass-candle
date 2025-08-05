#pragma once

#include "nodes.h"
#include "scene.h"

class TestScene : public Scene {
public:
  TestScene(const SkRect &world_bounds) : Scene(world_bounds) {
    // Create a rectangle
    SkRect rect = SkRect::MakeXYWH(100, 100, 200, 150);
    SkPaint rect_paint;
    rect_paint.setColor(SK_ColorBLUE);
    rect_paint.setAntiAlias(true);
    auto rectangle = std::make_shared<RectangleNode>(rect, rect_paint);
    getRoot()->addChild(rectangle);
    rectangle_node = rectangle.get();

    // Create a circle
    SkPoint circle_center = SkPoint::Make(400, 300);
    SkScalar circle_radius = 50;
    SkPaint circle_paint;
    circle_paint.setColor(SK_ColorRED);
    circle_paint.setAntiAlias(true);
    auto circle = std::make_shared<CircleNode>(circle_center, circle_radius,
                                               circle_paint);
    getRoot()->addChild(circle);
    circle_node = circle.get();
  }

  void update(float dt) override {
    // Animate the rectangle
    if (rectangle_node) {
      rectangle_node->rotate(45.0f * dt); // Rotate 45 degrees per second
    }

    // Animate the circle
    if (circle_node) {
      static float angle = 0.0f;
      angle += 1.0f * dt; // 1 radian per second
      float x = 400 + 100 * cos(angle);
      float y = 300 + 100 * sin(angle);
      circle_node->setPosition(x, y);
    }

    // Call the base class update to update the node transforms
    Scene::update(dt);
  }

private:
  Node *rectangle_node = nullptr;
  Node *circle_node = nullptr;
};
