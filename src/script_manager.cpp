#include "script_manager.h"
#include "include/core/SkColor.h"
#include "include/core/SkPoint.h"
#include <chaiscript/utility/utility.hpp>

ScriptManager::ScriptManager() {
  chaiscript::ModulePtr m = chaiscript::ModulePtr(new chaiscript::Module());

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
       {chaiscript::fun(&Node::getChaiProperty), "get"},
       {chaiscript::fun(&Node::setChaiProperty), "set"}});

  chai.add(chaiscript::fun([](SkColor c) { return SkColorGetA(c); }),
           "SkColorGetA");
  chai.add(chaiscript::fun([](SkColor c) { return SkColorGetR(c); }),
           "SkColorGetR");
  chai.add(chaiscript::fun([](SkColor c) { return SkColorGetG(c); }),
           "SkColorGetG");
  chai.add(chaiscript::fun([](SkColor c) { return SkColorGetB(c); }),
           "SkColorGetB");

  chai.add(chaiscript::fun(&fmodf), "fmod");

  chai.add(m);
}

ScriptManager::~ScriptManager() {}

chaiscript::Boxed_Value ScriptManager::eval(const std::string &script) {
  try {
    chaiscript::Boxed_Value result = chai.eval(script);
    return result;
  } catch (const chaiscript::exception::eval_error &e) {
    std::cerr << "ChaiScript " << e.what() << std::endl;
    return chaiscript::Boxed_Value();
  }
}

void ScriptManager::exposeNode(std::shared_ptr<Node> node) {
  chai.add(chaiscript::var(node), "node");
}
