#pragma once
#include "include/core/SkCanvas.h"
#include "include/core/SkColor.h"
#include "include/core/SkFontMgr.h"
#include "include/core/SkMatrix.h"
#include "include/core/SkPaint.h"
#include "include/core/SkPath.h"
#include "include/core/SkPoint.h"
#include "include/core/SkRect.h"
#include "include/core/SkSurface.h"
#include "include/core/SkTypeface.h"
#include "include/ports/SkFontMgr_directory.h"

#include <chaiscript/chaiscript.hpp>
#include <iomanip>
#include <list>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace Directions {
static const SkPoint UP = SkPoint::Make(0, -1);
static const SkPoint DOWN = SkPoint::Make(0, 1);
static const SkPoint LEFT = SkPoint::Make(-1, 0);
static const SkPoint RIGHT = SkPoint::Make(1, 0);
static const SkPoint UL = SkPoint::Make(-1, -1);
static const SkPoint UR = SkPoint::Make(1, -1);
static const SkPoint DL = SkPoint::Make(-1, 1);
static const SkPoint DR = SkPoint::Make(1, 1);
static const SkPoint CENTER = SkPoint::Make(0, 0);
} // namespace Directions

class Animator;
#include "properties.h"

class Node;
class ScriptManager;

#ifdef __EMSCRIPTEN__
static const char *FONT_DIR = "fonts";
#else
static const char *FONT_DIR = "../fonts";
#endif
/**
 * @class Quadtree
 * @brief A 2D spatial partitioning data structure to accelerate spatial
 * queries.
 *
 * This Quadtree helps to quickly find which objects are inside a given area
 * (e.g., the screen) without having to check every single object in the scene.
 */
class Quadtree {
public:
  Quadtree(int level, const SkRect &bounds) : level(level), bounds(bounds) {}

  /**
   * @brief Clears the quadtree, removing all objects and children.
   */
  void clear();

  /**
   * @brief Inserts a node into the quadtree.
   * If the node doesn't fit in a child quadrant, it stays in this node.
   * @param node The node to insert.
   */
  void insert(std::shared_ptr<Node> node);

  /**
   * @brief Retrieves all objects that could potentially collide with a given
   * rectangle.
   * @param returnObjects A list to populate with candidate objects.
   * @param rect The rectangle to check for collisions.
   */
  void retrieve(std::list<std::shared_ptr<Node>> &returnObjects,
                const SkRect &rect);

private:
  void split();

  int getIndex(const SkRect &rect);

  static const int MAX_OBJECTS = 10;
  static const int MAX_LEVELS = 5;

  int level;
  std::list<std::shared_ptr<Node>> objects;
  SkRect bounds;
  std::unique_ptr<Quadtree> nodes[4];
};

/**
 * @class Node
 * @brief The base class for all nodes in the scenegraph.
 *
 * Now includes bounding box calculations for culling.
 */

class Node : public std::enable_shared_from_this<Node> {
public:
  Node(const std::string &name = "Node") : name(name) {
    addProperty<SkPoint>("Position", SkPoint::Make(0, 0),
                         [this](const SkPoint &p) {
                           this->position = p;
                           recomputeLocalMatrix();
                           markDirty();
                         });
    addProperty<float>("Rotation", 0.0f, [this](float r) {
      this->rotation = r;
      recomputeLocalMatrix();
      markDirty();
    });
    addProperty<SkPoint>("Scale", SkPoint::Make(1, 1),
                         [this](const SkPoint &s) {
                           this->scale_factor = s;
                           recomputeLocalMatrix();
                           markDirty();
                         });
    recomputeLocalMatrix();
  }
  virtual ~Node() = default;

  void addChild(std::shared_ptr<Node> child);
  void removeChild(std::shared_ptr<Node> child);

  /**
   * @brief The update pass. Recursively updates transformations and bounding
   * boxes.
   * @param allNodes A list to populate with every node in the scene for the
   * quadtree.
   */
  void updateTransforms(std::list<std::shared_ptr<Node>> &allNodes);

  /**
   * @brief Updates node logic and animations.
   * @param dt The time delta since the last frame.
   */
  virtual void update(float dt, ScriptManager &scriptManager);

  /**
   * @brief The render pass. Draws the node. Culling is now handled by the Scene
   * class.
   */
  void render(SkCanvas *canvas);

  void setPosition(float x, float y);

  void translate(float dx, float dy);

  void rotate(float degrees, float px = 0.0f, float py = 0.0f);

  void scale(float sx, float sy, float px = 0.0f, float py = 0.0f);

  // New positioning methods
  void shift(const SkPoint &offset);
  void move_to_point(const SkPoint &point, bool align_center = true);
  void next_to(std::shared_ptr<Node> other, const SkPoint &direction,
               float buff = 0.25f);
  SkRect getBoundsAtOrigin() const;

  void align_to_scene(const SkRect &scene_bounds, const SkPoint &alignment,
                      float buff = 0.0f);

  void setScriptCode(const std::string &code, ScriptManager &scriptManager);
  const std::string &getScriptCode() const { return script_code; }

  const std::string &getName() const { return name; }
  Node *getParent() const { return parent; }

  const SkRect &getWorldBounds() const { return world_bounds; }
  const std::vector<std::shared_ptr<Node>> &getChildren() const {
    return children;
  }
  const SkMatrix &getWorldMatrix() const { return world_matrix; }

  // Getters for properties (accessing through the properties vector)
  SkPoint getLocalPosition() const {
    return getProperty<SkPoint>("Position").value;
  }
  float getLocalRotationDegrees() const {
    return getProperty<float>("Rotation").value;
  }
  SkPoint getLocalScale() const { return getProperty<SkPoint>("Scale").value; }

  chaiscript::Boxed_Value getChaiProperty(const std::string &name);
  void setChaiProperty(const std::string &name, chaiscript::Boxed_Value value);

  virtual void drawPropertiesUI() {
    for (const auto &prop : properties) {
      prop->drawUI();
    }
  }

protected:
  void markDirty();

  virtual void draw(SkCanvas *canvas) = 0;
  virtual bool isDrawable() const { return true; }

  SkMatrix local_matrix;
  SkMatrix world_matrix;
  SkRect local_bounds; // The untransformed bounding box of the node's shape
  SkRect world_bounds; // The final bounding box in world coordinates
  bool is_dirty = true;
  SkPoint position;
  float rotation;
  SkPoint scale_factor;

  Node *parent = nullptr;
  std::vector<std::shared_ptr<Node>> children;
  std::string name;

  std::string script_code; // New: Lua script code for this node

  std::vector<std::unique_ptr<PropertyBase>> properties;

  template <typename T>
  void addProperty(const std::string &label, const T &initial_value,
                   std::function<void(const T &)> setter = nullptr) {
    properties.push_back(
        std::make_unique<Property<T>>(label, this, initial_value, setter));
    if (setter) {
      setter(initial_value);
      printf("Node %s: addProperty for %s called setter with initial_value\n", name.c_str(), label.c_str());
    }
  }

  // Specialization for const char* to store as std::string
  void addProperty(const std::string &label, const char *initial_value,
                   std::function<void(const std::string &)> setter = nullptr) {
    properties.push_back(std::make_unique<Property<std::string>>(
        label, this, std::string(initial_value), setter));
  }

public:
  template <typename T>
  Property<T> &getProperty(const std::string &label) const {
    for (const auto &prop : properties) {
      if (prop->label == label) {
        return static_cast<Property<T> &>(*prop);
      }
    }
    // Handle error: property not found
    throw std::runtime_error("Property not found: " + label);
  }

  template <typename T>
  const T &getPropertyValue(const std::string &label) const {
    return getProperty<T>(label).value;
  }

protected:
  void recomputeLocalMatrix();
};

/**
 * @class Scene
 * @brief Manages the scenegraph, quadtree, and rendering pipeline.
 */
class Scene {
public:
  Scene(const SkRect &world_bounds, ScriptManager &scriptManager);
  ~Scene();

  std::shared_ptr<Node> getRoot() const { return root; }

  /**
   * @brief Renders the scene using the full update -> partition -> cull ->
   * render pipeline.
   */
  virtual void render(SkCanvas *surface);

  /**
   * @brief Updates the scene's state, including animations and logic.
   * @param dt The time delta since the last frame.
   */
  virtual void update(float dt, ScriptManager &scriptManager);

  float getSceneDuration() const { return scene_duration; }
  void setSceneDuration(float duration) { scene_duration = duration; }
  sk_sp<SkFontMgr> getFontManager() const { return fontMgr; }

  // New virtual method to get the animator
  Animator &getAnimator() { return *animator.get(); }

  // New virtual methods for animation time and duration
  virtual float getCurrentSceneAnimationTime() const;
  virtual float getTotalSceneAnimationDuration() const;

private:
  std::shared_ptr<Node> root;
  std::unique_ptr<Quadtree> quadtree;
  float scene_duration = 3.0f;
  ScriptManager &scriptManager;
  std::unique_ptr<Animator> animator;
  inline static sk_sp<SkFontMgr> fontMgr =
      SkFontMgr_New_Custom_Directory(FONT_DIR);
};

class Timeline {

public:
  Timeline() {};
  void add_scene(std::unique_ptr<Scene> scene);
  void next_scene();
  void previous_scene();
  Scene &get_current_scene();
  void update(float delta_time, ScriptManager &scriptManager);
  float get_total_time() const;
  float get_current_scene_time() const;
  size_t get_scene_count() const;
  const Scene &get_scene(size_t index) const;
  int get_current_scene_index() const;
  void resetCurrentTime();
  float get_total_duration() const;
  float get_current_timeline_time() const;
  void set_looping(bool loop);
  bool is_looping() const;
  void reset();
  void clear_scenes();

  void render(SkCanvas *canvas);

private:
  std::vector<std::unique_ptr<Scene>> scenes;
  int current_scene = 0;
  float current_time = 0.0f;
  float total_time = 0.0f;
  bool looping = true;
};
