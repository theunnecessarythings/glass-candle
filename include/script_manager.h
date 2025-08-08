#pragma once

#include "scene.h"
#include <chaiscript/chaiscript.hpp>
#include <map>
#include <memory>
#include <string>

void populate_chai_module(chaiscript::ModulePtr m);

class ScriptManager {
public:
  ScriptManager();

  // Registers or updates a script associated with an ID (e.g., node name)
  void registerScript(const std::string &id, const std::string &script_code);

  // Executes the update function for a specific node's script
  void executeNodeScriptUpdate(const std::string &node_id,
                               std::shared_ptr<Node> node, float dt);

private:
  std::unique_ptr<chaiscript::ChaiScript> env;
  chaiscript::ModulePtr base_module;
  std::map<std::string, std::string>
      scripts; // Stores RENAMED script codes by ID

  chaiscript::ModulePtr mathlib;
  chaiscript::ModulePtr stringmethods;

  // Rebuilds the entire ChaiScript environment from all stored scripts
  void rebuildEnvironment();
};
