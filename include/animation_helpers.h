#pragma once

#include "animation.h"
#include <memory>
#include <vector>

namespace Animations {

template <typename T>
std::unique_ptr<PropertyAnimation<T>>
Animate(std::shared_ptr<Node> target, const std::string &property_name,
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
operator&(std::unique_ptr<Animation> first, std::unique_ptr<Animation> second) {
  std::vector<std::unique_ptr<Animation>> animations;
  animations.push_back(std::move(first));
  animations.push_back(std::move(second));
  return std::make_unique<SequentialAnimation>(std::move(animations));
}

inline std::unique_ptr<ParallelGroup>
operator|(std::unique_ptr<Animation> first, std::unique_ptr<Animation> second) {
  std::vector<std::unique_ptr<Animation>> animations;
  animations.push_back(std::move(first));
  animations.push_back(std::move(second));
  return std::make_unique<ParallelGroup>(std::move(animations));
}

// New helper for MoveTo animation
inline std::unique_ptr<PropertyAnimation<SkPoint>>
MoveTo(std::shared_ptr<Node> target, const SkPoint &end_position,
       float duration, easing::EasingFunc easing = easing::linear) {
  // Get the current position of the node
  SkPoint start_position = target->getLocalPosition();
  return Animate(target, "Position", start_position, end_position, duration,
                 easing);
}

// New helper for Shift animation (now uses RelativePropertyAnimation)
inline std::unique_ptr<RelativePropertyAnimation<SkPoint>>
Shift(std::shared_ptr<Node> target, const SkPoint &offset, float duration,
      easing::EasingFunc easing = easing::linear) {
  return std::make_unique<RelativePropertyAnimation<SkPoint>>(
      target, "Position", offset, duration, easing);
}

// New helper for FadeIn animation
inline std::unique_ptr<PropertyAnimation<float>>
FadeIn(std::shared_ptr<Node> target, float duration,
       easing::EasingFunc easing = easing::linear) {
  // Opacity goes from 0.0 to 1.0
  return Animate(target, "Opacity", 0.0f, 1.0f, duration, easing);
}

// New helper for FadeOut animation
inline std::unique_ptr<PropertyAnimation<float>>
FadeOut(std::shared_ptr<Node> target, float duration,
        easing::EasingFunc easing = easing::linear) {
  // Opacity goes from 1.0 to 0.0
  return Animate(target, "Opacity", 1.0f, 0.0f, duration, easing);
}

// New helper for ScaleTo animation
inline std::unique_ptr<PropertyAnimation<SkPoint>>
ScaleTo(std::shared_ptr<Node> target, const SkPoint &end_scale, float duration,
        easing::EasingFunc easing = easing::linear) {
  SkPoint start_scale = target->getLocalScale();
  return Animate(target, "Scale", start_scale, end_scale, duration, easing);
}

// New helper for ScaleBy animation
inline std::unique_ptr<PropertyAnimation<SkPoint>>
ScaleBy(std::shared_ptr<Node> target, const SkPoint &scale_factor,
        float duration, easing::EasingFunc easing = easing::linear) {
  SkPoint start_scale = target->getLocalScale();
  SkPoint end_scale = SkPoint::Make(start_scale.x() * scale_factor.x(),
                                    start_scale.y() * scale_factor.y());
  return Animate(target, "Scale", start_scale, end_scale, duration, easing);
}

// New helper for RotateTo animation
inline std::unique_ptr<PropertyAnimation<float>>
RotateTo(std::shared_ptr<Node> target, float end_rotation_degrees,
         float duration, easing::EasingFunc easing = easing::linear) {
  float start_rotation_degrees = target->getLocalRotationDegrees();
  return Animate(target, "Rotation", start_rotation_degrees,
                 end_rotation_degrees, duration, easing);
}

// New helper for RotateBy animation
inline std::unique_ptr<PropertyAnimation<float>>
RotateBy(std::shared_ptr<Node> target, float rotation_degrees, float duration,
         easing::EasingFunc easing = easing::linear) {
  float start_rotation_degrees = target->getLocalRotationDegrees();
  float end_rotation_degrees = start_rotation_degrees + rotation_degrees;
  return Animate(target, "Rotation", start_rotation_degrees,
                 end_rotation_degrees, duration, easing);
}

// New helper for Create animation (fade in and scale up)
inline std::unique_ptr<ParallelGroup>
Create(std::shared_ptr<Node> target, float duration,
       easing::EasingFunc easing = easing::easeOutQuad) {

  // Animate opacity from 0 to 1 and scale from 0 to 1
  return Parallel(FadeIn(target, duration, easing),
                  ScaleTo(target, SkPoint::Make(1.0f, 1.0f), duration, easing));
}

} // namespace Animations
