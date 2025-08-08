#pragma once

#include "scene.h"
#include <atomic>
#include <chaiscript/chaiscript.hpp>
#include <chrono>
#include <map>
#include <memory>
#include <string>

class TextEditor;
void populate_chai_module(chaiscript::ModulePtr m);

class ScriptManager {
public:
  ScriptManager();

  void update();
  void setEditor(TextEditor *editor);

  // Registers or updates a script associated with an ID (e.g., node name)
  void registerScript(const std::string &id, const std::string &script_code);

  // Executes the update function for a specific node's script
  void executeNodeScriptUpdate(const std::string &node_id,
                               std::shared_ptr<Node> node, float dt);

private:
  TextEditor *editor = nullptr;
  std::unique_ptr<chaiscript::ChaiScript> env;
  chaiscript::ModulePtr base_module;
  chaiscript::ChaiScript::State default_state;
  std::map<std::string, std::string>
      scripts; // Stores RENAMED script codes by ID

  chaiscript::ModulePtr mathlib;
  chaiscript::ModulePtr stringmethods;

  // Rebuilds the entire ChaiScript environment from all stored scripts
  void rebuildEnvironment();

  std::atomic<bool> rebuild_requested{false};
  std::chrono::steady_clock::time_point last_script_change_time;
  const std::chrono::milliseconds debounce_duration{500};
};
