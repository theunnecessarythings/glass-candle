#include "animation.h"
#include "scene.h"

Animation::Animation(float duration, easing::EasingFunc easing)
    : duration(duration), easing_func(easing), current_time(0.0f),
      finished(false) {}

void Animation::update(float dt) {
  if (finished)
    return;

  current_time += dt;
  float progress = fmin(current_time / duration, 1.0f);
  float eased_progress = easing_func(progress);

  apply(eased_progress);

  if (progress >= 1.0f) {
    finished = true;
  }
}

bool Animation::isFinished() const { return finished; }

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
}

void Animator::clear() { 
  animations.clear();
}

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
    if (anim && anim->getCurrentTime() > max_time) {
      max_time = anim->getCurrentTime();
    }
  }
  return max_time;
}

float Animator::getTotalDuration() const {
  float max_duration = 0.0f;
  for (const auto &anim : animations) {
    if (anim && anim->getDuration() > max_duration) {
      max_duration = anim->getDuration();
    }
  }
  return max_duration;
}
