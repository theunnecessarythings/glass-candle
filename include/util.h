#pragma once

#include <cmath>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "include/core/SkColor.h"
#include "include/core/SkPoint.h"
#include "script_manager.h"

// Forward declaration
class Animation;
class Animator;

void watch_and_reload(
    const std::string &watch_dir, const std::string &build_dir,
    const std::string &so_path, ScriptManager &sm, Timeline &tl,
    std::chrono::milliseconds debounce = std::chrono::milliseconds(400));

namespace easing {

// Easing function type, takes a float from 0 to 1 and returns a float
using EasingFunc = std::function<float(float)>;

// Linear
float linear(float t);

// Sine
float easeInSine(float t);
float easeOutSine(float t);
float easeInOutSine(float t);

// Quad
float easeInQuad(float t);
float easeOutQuad(float t);
float easeInOutQuad(float t);

// Cubic
float easeInCubic(float t);
float easeOutCubic(float t);
float easeInOutCubic(float t);

// Quart
float easeInQuart(float t);
float easeOutQuart(float t);
float easeInOutQuart(float t);

// Quint
float easeInQuint(float t);
float easeOutQuint(float t);
float easeInOutQuint(float t);

// Expo
float easeInExpo(float t);
float easeOutExpo(float t);
float easeInOutExpo(float t);

// Circ
float easeInCirc(float t);
float easeOutCirc(float t);
float easeInOutCirc(float t);

// Back
float easeInBack(float t);
float easeOutBack(float t);
float easeInOutBack(float t);

// Elastic
float easeInElastic(float t);
float easeOutElastic(float t);
float easeInOutElastic(float t);

// Bounce
float easeOutBounce(float t);
float easeInBounce(float t);
float easeInOutBounce(float t);

} // namespace easing

// --- Geometry Helpers ---
#include "include/core/SkRect.h"
inline SkRect Rect(float x, float y, float width, float height) {
  return SkRect::MakeXYWH(x, y, width, height);
}

inline SkPoint Point(float x, float y) { return SkPoint::Make(x, y); }

inline SkColor Color(uint32_t color) { return SkColor(color); }
inline SkColor Color(int r, int g, int b, int a = 255) {
  return SkColorSetARGB(a, r, g, b);
}

// --- Paint Helpers ---
#include "include/core/SkMaskFilter.h"        // Include SkMaskFilter header
#include "include/core/SkPaint.h"             // Include SkPaint header
#include "include/core/SkShader.h"            // Include SkShader header
#include "include/effects/SkBlurMaskFilter.h" // Include SkBlurMaskFilter header

namespace PaintHelpers {

class PaintBuilder {
public:
  PaintBuilder() : paint_() {}

  operator SkPaint() const { return paint_; } // Implicit conversion to SkPaint

  PaintBuilder &color(SkColor color) {
    paint_.setColor(color);
    return *this;
  }

  PaintBuilder &antiAlias(bool aa) {
    paint_.setAntiAlias(aa);
    return *this;
  }

  PaintBuilder &stroke(float width = 1.0f) {
    paint_.setStyle(SkPaint::kStroke_Style);
    paint_.setStrokeWidth(width);
    return *this;
  }

  PaintBuilder &fill() {
    paint_.setStyle(SkPaint::kFill_Style);
    return *this;
  }

  PaintBuilder &maskFilter(sk_sp<SkMaskFilter> maskFilter) {
    paint_.setMaskFilter(maskFilter);
    return *this;
  }

  PaintBuilder &blur(float sigma) {
    paint_.setMaskFilter(SkMaskFilter::MakeBlur(kNormal_SkBlurStyle, sigma));
    return *this;
  }

  PaintBuilder &shader(sk_sp<SkShader> shader) {
    paint_.setShader(shader);
    return *this;
  }

private:
  SkPaint paint_;
};

inline PaintBuilder Paint() { return PaintBuilder(); }

} // namespace PaintHelpers

// --- Font Helpers ---
#include "include/core/SkFont.h"
#include "include/core/SkFontMgr.h"

inline SkFont Font(sk_sp<SkFontMgr> font_manager, const char* family_name, SkScalar size) {
  auto tf = font_manager->matchFamilyStyle(family_name, SkFontStyle());
  return SkFont(tf, size);
}

// --- Interpolation ---
float lerp(float start, float end, float t);
SkPoint lerp(const SkPoint &start, const SkPoint &end, float t);
SkColor lerp(SkColor start, SkColor end, float t);

// --- Math Utilities ---
float map(float value, float inMin, float inMax, float outMin, float outMax);
