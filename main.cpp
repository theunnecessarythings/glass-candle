#include "app.h"
#include "include/script_manager.h"
#include <iostream>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

App app;
ScriptManager scriptManager;

void main_loop_wrapper() {
  app.run(scriptManager);
}

int main(void) {
  app.init();

#ifdef __EMSCRIPTEN__
  emscripten_set_main_loop(main_loop_wrapper, 0, 1);
#else
  while (!glfwWindowShouldClose(app.state.window)) {
    app.run(scriptManager);
  }
  glfwTerminate();
#endif

  return 0;
}