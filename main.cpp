#include "app.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

App app;

void main_loop_wrapper() { app.run(); }

int main(void) {
  app.init();

#ifdef __EMSCRIPTEN__
  emscripten_set_main_loop(main_loop_wrapper, 0, 1);
#else
  while (!glfwWindowShouldClose(app.state.window)) {
    app.run();
  }
  glfwTerminate();
#endif

  return 0;
}
