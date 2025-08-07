#include "script_manager.h"
#include "app.h"
#include "include/core/SkColor.h"
#include "include/core/SkPoint.h"
#include <chaiscript/utility/utility.hpp>

static void populate_chai_module(chaiscript::ModulePtr m) {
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
       {chaiscript::fun<void (Node::*)(const std::string &, chaiscript::Boxed_Value)>(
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

ScriptManager::ScriptManager() {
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

  base_module->add(chaiscript::fun(&fmodf), "fmod");

  env.add(base_module);
  base_state = env.get_state();
}

void ScriptManager::registerScript(const std::string &id,
                                   const std::string &script_code) {
  std::string sanitized_id = id;
  std::replace(sanitized_id.begin(), sanitized_id.end(), ' ',
               '_'); // Replace spaces with underscores

  std::string renamed_script_code = script_code;
  // Replace "def update(" with "def update_<sanitized_id>("
  size_t pos = renamed_script_code.find("def update(");
  if (pos != std::string::npos) {
    renamed_script_code.replace(pos, 11, "def update_" + sanitized_id + "(");
  }
  // Ensure the script ends with a newline
  if (!renamed_script_code.empty() && renamed_script_code.back() != '\n') {
    renamed_script_code += '\n';
  }
  scripts[id] = renamed_script_code;
  rebuildEnvironment();
}

void ScriptManager::rebuildEnvironment() {
  env.set_state(base_state);

  std::string full_script_code;
  for (const auto &pair : scripts) {
    full_script_code += pair.second + "\n";
  }

  try {
    env.eval(full_script_code);
    std::cout << "Environment rebuilt successfully with all scripts."
              << std::endl;
  } catch (const chaiscript::exception::eval_error &e) {
    std::cerr << "ChaiScript environment rebuild error: " << e.what()
              << std::endl;
  }
}

void ScriptManager::executeNodeScriptUpdate(const std::string &node_id,
                                            std::shared_ptr<Node> node,
                                            float dt) {
  std::string sanitized_node_id = node_id;
  std::replace(sanitized_node_id.begin(), sanitized_node_id.end(), ' ',
               '_'); // Replace spaces with underscores

  try {
    env.add(chaiscript::var(node), "node");
    std::string function_name = "update_" + sanitized_node_id;

    using UpdateFn = std::function<void(chaiscript::Boxed_Value &, double)>;
    UpdateFn updateFn = env.eval<UpdateFn>(function_name);

    chaiscript::Boxed_Value node_val = chaiscript::var(node);
    updateFn(node_val, dt);

  } catch (const chaiscript::exception::eval_error &e) {
    std::cerr << "ChaiScript execution error for node '" << node_id
              << "': " << e.pretty_print() << std::endl;
  } catch (const chaiscript::exception::dispatch_error &e) {
    std::cerr << "ChaiScript dispatch error for node '" << node_id
              << "': " << e.what() << std::endl;
  } catch (const std::exception &e) {
    std::cerr << "Standard exception for node '" << node_id << "': " << e.what()
              << std::endl;
  }
}
