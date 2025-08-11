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
  if (!is_playing || animations.empty() ||
      current_animation_index >= animations.size()) {
    return;
  }

  auto &current_animation = animations[current_animation_index];
  if (!current_animation->isFinished()) {
    current_animation->update(dt);
  }

  if (current_animation->isFinished()) {
    current_animation_index++;
  }
}

void Animator::clear() { animations.clear(); }

bool Animator::hasAnimations() const { return !animations.empty(); }

void Animator::play() { is_playing = true; }

void Animator::stop() { is_playing = false; }

void Animator::resetAll() {
  for (auto &anim : animations) {
    anim->reset(); // This will now recursively reset and apply initial state
  }
  current_animation_index = 0;
  is_playing = false; // Stop after reset
}

float Animator::getCurrentTime() const {
  float time = 0.0f;
  for (size_t i = 0; i < current_animation_index; ++i) {
    if (i < animations.size()) {
      time += animations[i]->getDuration();
    }
  }
  if (current_animation_index < animations.size()) {
    time += animations[current_animation_index]->getCurrentTime();
  }
  return time;
}

float Animator::getTotalDuration() const {
  float total_duration = 0.0f;
  for (const auto &anim : animations) {
    total_duration += anim->getDuration();
  }
  return total_duration;
}

ParallelGroup::ParallelGroup(std::vector<std::unique_ptr<Animation>> anims)
    : Animation(0, easing::linear), animations(std::move(anims)) {
  float max_duration = 0.0f;
  for (const auto &anim : this->animations) {
    if (anim->getDuration() > max_duration) {
      max_duration = anim->getDuration();
    }
  }
  duration = max_duration;
}

void ParallelGroup::update(float dt) {
  if (finished)
    return;

  current_time += dt;

  for (auto &anim : animations) {
    if (!anim->isFinished()) {
      anim->update(dt);
    }
  }

  if (current_time >= duration) {
    finished = true;
  }
}

void ParallelGroup::reset() {
  Animation::reset(); // Resets current_time and finished flag for the group
  for (auto &anim : animations) {
    anim->reset();
    anim->apply(0.0f); // Apply initial state for children
  }
}

bool ParallelGroup::isFinished() const { return finished; }

SequentialAnimation::SequentialAnimation(
    std::vector<std::unique_ptr<Animation>> anims)
    : Animation(0, easing::linear), animations(std::move(anims)) {
  float total_duration = 0.0f;
  for (const auto &anim : this->animations) {
    total_duration += anim->getDuration();
  }
  duration = total_duration;
}

void SequentialAnimation::update(float dt) {
  if (finished)
    return;

  current_time += dt;

  if (current_animation_index < animations.size()) {
    auto &current_anim = animations[current_animation_index];
    if (!current_anim->isFinished()) {
      current_anim->update(dt);
    }
    if (current_anim->isFinished()) {
      current_animation_index++;
    }
  }

  if (current_animation_index >= animations.size()) {
    finished = true;
  }
}

void SequentialAnimation::reset() {
  Animation::reset(); // Resets current_time and finished flag for the group
  current_animation_index = 0; // Reset index for sequential
  for (auto &anim : animations) {
    anim->reset();
    anim->apply(0.0f); // Apply initial state for children
  }
}

bool SequentialAnimation::isFinished() const { return finished; }
