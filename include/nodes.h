#pragma once

#include "include/core/SkFont.h"
#include "include/core/SkFontMgr.h"
#include "include/core/SkMaskFilter.h"
#include "include/core/SkPaint.h"
#include "include/effects/SkBlurMaskFilter.h"
#include "include/effects/SkGradientShader.h"
#include "include/effects/SkImageFilters.h"
#include "scene.h"

#include <initializer_list>

// --- Base class for drawable nodes ---
class DrawableNode : public Node {
public:
  DrawableNode(const std::string &name, const SkPaint &paint)
      : Node(name), paint(paint) {
    printf("DrawableNode %s constructor: Initial paint alpha: %d\n", name.c_str(), paint.getAlpha());
    addProperty<SkPaint>("Paint", paint,
                         [this](const SkPaint &p) { setPaint(p); });
    addProperty<SkColor>("Color", paint.getColor(),
                         [this](const SkColor &c) { this->paint.setColor(c); });
    addProperty<float>(
        "Opacity", paint.getAlpha() / 255.0f, [this](float alpha) {
          this->paint.setAlpha(static_cast<uint8_t>(alpha * 255));
          printf("DrawableNode %s Opacity setter called. New alpha: %d\n", this->name.c_str(), static_cast<uint8_t>(alpha * 255));
        });

  }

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
  RectangleNode(const std::string &name, const SkRect &rect,
                const SkPaint &paint)
      : DrawableNode(name, paint),
        rect(SkRect::MakeWH(rect.width(), rect.height())) {
    setPosition(rect.x(), rect.y());
    local_bounds = this->rect;
  }

protected:
  void draw(SkCanvas *canvas) override { canvas->drawRect(rect, paint); }

private:
  SkRect rect;
};

class CircleNode : public DrawableNode {
public:
  CircleNode(const std::string &name, const SkPoint &initial_position,
             SkScalar initial_radius, const SkPaint &paint)
      : DrawableNode(name, paint) {
    setPosition(initial_position.x(), initial_position.y());

    addProperty<float>("Radius", initial_radius, [this](float r) {
      // Update local_bounds relative to (0,0)
      local_bounds = SkRect::MakeLTRB(-r, -r, r, r);
    });
    // Initialize local_bounds with the initial radius relative to (0,0)
    local_bounds = SkRect::MakeLTRB(-initial_radius, -initial_radius,
                                    initial_radius, initial_radius);
  }

protected:
  void draw(SkCanvas *canvas) override {
    printf("CircleNode draw: Paint Alpha: %d\n", paint.getAlpha());
    canvas->drawCircle(SkPoint::Make(0, 0), getProperty<float>("Radius").value,
                       paint);
  }

};

class LineNode : public DrawableNode {
public:
  LineNode(const std::string &name, const SkPoint &p1, const SkPoint &p2,
           const SkPaint &paint)
      : DrawableNode(name, paint), p1(p1), p2(p2) {
    setPosition(p1.x(), p1.y());
    local_bounds.set(SkPoint::Make(0, 0),
                     SkPoint::Make(p2.x() - p1.x(), p2.y() - p1.y()));
    local_bounds.sort();
  }

protected:
  void draw(SkCanvas *canvas) override {
    canvas->drawLine(SkPoint::Make(0, 0),
                     SkPoint::Make(p2.x() - p1.x(), p2.y() - p1.y()), paint);
  }

private:
  SkPoint p1, p2;
};

class RoundedRectNode : public DrawableNode {
public:
  RoundedRectNode(const std::string &name, const SkRect &rect, SkScalar rx,
                  SkScalar ry, const SkPaint &paint)
      : DrawableNode(name, paint),
        rect(SkRect::MakeWH(rect.width(), rect.height())), rx(rx), ry(ry) {
    setPosition(rect.x(), rect.y());
    local_bounds = this->rect;
  }

protected:
  void draw(SkCanvas *canvas) override {
    canvas->drawRoundRect(rect, rx, ry, paint);
  }

private:
  SkRect rect;
  SkScalar rx, ry;
};

class TextNode : public DrawableNode {
public:
  TextNode(const std::string &name, const std::string &initial_text,
           const SkFont &font, const SkPaint &paint)
      : DrawableNode(name, paint), font(font) {
    addProperty<std::string>("Text", initial_text,
                             [this, font](const std::string &t) {
                               SkRect bounds;
                               font.measureText(t.c_str(), t.length(),
                                                SkTextEncoding::kUTF8, &bounds);
                               local_bounds = bounds;
                             });
    SkRect bounds;
    font.measureText(initial_text.c_str(), initial_text.length(),
                     SkTextEncoding::kUTF8, &bounds);
    local_bounds = bounds;
  }

protected:
  void draw(SkCanvas *canvas) override {
    canvas->drawString(getProperty<std::string>("Text").value.c_str(), 0, 0,
                       font, paint);
  }

private:
  SkFont font;
};

class FrameNode : public DrawableNode {
public:
  FrameNode(const std::string &name, const SkRect &rect, SkScalar rx,
            SkScalar ry, SkColor fill_color, float stroke_width,
            std::initializer_list<SkColor> stroke_colors)
      : DrawableNode(name, SkPaint()),
        rect(SkRect::MakeWH(rect.width(), rect.height())), rx(rx), ry(ry) {
    setPosition(rect.x(), rect.y());

    // Initialize local_bounds to match the rectangle's bounds
    local_bounds = this->rect;

    fill_paint.setAntiAlias(true);
    fill_paint.setColor(fill_color);
    fill_paint.setStyle(SkPaint::kFill_Style);

    stroke_paint.setAntiAlias(true);
    stroke_paint.setStyle(SkPaint::kStroke_Style);
    stroke_paint.setStrokeWidth(stroke_width);

    SkPoint gradient_points[] = {{0, 0},
                                 {this->rect.width(), this->rect.height()}};
    stroke_paint.setShader(SkGradientShader::MakeLinear(
        gradient_points, stroke_colors.begin(), nullptr, stroke_colors.size(),
        SkTileMode::kClamp));

    addProperty<SkScalar>(
        "Frame Border Width", stroke_width,
        [this](SkScalar width) { stroke_paint.setStrokeWidth(width); });
    addProperty<SkScalar>("Corner Radius X", rx,
                          [this](SkScalar r) { this->rx = r; });
    addProperty<SkScalar>("Corner Radius Y", ry,
                          [this](SkScalar r) { this->ry = r; });
    addProperty<SkScalar>("Blur Sigma", 1.0f, [this](SkScalar sigma) {
      stroke_paint.setMaskFilter(
          SkMaskFilter::MakeBlur(kSolid_SkBlurStyle, sigma));
    });
  }

protected:
  void draw(SkCanvas *canvas) override {
    canvas->drawRoundRect(rect, rx, ry, fill_paint);
    canvas->drawRoundRect(rect, rx, ry, stroke_paint);
  }

private:
  SkRect rect;
  SkScalar rx, ry;
  SkPaint fill_paint;
  SkPaint stroke_paint;
};

class GridNode : public Node {
public:
  GridNode(const std::string &name, const SkRect &bounds, float initial_spacing,
           const SkPaint &paint)
      : Node(name), bounds(SkRect::MakeWH(bounds.width(), bounds.height())),
        paint(paint) {
    setPosition(bounds.x(), bounds.y());
    local_bounds = this->bounds;
    addProperty<float>("Spacing", initial_spacing, [this](float s) {
      // No direct member to update, but mark dirty to trigger redraw
    });
  }

protected:
  void draw(SkCanvas *canvas) override {
    float spacing = getProperty<float>("Spacing").value;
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
  SkPaint paint;
};
