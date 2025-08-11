#pragma once

#include "nodes.h"
#include "scene.h"
#include <memory>
#include <utility> // For std::forward

namespace SceneHelpers {

template <typename NodeType, typename... Args>
std::shared_ptr<NodeType> AddNode(Scene *scene, Args &&...args) {
  auto node = std::make_shared<NodeType>(std::forward<Args>(args)...);
  scene->getRoot()->addChild(node);
  return node;
}

template <typename NodeType, typename... Args>
std::shared_ptr<NodeType> AddNode(Node *parent, Args &&...args) {
  auto node = std::make_shared<NodeType>(std::forward<Args>(args)...);
  parent->addChild(node);
  return node;
}

template <typename NodeType, typename... Args>
std::shared_ptr<NodeType>
AddNodeAligned(Scene *scene, const SkRect &world_bounds,
               const SkPoint &alignment, float padding, Args &&...args) {
  auto node = std::make_shared<NodeType>(std::forward<Args>(args)...);

  node->align_to_scene(world_bounds, alignment,
                       padding); // Implemented alignment logic
  scene->getRoot()->addChild(node);
  return node;
}

} // namespace SceneHelpers
