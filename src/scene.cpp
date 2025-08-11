#include "scene.h"
#include "animation.h"
#include "app.h"
#include "script_manager.h"
#include "util.h"
#include <chaiscript/chaiscript.hpp>
#include <iostream>

void Timeline::render(SkCanvas *canvas) {
  if (scenes.empty())
    return;
  Scene &scene = *scenes[current_scene];
  scene.render(canvas);
}

void Timeline::add_scene(std::unique_ptr<Scene> scene) {
  scenes.push_back(std::move(scene));
}

void Timeline::next_scene() {
  current_scene = (current_scene + 1) % scenes.size();
  if (current_scene == 0) {
    total_time = 0.0f;
  }
  if (!scenes.empty()) {
    Animator& animator = scenes[current_scene]->getAnimator();
    animator.resetAll();
    animator.play();
  }
}

void Timeline::previous_scene() {
  current_scene = (current_scene - 1 + scenes.size()) % scenes.size();
}

Scene &Timeline::get_current_scene() { return *scenes[current_scene]; }

void Node::setScriptCode(const std::string &code,
                         ScriptManager &scriptManager) {
  script_code = code;
  markDirty();
  scriptManager.registerScript(name, script_code);
}

chaiscript::Boxed_Value Node::getChaiProperty(const std::string &name) {
  for (const auto &prop : properties) {
    if (prop->label == name) {
      return prop->getBoxedValue();
    }
  }
  throw std::runtime_error("Property not found or not exposed to ChaiScript: " +
                           name);
}

void Node::setChaiProperty(const std::string &name,
                           chaiscript::Boxed_Value value) {
  for (const auto &prop : properties) {
    if (prop->label == name) {
      prop->setChaiValue(value);
      return;
    }
  }
  throw std::runtime_error("Property not found: " + name);
}

void Node::update(float dt, ScriptManager &scriptManager) {
  if (!script_code.empty()) {
    scriptManager.executeNodeScriptUpdate(name, shared_from_this(), dt);
  }
  for (const auto &child : children) {
    child->update(dt, scriptManager);
  }
}

float Timeline::get_current_scene_time() const { return current_time; }

float Timeline::get_total_time() const { return total_time; }

size_t Timeline::get_scene_count() const { return scenes.size(); }

const Scene &Timeline::get_scene(size_t index) const { return *scenes[index]; }

int Timeline::get_current_scene_index() const { return current_scene; }

void Quadtree::clear() {
  objects.clear();
  for (int i = 0; i < 4; ++i) {
    if (nodes[i]) {
      nodes[i]->clear();
      nodes[i].reset();
    }
  }
}

void Quadtree::split() {
  float subWidth = bounds.width() / 2.0f;
  float subHeight = bounds.height() / 2.0f;
  float x = bounds.x();
  float y = bounds.y();

  nodes[0] = std::make_unique<Quadtree>(
      level + 1, SkRect::MakeXYWH(x + subWidth, y, subWidth, subHeight));
  nodes[1] = std::make_unique<Quadtree>(
      level + 1, SkRect::MakeXYWH(x, y, subWidth, subHeight));
  nodes[2] = std::make_unique<Quadtree>(
      level + 1, SkRect::MakeXYWH(x, y + subHeight, subWidth, subHeight));
  nodes[3] = std::make_unique<Quadtree>(
      level + 1,
      SkRect::MakeXYWH(x + subWidth, y + subHeight, subWidth, subHeight));
}

void Node::addChild(std::shared_ptr<Node> child) {
  if (child) {
    child->parent = this;
    children.push_back(child);
    child->markDirty();
  }
}

void Node::removeChild(std::shared_ptr<Node> child_to_remove) {
  // Find and remove the child from the children vector
  auto it = std::remove(children.begin(), children.end(), child_to_remove);
  if (it != children.end()) {
    children.erase(it, children.end());
    child_to_remove->parent = nullptr; // Detach from parent
    markDirty(); // Mark this node as dirty since its children changed
  }
}

void Node::updateTransforms(std::list<std::shared_ptr<Node>> &allNodes) {
  if (is_dirty) {
    if (parent) {
      world_matrix = parent->world_matrix;
      world_matrix.preConcat(local_matrix);
    } else {
      world_matrix = local_matrix;
    }

    // Update world bounds based on the new world matrix
    world_matrix.mapRect(&world_bounds, local_bounds);

    is_dirty = false;
  }

  // Add self to the list for the quadtree (if it's a drawable node)
  if (isDrawable()) {
    allNodes.push_back(shared_from_this());
  }

  for (const auto &child : children) {
    child->updateTransforms(allNodes);
  }
}

void Node::render(SkCanvas *canvas) {
  canvas->save();
  canvas->concat(world_matrix);
  draw(canvas);
  canvas->restore();
}

void Node::setPosition(float x, float y) {
  getProperty<SkPoint>("Position").value = SkPoint::Make(x, y);
  getProperty<SkPoint>("Position").setter(SkPoint::Make(x, y));
  recomputeLocalMatrix();
}

void Node::translate(float dx, float dy) {
  getProperty<SkPoint>("Position").value.offset(dx, dy);
  recomputeLocalMatrix();
}

void Node::rotate(float degrees, float px, float py) {
  getProperty<float>("Rotation").value = degrees;
  recomputeLocalMatrix();
}

void Node::scale(float sx, float sy, float px, float py) {
  getProperty<SkPoint>("Scale").value.set(sx, sy);
  recomputeLocalMatrix();
}

void Node::markDirty() {
  if (is_dirty)
    return;
  is_dirty = true;
  for (const auto &child : children) {
    child->markDirty();
  }
}

void Node::recomputeLocalMatrix() {
  local_matrix.reset();

  local_matrix.preTranslate(position.x(), position.y());

  local_matrix.preTranslate(local_bounds.centerX(), local_bounds.centerY());

  local_matrix.preRotate(rotation);

  local_matrix.preScale(scale_factor.x(), scale_factor.y());

  local_matrix.preTranslate(-local_bounds.centerX(), -local_bounds.centerY());

  markDirty();
}

void Node::shift(const SkPoint &offset) {
  SkPoint current_pos = getLocalPosition();
  setPosition(current_pos.x() + offset.x(), current_pos.y() + offset.y());
}

SkRect Node::getBoundsAtOrigin() const {
  SkMatrix m_no_pos;
  m_no_pos.preTranslate(local_bounds.centerX(), local_bounds.centerY());
  m_no_pos.preRotate(getProperty<float>("Rotation").value);
  m_no_pos.preScale(getProperty<SkPoint>("Scale").value.x(),
                    getProperty<SkPoint>("Scale").value.y());
  m_no_pos.preTranslate(-local_bounds.centerX(), -local_bounds.centerY());
  SkRect bbox_no_pos;
  m_no_pos.mapRect(&bbox_no_pos, local_bounds);
  return bbox_no_pos;
}

void Node::move_to_point(const SkPoint &point, bool align_center) {
  if (!align_center) {
    setPosition(point.x(), point.y());
    return;
  }
  SkRect bbox_at_origin = getBoundsAtOrigin();
  SkPoint new_pos = SkPoint::Make(point.x() - bbox_at_origin.centerX(),
                                  point.y() - bbox_at_origin.centerY());
  setPosition(new_pos.x(), new_pos.y());
}

void Node::next_to(std::shared_ptr<Node> other, const SkPoint &direction,
                   float buff) {
  if (!other)
    return;

  // Assumes this and other are siblings.
  SkRect other_bbox_parent;
  other->local_matrix.mapRect(&other_bbox_parent, other->local_bounds);

  SkRect my_bbox_no_pos = getBoundsAtOrigin();

  SkPoint new_pos;

  // Horizontal positioning
  if (direction.fX > 0) { // Place to the RIGHT of other
    new_pos.fX = other_bbox_parent.fRight - my_bbox_no_pos.fLeft + buff;
  } else if (direction.fX < 0) { // Place to the LEFT of other
    new_pos.fX = other_bbox_parent.fLeft - my_bbox_no_pos.fRight - buff;
  } else { // Align centers horizontally
    new_pos.fX = other_bbox_parent.centerX() - my_bbox_no_pos.centerX();
  }

  // Vertical positioning
  if (direction.fY > 0) { // Place BELOW other
    new_pos.fY = other_bbox_parent.fBottom - my_bbox_no_pos.fTop + buff;
  } else if (direction.fY < 0) { // Place ABOVE other
    new_pos.fY = other_bbox_parent.fTop - my_bbox_no_pos.fBottom - buff;
  } else { // Align centers vertically
    new_pos.fY = other_bbox_parent.centerY() - my_bbox_no_pos.centerY();
  }

  setPosition(new_pos.x(), new_pos.y());
}

void Node::align_to_scene(const SkRect &scene_bounds, const SkPoint &alignment,
                          float buff) {
  if (parent && parent->getParent() != nullptr) {
    // This implementation assumes the node is a direct child of the root,
    // so its parent's coordinate space is the world/scene space.
    // A more robust solution for nested nodes would require updating parent
    // transforms before calculating position.
    // For now, we just return.
    return;
  }

  SkRect my_bbox_no_pos = getBoundsAtOrigin();
  SkPoint target_pos;

  // Horizontal alignment
  if (alignment.fX > 0) { // RIGHT
    target_pos.fX = scene_bounds.fRight - my_bbox_no_pos.fRight - buff;
  } else if (alignment.fX < 0) { // LEFT
    target_pos.fX = scene_bounds.fLeft - my_bbox_no_pos.fLeft + buff;
  } else { // CENTER
    target_pos.fX = scene_bounds.centerX() - my_bbox_no_pos.centerX();
  }

  // Vertical alignment
  if (alignment.fY > 0) { // DOWN
    target_pos.fY = scene_bounds.fBottom - my_bbox_no_pos.fBottom - buff;
  } else if (alignment.fY < 0) { // UP
    target_pos.fY = scene_bounds.fTop - my_bbox_no_pos.fTop + buff;
  } else { // CENTER
    target_pos.fY = scene_bounds.centerY() - my_bbox_no_pos.centerY();
  }

  setPosition(target_pos.x(), target_pos.y());
}

void Quadtree::insert(std::shared_ptr<Node> node) {
  if (nodes[0]) {
    int index = getIndex(node->getWorldBounds());
    if (index != -1) {
      nodes[index]->insert(node);
      return;
    }
  }

  objects.push_back(node);

  if (objects.size() > MAX_OBJECTS && level < MAX_LEVELS) {
    if (!nodes[0]) {
      split();
    }

    auto it = objects.begin();
    while (it != objects.end()) {
      int index = getIndex((*it)->getWorldBounds());
      if (index != -1) {
        nodes[index]->insert(*it);
        it = objects.erase(it);
      } else {
        ++it;
      }
    }
  }
}

void Quadtree::retrieve(std::list<std::shared_ptr<Node>> &returnObjects,
                        const SkRect &rect) {
  int index = getIndex(rect);
  if (index != -1 && nodes[0]) {
    nodes[index]->retrieve(returnObjects, rect);
  }

  returnObjects.insert(returnObjects.end(), objects.begin(), objects.end());
}

int Quadtree::getIndex(const SkRect &rect) {
  int index = -1;
  double verticalMidpoint = bounds.x() + (bounds.width() / 2);
  double horizontalMidpoint = bounds.y() + (bounds.height() / 2);

  bool topQuadrant = (rect.y() < horizontalMidpoint &&
                      rect.y() + rect.height() < horizontalMidpoint);
  bool bottomQuadrant = (rect.y() > horizontalMidpoint);

  if (rect.x() < verticalMidpoint &&
      rect.x() + rect.width() < verticalMidpoint) {
    if (topQuadrant) {
      index = 1;
    } else if (bottomQuadrant) {
      index = 2;
    }
  } else if (rect.x() > verticalMidpoint) {
    if (topQuadrant) {
      index = 0;
    } else if (bottomQuadrant) {
      index = 3;
    }
  }
  return index;
}

void Scene::render(SkCanvas *canvas) {
  if (!canvas)
    return;

  // 1. Update pass: traverse scenegraph, update matrices and bounds, and
  // collect all nodes.
  std::list<std::shared_ptr<Node>> allNodes;
  root->updateTransforms(allNodes);

  // 2. Spatial Partitioning pass: clear and rebuild the quadtree.
  quadtree->clear();
  for (const auto &node : allNodes) {
    quadtree->insert(node);
  }

  // 3. Culling pass: Get only the nodes in the visible area from the
  // quadtree.
  std::list<std::shared_ptr<Node>> visibleNodes;
  SkRect viewBounds = SkRect::MakeIWH(canvas->getBaseLayerSize().width(),
                                      canvas->getBaseLayerSize().height());
  quadtree->retrieve(visibleNodes, viewBounds);

  // 4. Render pass: Iterate only the visible nodes and draw them.
  for (const auto &node : visibleNodes) {
    node->render(canvas);
  }

  // surface->flushAndSubmit();
}

void Scene::update(float dt, ScriptManager &scriptManager) {
  // Default implementation: update all nodes recursively
  root->update(dt, scriptManager);
}

void Timeline::update(float dt, ScriptManager &scriptManager) {
  if (scenes.empty())
    return;

  Scene &current_scene_obj = *scenes[current_scene];

  // Update the current scene's logic, which includes its animator if it has one
  current_scene_obj.update(dt, scriptManager);

  // Now, update timeline's time based on the scene's animation time
  // This ensures consistency even if the scene's update function pauses/resets its animator
  current_time = current_scene_obj.getCurrentSceneAnimationTime();

  // Handle scene transitions based on the scene's total animation duration
  if (current_scene_obj.getTotalSceneAnimationDuration() > 0 && current_time >= current_scene_obj.getTotalSceneAnimationDuration()) {
    if (current_scene == scenes.size() - 1 && !looping) {
      // Last scene and not looping, so just stop
      current_scene_obj.getAnimator().stop();
    } else {
      current_time = 0.0f;
      next_scene();
    }
  }

  total_time += dt; // Total time always advances
}

void Timeline::resetCurrentTime() {
  current_time = 0.0f;
}

void Timeline::set_looping(bool loop) {
  looping = loop;
}

bool Timeline::is_looping() const {
  return looping;
}

void Timeline::reset() {
  current_scene = 0;
  current_time = 0.0f;
  total_time = 0.0f;
  if (!scenes.empty()) {
    Animator& animator = scenes[0]->getAnimator();
    animator.resetAll();
    animator.play();
  }
}

void Timeline::clear_scenes() {
  for (const auto& scene : scenes) {
    if (scene) {
      scene->getAnimator().clear();
    }
  }
  scenes.clear();
  current_scene = 0;
  current_time = 0.0f;
  total_time = 0.0f;
}

float Timeline::get_total_duration() const {
  float total_duration = 0.0f;
  for (const auto& scene : scenes) {
    total_duration += scene->getTotalSceneAnimationDuration();
  }
  return total_duration;
}

float Timeline::get_current_timeline_time() const {
  float timeline_time = 0.0f;
  for (int i = 0; i < current_scene; ++i) {
    timeline_time += scenes[i]->getTotalSceneAnimationDuration();
  }
  timeline_time += get_current_scene_time();
  return timeline_time;
}

Scene::Scene(const SkRect &world_bounds, ScriptManager &scriptManager)
    : quadtree(std::make_unique<Quadtree>(0, world_bounds)),
      scriptManager(scriptManager),
      animator(std::make_unique<Animator>()) {
  class RootNode : public Node {
  public:
    RootNode() : Node("Root") {}

  protected:
    void draw(SkCanvas *canvas) override {}
    bool isDrawable() const override { return false; }
  };
  root = std::make_shared<RootNode>();
}

Scene::~Scene() = default;

float Scene::getCurrentSceneAnimationTime() const {
  if (animator) {
    return animator->getCurrentTime();
  }
  return 0.0f;
}

float Scene::getTotalSceneAnimationDuration() const {
  if (animator && animator->hasAnimations()) {
    return animator->getTotalDuration();
  }
  return scene_duration;
}