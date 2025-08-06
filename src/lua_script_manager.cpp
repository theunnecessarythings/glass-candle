#include "lua_script_manager.h"
#include "include/core/SkPoint.h"

LuaScriptManager::LuaScriptManager() {
  lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string);

  // Expose SkPoint
  lua.new_usertype<SkPoint>(
      "SkPoint", sol::factories(&SkPoint::Make), "x",
      sol::property([](SkPoint &p) { return p.x(); },
                    [](SkPoint &p, float val) { p.fX = val; }),
      "y",
      sol::property([](SkPoint &p) { return p.y(); },
                    [](SkPoint &p, float val) { p.fY = val; }),
      "set", sol::resolve<void(float, float)>(&SkPoint::set));

  // Expose NodePositionProxy
  lua.new_usertype<NodePositionProxy>(
      "NodePositionProxy", "x",
      sol::property(&NodePositionProxy::get_x, &NodePositionProxy::set_x), "y",
      sol::property(&NodePositionProxy::get_y, &NodePositionProxy::set_y));

  // Expose Node properties
  lua.new_usertype<Node>(
      "Node", "name", sol::readonly_property(&Node::getName), "position",
      sol::property(
          [](Node &n) {
            std::cout << "Getting position: (" << n.getLocalPosition().x()
                      << ", " << n.getLocalPosition().y() << "\n";
            return NodePositionProxy(&n);
          },
          [](Node &n, SkPoint p) {
            std::cout << "Setting position to (" << p.x() << ", " << p.y()
                      << ")\n";
            n.setPosition(p.x(), p.y());
          }),
      "rotation",
      sol::property(
          [](Node &n) { return n.getLocalRotationDegrees(); },
          [](Node &n, float r) { n.getProperty<float>("Rotation").value = r; }),
      "scale",
      sol::property([](Node &n) { return n.getLocalScale(); },
                    [](Node &n, SkPoint s) {
                      n.getProperty<SkPoint>("Scale").value = s;
                    }));
}

LuaScriptManager::~LuaScriptManager() {
  // sol2 manages Lua state, no explicit close needed
}

void LuaScriptManager::executeScript(const std::string &script) {
  std::cout << "Attempting to execute Lua script: " << script << std::endl;
  try {
    lua.script(script);
  } catch (std::runtime_error &e) {
    std::cerr << "Catching from execute script: " << e.what() << std::endl;
    return;
  }

  std::cout << "Lua script executed successfully." << std::endl;
}

void LuaScriptManager::exposeNode(std::shared_ptr<Node> node) {
  lua["node"] = node;
}

// NodePositionProxy implementations
float LuaScriptManager::NodePositionProxy::get_x() const {
  return node->getLocalPosition().x();
}

void LuaScriptManager::NodePositionProxy::set_x(float val) {
  node->setPosition(val, node->getLocalPosition().y());
}

float LuaScriptManager::NodePositionProxy::get_y() const {
  return node->getLocalPosition().y();
}

void LuaScriptManager::NodePositionProxy::set_y(float val) {
  node->setPosition(node->getLocalPosition().x(), val);
}
