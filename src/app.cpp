#include "app.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
static EM_BOOL on_resize(int, const EmscriptenUiEvent *, void *userData) {
  static_cast<App *>(userData)->resize_canvas();
  return EM_TRUE;
}
#endif

void App::resize_canvas() {
#ifdef __EMSCRIPTEN__
  double cssW, cssH;
  emscripten_get_element_css_size("body", &cssW, &cssH);

  emscripten_set_element_css_size("#canvas", (int)cssW, (int)cssH);

  double dpr = emscripten_get_device_pixel_ratio();
  int fbW = int(cssW * dpr);
  int fbH = int(cssH * dpr);
  emscripten_set_canvas_element_size("#canvas", fbW, fbH);

  glfwSetWindowSize(state.window, fbW, fbH);
#endif
}

void App::skia_init() {
  auto interface = GrGLMakeNativeInterface();
  state.gr_ctx = GrDirectContexts::MakeGL(interface);
  if (!state.gr_ctx) {
    std::cerr << "Error: Could not create Skia GrDirectContext." << std::endl;
  } else {
    std::cout << "Skia GrDirectContext created successfully." << std::endl;
  }
}

void App::create_skia_surface() {
  int fb_width, fb_height;
  glfwGetFramebufferSize(state.window, &fb_width, &fb_height);
  std::cout << "Framebuffer size: " << fb_width << "x" << fb_height
            << std::endl;

  GLint stencil = 0;
  glGetIntegerv(GL_STENCIL_BITS, &stencil);

  GLint samples = 0;
  glGetIntegerv(GL_SAMPLES, &samples);

  GrGLFramebufferInfo fbInfo;
  fbInfo.fFBOID = 0;
  fbInfo.fFormat = GL_RGBA8;

  auto backendRT = GrBackendRenderTargets::MakeGL(fb_width, fb_height, samples,
                                                  stencil, fbInfo);
  state.sk_surface = SkSurfaces::WrapBackendRenderTarget(
      state.gr_ctx.get(), backendRT, kBottomLeft_GrSurfaceOrigin,
      kRGBA_8888_SkColorType, nullptr, nullptr);
  if (!state.sk_surface) {
    std::cerr << "Error: Could not create Skia surface." << std::endl;
  } else {
    std::cout << "Skia surface created successfully." << std::endl;
  }
}

void App::imgui_init() {
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  (void)io;
  io.ConfigFlags |=
      ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
  io.ConfigFlags |=
      ImGuiConfigFlags_NavEnableGamepad; // Enable Gamepad Controls

  io.ConfigFlags |=
      ImGuiConfigFlags_NavEnableGamepad; // Enable Gamepad Controls

#ifdef __EMSCRIPTEN__
  float main_scale = 1.0f;
#else
  float main_scale =
      ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
#endif
  ImGui::StyleColorsDark();
  ImGuiStyle &style = ImGui::GetStyle();
  style.ScaleAllSizes(main_scale);
  style.FontScaleDpi = main_scale;

#ifdef __EMSCRIPTEN__
  const char *glsl_version = "#version 300 es";
#else
  const char *glsl_version = "#version 330";
#endif
  ImGui_ImplGlfw_InitForOpenGL(state.window, true);
  ImGui_ImplOpenGL3_Init(glsl_version);
}

void App::glfw_init() {
  if (!glfwInit()) {
    return;
  }
#ifdef __EMSCRIPTEN__
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
  glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
#else
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif
  glfwWindowHint(GLFW_STENCIL_BITS, 8);
  glfwWindowHint(GLFW_SAMPLES, 4);
  glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);

  state.window = glfwCreateWindow(800, 600, "GLFW + Skia", NULL, NULL);
  if (!state.window) {
    glfwTerminate();
    return;
  }
  glfwMakeContextCurrent(state.window);
  glfwSwapInterval(1); // Enable vsync

#ifndef __EMSCRIPTEN__
  if (glewInit() != GLEW_OK) {
    std::cerr << "Failed to initialize GLEW" << std::endl;
    return;
  }
#endif
}

void App::init() {
  glfw_init();
  skia_init();
  imgui_init();

  create_skia_surface();

#ifdef __EMSCRIPTEN__
  // call once at start-up
  resize_canvas();

  // keep it in sync with every window resize / orientation change
  emscripten_set_resize_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW,
                                 this,    /* userData */
                                 EM_TRUE, /* useCapture */
                                 on_resize);
#endif
}

void App::run() {
  if (glfwWindowShouldClose(state.window)) {
#ifdef __EMSCRIPTEN__
    emscripten_cancel_main_loop();
#endif
    return;
  }

  glfwPollEvents();

  int old_width = state.sk_surface ? state.sk_surface->width() : 0;
  int old_height = state.sk_surface ? state.sk_surface->height() : 0;
  int new_width, new_height;
  glfwGetFramebufferSize(state.window, &new_width, &new_height);
  if (old_width != new_width || old_height != new_height) {
    create_skia_surface();
  }

  if (!state.sk_surface) {
    glfwSwapBuffers(state.window);
    return;
  }

  SkCanvas *canvas = state.sk_surface->getCanvas();
  canvas->clear(SK_ColorRED);

  SkRRect rrect =
      SkRRect::MakeRectXY(SkRect::MakeLTRB(10, 20, 150, 220), 20, 20);
  SkPaint paint;
  paint.setColor(SK_ColorBLUE);
  paint.setAntiAlias(true);
  canvas->drawRRect(rrect, paint);

  float xscale, yscale;
  glfwGetWindowContentScale(state.window, &xscale, &yscale);

  double x, y;
  glfwGetCursorPos(state.window, &x, &y);
  paint.setColor(SK_ColorGREEN);
  canvas->drawCircle((float)x * xscale, (float)y * yscale, 25 * xscale, paint);

  state.gr_ctx->flush();
  state.gr_ctx->submit(GrSyncCpu::kYes);

  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();
  if (show_demo_window)
    ImGui::ShowDemoWindow(&show_demo_window);

  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

  glfwSwapBuffers(state.window);
}
