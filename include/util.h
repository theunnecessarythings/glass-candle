#pragma once

#include <cmath>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "include/core/SkColor.h"
#include "include/core/SkPoint.h"
#include "scene.h" // For Node and Property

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

// --- Animation System ---

/**
 * @class Animation
 * @brief Base class for all animations. Manages timing and easing.
 */
class Animation {
public:
  Animation(float duration, easing::EasingFunc easing = easing::linear,
            bool loop = false);
  virtual ~Animation() = default;

  void update(float dt);
  bool isFinished() const;
  void reset();
  bool isLooping() const;
  float getDuration() const { return duration; }
  float getCurrentTime() const { return current_time; }
  virtual void apply(float eased_progress) = 0;

protected:
  float duration;
  float current_time;
  easing::EasingFunc easing_func;
  bool finished;
  bool loop;
};

/**
 * @class PropertyAnimation
 * @brief Animates a property of a Node between a start and end value.
 */
template <typename T> class PropertyAnimation : public Animation {
public:
  PropertyAnimation(std::shared_ptr<Node> target,
                    const std::string &property_name, const T &start_value,
                    const T &end_value, float duration,
                    easing::EasingFunc easing = easing::linear,
                    bool loop = false)
      : Animation(duration, easing, loop), target(target),
        property_name(property_name), start_value(start_value),
        end_value(end_value) {}

protected:
  void apply(float eased_progress) override {
    if (auto node = target.lock()) {
      // Get the property reference
      auto &prop = node->getProperty<T>(property_name);

      // Interpolate and set the value
      T current_value = lerp(start_value, end_value, eased_progress);
      prop.value = current_value;

      // Trigger the property's setter callback if it exists
      if (prop.setter) {
        prop.setter(current_value);
      }
    }
  }

private:
  std::weak_ptr<Node> target;
  std::string property_name;
  T start_value;
  T end_value;
};

/**
 * @class Animator
 * @brief Manages a collection of animations, updating them and removing them
 * when finished.
 */
class Animator {
public:
  void addAnimation(std::unique_ptr<Animation> animation);
  void update(float dt);
  void clear();
  bool hasAnimations() const;
  void play();
  void stop();
  void resetAll();
  float getCurrentTime() const;
  float getTotalDuration() const;

private:
  std::vector<std::unique_ptr<Animation>> animations;
  bool is_playing = true;
};
