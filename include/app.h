#ifndef APP_H
#define APP_H

#ifndef __EMSCRIPTEN__
#include <GL/glew.h>
#endif

#include "GLFW/glfw3.h"
#include "imgui.h"

#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include "include/core/SkCanvas.h"
#include "include/core/SkColor.h"
#include "include/core/SkColorSpace.h"
#include "include/core/SkRRect.h"
#include "include/core/SkRect.h"
#include "include/core/SkSurface.h"
#include "include/gpu/ganesh/GrBackendSurface.h"
#include "include/gpu/ganesh/GrDirectContext.h"
#include "include/gpu/ganesh/SkSurfaceGanesh.h"
#include "include/gpu/ganesh/gl/GrGLBackendSurface.h"
#include "include/gpu/ganesh/gl/GrGLDirectContext.h"
#include "include/gpu/ganesh/gl/GrGLInterface.h"
#include "include/gpu/ganesh/gl/GrGLTypes.h"

#include <iostream>

#include "scene.h"

struct App {
  struct State {
    sk_sp<GrDirectContext> gr_ctx;
    sk_sp<SkSurface> sk_surface;
    GLFWwindow *window = nullptr;
  };

  State state;
  bool show_demo_window = true;
  Timeline timeline;

  App() {};

  void init();
  void create_skia_surface();
  void run();
  void resize_canvas();

  ~App() {
    if (state.sk_surface) {
      state.sk_surface.reset();
    }
    if (state.gr_ctx) {
      state.gr_ctx.reset();
    }
    if (state.window) {
      glfwDestroyWindow(state.window);
      glfwTerminate();
    }
  }

private:
  void skia_init();
  void glfw_init();
  void imgui_init();

  void skia_draw();
  void imgui_draw();

  void timeline_window();
  void scenegraph_window();

  void create_timeline();

  static void setup_style();
};

#endif // APP_H
