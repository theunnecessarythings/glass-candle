#pragma once

#include "scene.h"

// --- Node Implementations ---
class RectangleNode : public Node {
public:
  RectangleNode(const SkRect &rect, const SkPaint &paint)
      : rect(rect), paint(paint) {
    local_bounds = rect;
  }

protected:
  void draw(SkCanvas *canvas) override { canvas->drawRect(rect, paint); }

private:
  SkRect rect;
  SkPaint paint;
};

class CircleNode : public Node {
public:
  CircleNode(const SkPoint &center, SkScalar radius, const SkPaint &paint)
      : center(center), radius(radius), paint(paint) {
    local_bounds = SkRect::MakeLTRB(center.x() - radius, center.y() - radius,
                                    center.x() + radius, center.y() + radius);
  }

protected:
  void draw(SkCanvas *canvas) override {
    canvas->drawCircle(center, radius, paint);
  }

private:
  SkPoint center;
  SkScalar radius;
  SkPaint paint;
};
