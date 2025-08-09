#pragma once

#include <cmath>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "include/core/SkColor.h"
#include "include/core/SkPoint.h"

// Forward declaration
class Animation;
class Animator;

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

// --- Interpolation ---
float lerp(float start, float end, float t);
SkPoint lerp(const SkPoint &start, const SkPoint &end, float t);
SkColor lerp(SkColor start, SkColor end, float t);

// --- Math Utilities ---
float map(float value, float inMin, float inMax, float outMin, float outMax);
