#pragma once

#include "animation.h"
#include <memory>
#include <vector>

namespace Animations {

template <typename T>
std::unique_ptr<PropertyAnimation<T>> Animate(
    std::shared_ptr<Node> target, const std::string &property_name,
    const T &start_value, const T &end_value, float duration,
    easing::EasingFunc easing = easing::linear) {
  return std::make_unique<PropertyAnimation<T>>(
      target, property_name, start_value, end_value, duration, easing);
}

// Sequence and Parallel helper functions remain, as they are useful for
// creating groups from multiple animations at once.

template <typename... Anims>
std::unique_ptr<SequentialAnimation> Sequence(Anims... anims) {
  std::vector<std::unique_ptr<Animation>> animations;
  (animations.push_back(std::move(anims)), ...);
  return std::make_unique<SequentialAnimation>(std::move(animations));
}

template <typename... Anims>
std::unique_ptr<ParallelGroup> Parallel(Anims... anims) {
  std::vector<std::unique_ptr<Animation>> animations;
  (animations.push_back(std::move(anims)), ...);
  return std::make_unique<ParallelGroup>(std::move(animations));
}

inline std::unique_ptr<WaitAnimation> Wait(float duration) {
  return std::make_unique<WaitAnimation>(duration);
}

// Operator overloads for chaining
inline std::unique_ptr<SequentialAnimation>
operator&(std::unique_ptr<Animation> first,
          std::unique_ptr<Animation> second) {
  std::vector<std::unique_ptr<Animation>> animations;
  animations.push_back(std::move(first));
  animations.push_back(std::move(second));
  return std::make_unique<SequentialAnimation>(std::move(animations));
}

inline std::unique_ptr<ParallelGroup>
operator|(std::unique_ptr<Animation> first,
          std::unique_ptr<Animation> second) {
  std::vector<std::unique_ptr<Animation>> animations;
  animations.push_back(std::move(first));
  animations.push_back(std::move(second));
  return std::make_unique<ParallelGroup>(std::move(animations));
}

} // namespace Animations
