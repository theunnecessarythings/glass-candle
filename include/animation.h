#pragma once

#include "scene.h"
#include "util.h"

// --- Animation System ---

/**
 * @class Animation
 * @brief Base class for all animations. Manages timing and easing.
 */
class Animation {
public:
  Animation(float duration, easing::EasingFunc easing = easing::linear);
  virtual ~Animation() = default;

  virtual void update(float dt);
  virtual bool isFinished() const;
  virtual void reset();
  float getDuration() const { return duration; }
  float getCurrentTime() const { return current_time; }
  virtual void apply(float eased_progress) = 0;

protected:
  float duration;
  float current_time;
  easing::EasingFunc easing_func;
  bool finished;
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
                    easing::EasingFunc easing = easing::linear)
      : Animation(duration, easing), target(target),
        property_name(property_name), start_value(start_value),
        end_value(end_value) {
    if (target) {
      auto &prop = target->getProperty<T>(property_name);
      prop.value = start_value;
      if (prop.setter) {
        prop.setter(start_value);
      }
    }
  }

protected:
  void apply(float eased_progress) override;

private:
  std::weak_ptr<Node> target;
  std::string property_name;
  T start_value;
  T end_value;
};

template <typename T> void PropertyAnimation<T>::apply(float eased_progress) {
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

/**
 * @class Animator
 * @brief Manages a collection of animations, updating them and removing them
 * when finished.
 */
class Animator {
public:
  void addAnimation(std::unique_ptr<Animation> animation);
  // Overload operator<< for adding animations
  Animator &operator<<(std::unique_ptr<Animation> animation) {
    addAnimation(std::move(animation));
    return *this;
  }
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
  size_t current_animation_index = 0;
  bool is_playing = true;
};

class ParallelGroup : public Animation {
public:
  ParallelGroup(std::vector<std::unique_ptr<Animation>> anims);
  void update(float dt) override;
  void apply(float eased_progress) override {}
  void reset() override;
  bool isFinished() const override;

private:
  std::vector<std::unique_ptr<Animation>> animations;
};

class WaitAnimation : public Animation {
public:
  WaitAnimation(float duration) : Animation(duration) {}
  void apply(float eased_progress) override {}
};

class SequentialAnimation : public Animation {
public:
  SequentialAnimation(std::vector<std::unique_ptr<Animation>> anims);
  void update(float dt) override;
  void apply(float eased_progress) override {}
  void reset() override;
  bool isFinished() const override;

private:
  std::vector<std::unique_ptr<Animation>> animations;
  size_t current_animation_index = 0;
};
