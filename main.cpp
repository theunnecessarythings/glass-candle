#include "app.h"
#include "include/script_manager.h"
#include <iostream>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

void main_loop_wrapper() { app.run(); }

int main(void) {
  app.init();

#ifdef __EMSCRIPTEN__
  emscripten_set_main_loop(main_loop_wrapper, 0, 1);
#else
  while (!glfwWindowShouldClose(app.state.window)) {
    app.run();
    if (glfwGetKey(app.state.window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
      break;
  }
  glfwTerminate();
#endif

  return 0;
}
