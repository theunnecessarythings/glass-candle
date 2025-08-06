#include "script_manager.h"
#include "include/core/SkPoint.h"
#include <chaiscript/utility/utility.hpp>

ScriptManager::ScriptManager() {
  chaiscript::ModulePtr m = chaiscript::ModulePtr(new chaiscript::Module());

  chaiscript::utility::add_class<SkPoint>(*m,
    "SkPoint",
    {},
    { {chaiscript::fun(&SkPoint::x), "x"},
      {chaiscript::fun(&SkPoint::y), "y"} }
  );

  chaiscript::utility::add_class<Node>(*m,
    "Node",
    {},
    { {chaiscript::fun(&Node::getName), "getName"},
      {chaiscript::fun(&Node::getLocalPosition), "getLocalPosition"},
      {chaiscript::fun<void (Node::*)(float, float)>(&Node::setPosition), "setPosition"},
      {chaiscript::fun(&Node::setScriptCode), "setScriptCode"},
      {chaiscript::fun([](Node& n) { return n.getProperty<std::string>("Script").value; }), "getScriptCode"} }
  );

  chai.add(m);
}

ScriptManager::~ScriptManager() {
}

void ScriptManager::executeScript(const std::string &script) {
  try {
    chai.eval(script);
  } catch (const chaiscript::exception::eval_error &e) {
    std::cerr << "ChaiScript Error: " << e.what() << std::endl;
  }
}

chaiscript::Boxed_Value ScriptManager::eval(const std::string &script) {
  try {
    return chai.eval(script);
  } catch (const chaiscript::exception::eval_error &e) {
    std::cerr << "ChaiScript Error: " << e.what() << std::endl;
    return chaiscript::Boxed_Value(); // Return an empty Boxed_Value on error
  }
}

void ScriptManager::exposeNode(std::shared_ptr<Node> node) {
  chai.add(chaiscript::var(node), "node");
}