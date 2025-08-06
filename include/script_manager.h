#pragma once

#include "scene.h"
#include <chaiscript/chaiscript.hpp>

class ScriptManager {
public:
  ScriptManager();
  ~ScriptManager();

  void executeScript(const std::string &script);
  chaiscript::Boxed_Value eval(const std::string &script);
  void exposeNode(std::shared_ptr<Node> node);

private:
  chaiscript::ChaiScript chai;
};
