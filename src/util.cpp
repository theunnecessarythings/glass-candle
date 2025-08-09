#include "util.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace easing {

float linear(float t) { return t; }

float easeInSine(float t) { return 1 - cos((t * M_PI) / 2); }
float easeOutSine(float t) { return sin((t * M_PI) / 2); }
float easeInOutSine(float t) { return -(cos(M_PI * t) - 1) / 2; }

float easeInQuad(float t) { return t * t; }
float easeOutQuad(float t) { return 1 - (1 - t) * (1 - t); }
float easeInOutQuad(float t) {
  return t < 0.5 ? 2 * t * t : 1 - pow(-2 * t + 2, 2) / 2;
}

float easeInCubic(float t) { return t * t * t; }
float easeOutCubic(float t) { return 1 - pow(1 - t, 3); }
float easeInOutCubic(float t) {
  return t < 0.5 ? 4 * t * t * t : 1 - pow(-2 * t + 2, 3) / 2;
}

float easeInQuart(float t) { return t * t * t * t; }
float easeOutQuart(float t) { return 1 - pow(1 - t, 4); }
float easeInOutQuart(float t) {
  return t < 0.5 ? 8 * t * t * t * t : 1 - pow(-2 * t + 2, 4) / 2;
}

float easeInQuint(float t) { return t * t * t * t * t; }
float easeOutQuint(float t) { return 1 - pow(1 - t, 5); }
float easeInOutQuint(float t) {
  return t < 0.5 ? 16 * t * t * t * t * t : 1 - pow(-2 * t + 2, 5) / 2;
}

float easeInExpo(float t) { return t == 0 ? 0 : pow(2, 10 * t - 10); }
float easeOutExpo(float t) { return t == 1 ? 1 : 1 - pow(2, -10 * t); }
float easeInOutExpo(float t) {
  return t == 0    ? 0
         : t == 1  ? 1
         : t < 0.5 ? pow(2, 20 * t - 10) / 2
                   : (2 - pow(2, -20 * t + 10)) / 2;
}

float easeInCirc(float t) { return 1 - sqrt(1 - pow(t, 2)); }
float easeOutCirc(float t) { return sqrt(1 - pow(t - 1, 2)); }
float easeInOutCirc(float t) {
  return t < 0.5 ? (1 - sqrt(1 - pow(2 * t, 2))) / 2
                 : (sqrt(1 - pow(-2 * t + 2, 2)) + 1) / 2;
}

float easeInBack(float t) {
  const float c1 = 1.70158f;
  const float c3 = c1 + 1;
  return c3 * t * t * t - c1 * t * t;
}
float easeOutBack(float t) {
  const float c1 = 1.70158f;
  const float c3 = c1 + 1;
  return 1 + c3 * pow(t - 1, 3) + c1 * pow(t - 1, 2);
}
float easeInOutBack(float t) {
  const float c1 = 1.70158f;
  const float c2 = c1 * 1.525f;
  return t < 0.5 ? (pow(2 * t, 2) * ((c2 + 1) * 2 * t - c2)) / 2
                 : (pow(2 * t - 2, 2) * ((c2 + 1) * (t * 2 - 2) + c2) + 2) / 2;
}

float easeInElastic(float t) {
  const float c4 = (2 * M_PI) / 3;
  return t == 0   ? 0
         : t == 1 ? 1
                  : -pow(2, 10 * t - 10) * sin((t * 10 - 10.75) * c4);
}
float easeOutElastic(float t) {
  const float c4 = (2 * M_PI) / 3;
  return t == 0   ? 0
         : t == 1 ? 1
                  : pow(2, -10 * t) * sin((t * 10 - 0.75) * c4) + 1;
}
float easeInOutElastic(float t) {
  const float c5 = (2 * M_PI) / 4.5;
  return t == 0   ? 0
         : t == 1 ? 1
         : t < 0.5
             ? -(pow(2, 20 * t - 10) * sin((20 * t - 11.125) * c5)) / 2
             : (pow(2, -20 * t + 10) * sin((20 * t - 11.125) * c5)) / 2 + 1;
}

float easeOutBounce(float t) {
  const float n1 = 7.5625f;
  const float d1 = 2.75f;

  if (t < 1 / d1) {
    return n1 * t * t;
  } else if (t < 2 / d1) {
    return n1 * (t -= 1.5f / d1) * t + 0.75f;
  } else if (t < 2.5 / d1) {
    return n1 * (t -= 2.25f / d1) * t + 0.9375f;
  } else {
    return n1 * (t -= 2.625f / d1) * t + 0.984375f;
  }
}

float easeInBounce(float t) { return 1 - easeOutBounce(1 - t); }

float easeInOutBounce(float t) {
  return t < 0.5 ? (1 - easeOutBounce(1 - 2 * t)) / 2
                 : (1 + easeOutBounce(2 * t - 1)) / 2;
}

} // namespace easing

// --- Interpolation ---
float lerp(float start, float end, float t) {
  return start * (1.0f - t) + end * t;
}

SkPoint lerp(const SkPoint &start, const SkPoint &end, float t) {
  return SkPoint::Make(lerp(start.x(), end.x(), t),
                       lerp(start.y(), end.y(), t));
}

SkColor lerp(SkColor start, SkColor end, float t) {
  return SkColorSetARGB(
      static_cast<U8CPU>(lerp(static_cast<float>(SkColorGetA(start)),
                              static_cast<float>(SkColorGetA(end)), t)),
      static_cast<U8CPU>(lerp(static_cast<float>(SkColorGetR(start)),
                              static_cast<float>(SkColorGetR(end)), t)),
      static_cast<U8CPU>(lerp(static_cast<float>(SkColorGetG(start)),
                              static_cast<float>(SkColorGetG(end)), t)),
      static_cast<U8CPU>(lerp(static_cast<float>(SkColorGetB(start)),
                              static_cast<float>(SkColorGetB(end)), t)));
}

// --- Math Utilities ---
float map(float value, float inMin, float inMax, float outMin, float outMax) {
  // Avoid division by zero
  if (inMin == inMax) {
    return outMin;
  }
  return (value - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

// --- Animation System ---

Animation::Animation(float duration, easing::EasingFunc easing, bool loop)
    : duration(duration), easing_func(easing), current_time(0.0f),
      finished(false), loop(loop) {}

void Animation::update(float dt) {
  if (finished)
    return;

  current_time += dt;
  float progress = fmin(current_time / duration, 1.0f);
  float eased_progress = easing_func(progress);

  apply(eased_progress);

  if (progress >= 1.0f) {
    if (loop) {
      reset();
    } else {
      finished = true;
    }
  }
}

bool Animation::isFinished() const { return finished; }

bool Animation::isLooping() const { return loop; }

void Animation::reset() {
  current_time = 0.0f;
  finished = false;
}

void Animator::addAnimation(std::unique_ptr<Animation> animation) {
  animations.push_back(std::move(animation));
}

void Animator::update(float dt) {
  if (!is_playing)
    return; // Only update if playing
  for (auto &anim : animations) {
    anim->update(dt);
  }
  // Remove finished non-looping animations
  animations.erase(std::remove_if(animations.begin(), animations.end(),
                                  [](const std::unique_ptr<Animation> &anim) {
                                    return anim->isFinished() &&
                                           !anim->isLooping();
                                  }),
                   animations.end());
}

void Animator::clear() { animations.clear(); }

bool Animator::hasAnimations() const { return !animations.empty(); }

void Animator::play() { is_playing = true; }

void Animator::stop() { is_playing = false; }

void Animator::resetAll() {
  for (auto &anim : animations) {
    anim->reset();
    anim->apply(0.0f); // Apply the initial state immediately
  }
  is_playing = false; // Stop after reset
}

float Animator::getCurrentTime() const {
  float max_time = 0.0f;
  for (const auto &anim : animations) {
    if (anim->getCurrentTime() > max_time) {
      max_time = anim->getCurrentTime();
    }
  }
  return max_time;
}

float Animator::getTotalDuration() const {
  float max_duration = 0.0f;
  for (const auto &anim : animations) {
    if (anim->getDuration() > max_duration) {
      max_duration = anim->getDuration();
    }
  }
  return max_duration;
}
