#pragma once

#include "include/core/SkFont.h"
#include "include/core/SkFontMgr.h"
#include "include/core/SkMaskFilter.h"
#include "include/core/SkPaint.h"
#include "include/effects/SkBlurMaskFilter.h"
#include "include/effects/SkGradientShader.h"
#include "scene.h"

// --- Base class for drawable nodes ---
class DrawableNode : public Node {
public:
  DrawableNode(const SkPaint &paint) : paint(paint) {}

  SkPaint &getPaint() { return paint; }
  void setPaint(const SkPaint &new_paint) { paint = new_paint; }

  // --- Utility functions for effects ---
  void setColor(SkColor color) { paint.setColor(color); }
  void setStroke(bool stroke, float width = 1.0f) {
    paint.setStyle(stroke ? SkPaint::kStroke_Style : SkPaint::kFill_Style);
    paint.setStrokeWidth(width);
  }
  void setAntiAlias(bool aa) { paint.setAntiAlias(aa); }
  void setBlur(float sigma) {
    paint.setMaskFilter(SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, sigma));
  }
  void setShader(sk_sp<SkShader> shader) { paint.setShader(shader); }

protected:
  SkPaint paint;
};

// --- Node Implementations ---
class RectangleNode : public DrawableNode {
public:
  RectangleNode(const SkRect &rect, const SkPaint &paint)
      : DrawableNode(paint), rect(rect) {
    local_bounds = rect;
  }

protected:
  void draw(SkCanvas *canvas) override { canvas->drawRect(rect, paint); }

private:
  SkRect rect;
};

class CircleNode : public DrawableNode {
public:
  CircleNode(const SkPoint &center, SkScalar radius, const SkPaint &paint)
      : DrawableNode(paint), center(center), radius(radius) {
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
};

class LineNode : public DrawableNode {
public:
  LineNode(const SkPoint &p1, const SkPoint &p2, const SkPaint &paint)
      : DrawableNode(paint), p1(p1), p2(p2) {
    local_bounds.set(p1, p2); local_bounds.sort();
  }

protected:
  void draw(SkCanvas *canvas) override { canvas->drawLine(p1, p2, paint); }

private:
  SkPoint p1, p2;
};

class TextNode : public DrawableNode {
public:
  TextNode(const std::string &text, const SkFont &font, const SkPaint &paint)
      : DrawableNode(paint), text(text), font(font) {
    font.measureText(text.c_str(), text.length(), SkTextEncoding::kUTF8,
                     &local_bounds);
  }

protected:
  void draw(SkCanvas *canvas) override {
    canvas->drawString(text.c_str(), 0, 0, font, paint);
  }

private:
  std::string text;
  SkFont font;
};

class GridNode : public Node {
public:
  GridNode(const SkRect &bounds, float spacing, const SkPaint &paint)
      : bounds(bounds), spacing(spacing), paint(paint) {}

protected:
  void draw(SkCanvas *canvas) override {
    for (float x = bounds.fLeft; x < bounds.fRight; x += spacing) {
      canvas->drawLine({x, bounds.fTop}, {x, bounds.fBottom}, paint);
    }
    for (float y = bounds.fTop; y < bounds.fBottom; y += spacing) {
      canvas->drawLine({bounds.fLeft, y}, {bounds.fRight, y}, paint);
    }
  }
  bool isDrawable() const override { return true; }

private:
  SkRect bounds;
  float spacing;
  SkPaint paint;
};
