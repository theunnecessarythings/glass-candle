#include "script_manager.h"
#include "TextEditor.h"
#include "app.h"
#include "chaiscript/extras/math.hpp"
#include "chaiscript/extras/string_methods.hpp"
#include "include/core/SkColor.h"
#include "include/core/SkPoint.h"
#include <chaiscript/utility/utility.hpp>

void populate_chai_module(chaiscript::ModulePtr m) {
  chaiscript::utility::add_class<SkPoint>(
      *m, "SkPoint",
      {chaiscript::fun([](float x, float y) { return SkPoint::Make(x, y); })},
      {{chaiscript::fun(&SkPoint::x), "x"},
       {chaiscript::fun(&SkPoint::y), "y"}});

  chaiscript::utility::add_class<SkColor>(
      *m, "SkColor", {chaiscript::fun([](int a, int r, int g, int b) {
        return SkColorSetARGB(a, r, g, b);
      })},
      {{chaiscript::fun([](SkColor c) { return SkColorGetA(c); }), "getA"},
       {chaiscript::fun([](SkColor c) { return SkColorGetR(c); }), "getR"},
       {chaiscript::fun([](SkColor c) { return SkColorGetG(c); }), "getG"},
       {chaiscript::fun([](SkColor c) { return SkColorGetB(c); }), "getB"}});

  chaiscript::utility::add_class<SkPaint>(
      *m, "SkPaint",
      {chaiscript::constructor<SkPaint()>(), chaiscript::fun([](SkColor c) {
         SkPaint p;
         p.setColor(c);
         return p;
       })},
      {{chaiscript::fun(&SkPaint::getColor), "color"},
       {chaiscript::fun<void (SkPaint::*)(SkColor)>(&SkPaint::setColor),
        "color="}});

  chaiscript::utility::add_class<Node>(
      *m, "Node", {},
      {{chaiscript::fun(&Node::getName), "getName"},
       {chaiscript::fun(&Node::getLocalPosition), "getLocalPosition"},
       {chaiscript::fun<void (Node::*)(float, float)>(&Node::setPosition),
        "setPosition"},
       {chaiscript::fun(&Node::setScriptCode), "setScriptCode"},
       {chaiscript::fun(
            [](Node &n) { return n.getProperty<std::string>("Script").value; }),
        "getScriptCode"},
       {chaiscript::fun<chaiscript::Boxed_Value (Node::*)(const std::string &)>(
            &Node::getChaiProperty),
        "get"},
       {chaiscript::fun<void (Node::*)(const std::string &,
                                       chaiscript::Boxed_Value)>(
            &Node::setChaiProperty),
        "set"},
       {chaiscript::fun<void (Node::*)(float, float)>(&Node::translate),
        "translate"},
       {chaiscript::fun<void (Node::*)(float, float, float)>(&Node::rotate),
        "rotate"},
       {chaiscript::fun<void (Node::*)(float, float, float, float)>(
            &Node::scale),
        "scale"}});
}

ScriptManager::ScriptManager()
    : env(new chaiscript::ChaiScript()),
      mathlib(chaiscript::extras::math::bootstrap()),
      stringmethods(chaiscript::extras::string_methods::bootstrap()) {
  base_module = chaiscript::ModulePtr(new chaiscript::Module());
  populate_chai_module(base_module);

  base_module->add(chaiscript::fun([](SkColor c) { return SkColorGetA(c); }),
                   "SkColorGetA");
  base_module->add(chaiscript::fun([](SkColor c) { return SkColorGetR(c); }),
                   "SkColorGetR");
  base_module->add(chaiscript::fun([](SkColor c) { return SkColorGetG(c); }),
                   "SkColorGetG");
  base_module->add(chaiscript::fun([](SkColor c) { return SkColorGetB(c); }),
                   "SkColorGetB");

  env->add(mathlib);
  env->add(stringmethods);
  env->add(base_module);
  default_state = env->get_state();
}

void ScriptManager::setEditor(TextEditor *editor) { this->editor = editor; }

void ScriptManager::update() {
  if (rebuild_requested &&
      std::chrono::steady_clock::now() - last_script_change_time >
          debounce_duration) {
    rebuildEnvironment();
    rebuild_requested = false;
  }
}

void ScriptManager::registerScript(const std::string &id,
                                   const std::string &script_code) {
  std::string sanitized_id = id;
  std::replace(sanitized_id.begin(), sanitized_id.end(), ' ', '_');
  std::string renamed_script_code =
      "class Script_" + sanitized_id + " {\n" + script_code +
      "\n}"
      "var script_instance_" +
      sanitized_id + " = Script_" + sanitized_id + "();\n";
  size_t pos = renamed_script_code.find("def init(");
  if (pos != std::string::npos) {
    renamed_script_code.replace(pos, 9, "def Script_" + sanitized_id + "(");
  }
  if (!renamed_script_code.empty() && renamed_script_code.back() != '\n') {
    renamed_script_code += '\n';
  }
  scripts[id] = renamed_script_code;
  rebuild_requested = true;
  last_script_change_time = std::chrono::steady_clock::now();
}

void ScriptManager::rebuildEnvironment() {
  env->set_state(default_state);
  env->set_locals({});

  std::string full_script_code;
  for (const auto &pair : scripts) {
    full_script_code += pair.second + "\n";
  }

  std::cout << "Rebuilding ChaiScript environment with " << std::endl
            << full_script_code << std::endl;

  if (!this->editor) {
    return;
  }
  try {
    this->editor->ClearErrorMarkers();
    env->eval(full_script_code);
    std::cout << "Environment rebuilt successfully with all scripts."
              << std::endl;
  } catch (const chaiscript::exception::eval_error &e) {
    auto pos = e.start_position;
    this->editor->AddErrorMarker(pos.line, e.reason);
  }
}

void ScriptManager::executeNodeScriptUpdate(const std::string &node_id,
                                            std::shared_ptr<Node> node,
                                            float dt) {
  std::string sanitized_node_id = node_id;
  std::replace(sanitized_node_id.begin(), sanitized_node_id.end(), ' ', '_');
  this->editor->ClearErrorMarkers();
  try {
    env->add(chaiscript::var(node), "node");
    std::string script_call = "script_instance_" + sanitized_node_id +
                              ".update(node, " + std::to_string(dt) + ")";
    env->eval(script_call);

  } catch (const chaiscript::exception::eval_error &e) {
    auto line = e.start_position.line;
    if (line == 0)
      line = 1;
    this->editor->AddErrorMarker(line, e.reason);
    std::cerr << "ChaiScript eval error for node '" << node_id
              << "': " << e.reason << std::endl;
  } catch (const chaiscript::exception::dispatch_error &e) {
    // std::cerr << "ChaiScript dispatch error for node '" << node_id
    //           << "': " << e.what() << std::endl;
  } catch (const std::exception &e) {
    // std::cerr << "Standard exception for node '" << node_id << "': " <<
    // e.what()
    //           << std::endl;
  }
}
