#include "app.h"
#include "animation.h"
#include "imgui.h"
#include "nodes.h"

#include "imgui_node_editor.h"

#include "test_scene.h"

#define FONT_AWESOME_ICON_FOLDER "\uf07b"
#define FONT_AWESOME_ICON_SAVE "\uf0c7"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>
static EM_BOOL on_resize(int, const EmscriptenUiEvent *, void *userData) {
  static_cast<App *>(userData)->resize_canvas();
  return EM_TRUE;
}
#endif

App::App() {}

App::~App() {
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
  if (node_editor_context) {
    ed::DestroyEditor(node_editor_context);
  }
}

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
      ImGuiConfigFlags_NavEnableGamepad;            // Enable Gamepad Controls
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable; // Enable Docking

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
  setup_style();

  editor = std::make_unique<TextEditor>();
  script_manager.setEditor(editor.get());
  editor->SetLanguageDefinition(TextEditor::LanguageDefinitionId::Cpp);
  ed::Config config;
  config.SettingsFile = "Simple.json";
  node_editor_context = ed::CreateEditor(&config);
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

void App::create_timeline() {
  auto scene = std::make_unique<TestScene2>(SkRect::MakeLTRB(0, 0, 800, 600),
                                            script_manager);
  auto scene2 = std::make_unique<TestScene>(SkRect::MakeLTRB(0, 0, 800, 600),
                                            script_manager);
  auto scene3 = std::make_unique<TestScene3>(SkRect::MakeLTRB(0, 0, 800, 600),
                                             script_manager);
  timeline.add_scene(std::move(scene));
  timeline.add_scene(std::move(scene2));
  // timeline.add_scene(std::move(scene3));
}

void App::init() {
  glfw_init();
  skia_init();
  imgui_init();

  create_skia_surface();

  create_timeline();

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

  static double last_time = 0.0;
  double current_time = glfwGetTime();
  float delta_time = static_cast<float>(current_time - last_time);
  last_time = current_time;

  script_manager.update();
  timeline.update(delta_time, script_manager);
  skia_draw();
  imgui_draw();

  glfwSwapBuffers(state.window);
}

void App::skia_draw() {
  SkCanvas *canvas = state.sk_surface->getCanvas();
  canvas->clear(SkColorSetARGB(255, 22, 22, 22));

  timeline.render(canvas);

  state.gr_ctx->flush();
  state.gr_ctx->submit(GrSyncCpu::kYes);
}

void set_docking() {
  // 1) Get the main viewport
  ImGuiViewport *viewport = ImGui::GetMainViewport();

  // 2) Set next window to fill it
  ImGui::SetNextWindowPos(viewport->WorkPos);
  ImGui::SetNextWindowSize(viewport->WorkSize);
  ImGui::SetNextWindowViewport(viewport->ID);
  ImGui::SetNextWindowBgAlpha(0.0f);

  // 3) Window flags to make it background-only
  ImGuiWindowFlags host_flags =
      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
      ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
      ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

  ImGui::Begin("###DockSpaceHost", nullptr, host_flags);
  ImGui::PopStyleVar(2);

  // 4) DockSpace() itself
  ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
  ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f),
                   ImGuiDockNodeFlags_PassthruCentralNode);

  ImGui::End();
}

void App::node_editor_window() {
  ed::SetCurrentEditor(node_editor_context);
  ed::Begin("My Editor", ImVec2(0.0, 0.0f));
  int uniqueId = 1;
  // Start drawing nodes.
  ed::BeginNode(uniqueId++);
  ImGui::Text("Node A");
  ed::BeginPin(uniqueId++, ed::PinKind::Input);
  ImGui::Text("-> In");
  ed::EndPin();
  ImGui::SameLine();
  ed::BeginPin(uniqueId++, ed::PinKind::Output);
  ImGui::Text("Out ->");
  ed::EndPin();
  ed::EndNode();
  ed::End();
  ed::SetCurrentEditor(nullptr);
}

void App::timeline_window() {
  float timeline_height = 30.0f; // Height of the timeline track
  ImGui::SetNextWindowContentSize(ImVec2(0.0f, timeline_height));
  ImGui::Begin("Timeline");

  // Animation Controls
  if (timeline.get_scene_count() > 0) {
    auto &current_scene = timeline.get_current_scene();
    Animator *animator = current_scene.getAnimator();
    if (animator) {
      if (ImGui::Button("Play")) {
        animator->play();
      }
      ImGui::SameLine();
      if (ImGui::Button("Stop")) {
        animator->stop();
      }
      ImGui::SameLine();
      if (ImGui::Button("Reset")) {
        timeline.reset();
      }
      ImGui::SameLine();
      bool looping = timeline.is_looping();
      if (ImGui::Checkbox("Loop", &looping)) {
        timeline.set_looping(looping);
      }
    }
  }

  ImGui::SameLine();
  float current_timeline_time = timeline.get_current_timeline_time();
  float total_timeline_duration = timeline.get_total_duration();

  ImGui::Text("Total Time: %.2f", total_timeline_duration);
  ImGui::SameLine();
  ImGui::Text("Current Time: %.2f", current_timeline_time);

  ImVec2 canvas_pos = ImGui::GetCursorScreenPos();
  ImVec2 canvas_size = ImGui::GetContentRegionAvail();
  if (canvas_size.x < 50.0f)
    canvas_size.x = 50.0f;
  if (canvas_size.y < timeline_height)
    canvas_size.y = timeline_height;

  ImGuiIO &io = ImGui::GetIO();
  ImDrawList *draw_list = ImGui::GetWindowDrawList();

  // Draw background
  draw_list->AddRectFilled(
      canvas_pos,
      ImVec2(canvas_pos.x + canvas_size.x, canvas_pos.y + timeline_height),
      IM_COL32(50, 50, 50, 255));

  float current_x = canvas_pos.x;
  float scale_factor = 50.0f; // Pixels per second

  for (size_t i = 0; i < timeline.get_scene_count(); ++i) {
    const auto &scene = timeline.get_scene(i);
    float scene_width =
        scene.getTotalSceneAnimationDuration() * scale_factor; // Use new method
    ImVec2 scene_start = ImVec2(current_x, canvas_pos.y);
    ImVec2 scene_end =
        ImVec2(current_x + scene_width, canvas_pos.y + timeline_height);

    // Draw scene block
    ImU32 scene_color = (i == timeline.get_current_scene_index())
                            ? IM_COL32(100, 100, 200, 255)
                            : IM_COL32(80, 80, 150, 255);
    draw_list->AddRectFilled(scene_start, scene_end, scene_color);
    draw_list->AddRect(scene_start, scene_end,
                       IM_COL32(200, 200, 200, 255)); // Border

    // Draw scene name
    draw_list->AddText(ImVec2(current_x + 5, canvas_pos.y + 5),
                       IM_COL32(255, 255, 255, 255), "Scene 1");

    current_x += scene_width;
  }

  // Draw current time indicator
  float time_indicator_x =
      canvas_pos.x +
      current_timeline_time * scale_factor; // Use current_timeline_time
  draw_list->AddLine(ImVec2(time_indicator_x, canvas_pos.y),
                     ImVec2(time_indicator_x, canvas_pos.y + timeline_height),
                     IM_COL32(255, 255, 0, 255), 2.0f);

  ImGui::End();
}

bool PropertyEditor::EditFloat(const char *label, float *v, float v_speed,
                               float v_min, float v_max, const char *format,
                               ImGuiSliderFlags flags) {
  return ImGui::DragFloat(label, v, v_speed, v_min, v_max, format, flags);
}

bool PropertyEditor::EditFloat2(const char *label, float v[2], float v_speed,
                                float v_min, float v_max, const char *format,
                                ImGuiSliderFlags flags) {
  return ImGui::DragFloat2(label, v, v_speed, v_min, v_max, format, flags);
}

bool PropertyEditor::EditInt(const char *label, int *v, float v_speed,
                             int v_min, int v_max, const char *format,
                             ImGuiSliderFlags flags) {
  return ImGui::DragInt(label, v, v_speed, v_min, v_max, format, flags);
}

bool PropertyEditor::EditText(const char *label, char *buf, size_t buf_size,
                              ImGuiInputTextFlags flags) {
  return ImGui::InputText(label, buf, buf_size, flags);
}

bool PropertyEditor::EditColor(const char *label, SkColor *color) {
  float c[4] = {SkColorGetR(*color) / 255.f, SkColorGetG(*color) / 255.f,
                SkColorGetB(*color) / 255.f, SkColorGetA(*color) / 255.f};
  bool changed = ImGui::ColorEdit4(label, c);
  if (changed) {
    *color = SkColorSetARGB(
        static_cast<U8CPU>(c[3] * 255), static_cast<U8CPU>(c[0] * 255),
        static_cast<U8CPU>(c[1] * 255), static_cast<U8CPU>(c[2] * 255));
  }
  return changed;
}

void PropertyEditor::drawPaintPropertiesUI(SkPaint &paint) {
  ImGui::Text("Paint Properties");
  ImGui::Indent();

  // Color
  SkColor color = paint.getColor();
  if (PropertyEditor::EditColor("Color", &color)) {
    paint.setColor(color);
  }

  // Style
  int style = paint.getStyle();
  if (ImGui::Combo("Style", &style, "Fill\0Stroke\0Fill and Stroke\0\0")) {
    paint.setStyle(static_cast<SkPaint::Style>(style));
  }

  // Stroke Width (if style is stroke or fill and stroke)
  if (paint.getStyle() == SkPaint::kStroke_Style ||
      paint.getStyle() == SkPaint::kStrokeAndFill_Style) {
    float stroke_width = paint.getStrokeWidth();
    if (PropertyEditor::EditFloat("Stroke Width", &stroke_width, 0.1f, 0.0f,
                                  100.0f)) {
      paint.setStrokeWidth(stroke_width);
    }
  }

  // Anti-alias
  bool anti_alias = paint.isAntiAlias();
  if (ImGui::Checkbox("Anti-Alias", &anti_alias)) {
    paint.setAntiAlias(anti_alias);
  }

  ImGui::Unindent();
}

void App::draw_node_recursive(std::shared_ptr<Node> node, int node_id) {
  ImGui::PushID(node_id);
  ImGuiTreeNodeFlags node_flags =
      ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick |
      ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_DefaultOpen;

  if (node->getChildren().empty()) {
    node_flags |= ImGuiTreeNodeFlags_Leaf;
  }
  bool is_selected = (selected_node == node);
  if (is_selected) {
    node_flags |= ImGuiTreeNodeFlags_Selected;
  }

  bool node_open = ImGui::TreeNodeEx((void *)(intptr_t)node_id, node_flags,
                                     "%s", node->getName().c_str());
  ImGui::PopID();

  if (ImGui::IsItemClicked()) {
    selected_node = node;
  }

  // Context menu for nodes
  if (ImGui::BeginPopupContextItem()) {
    if (ImGui::BeginMenu("Add Node")) {
      if (ImGui::MenuItem("CircleNode")) {
        node->addChild(std::make_shared<CircleNode>(
            "New Circle", SkPoint::Make(0, 0), 50.0f, SkPaint()));
      }
      if (ImGui::MenuItem("RectangleNode")) {
        node->addChild(std::make_shared<RectangleNode>(
            "New Rectangle", SkRect::MakeXYWH(0, 0, 100, 100), SkPaint()));
      }
      if (ImGui::MenuItem("TextNode")) {
        node->addChild(std::make_shared<TextNode>("New Text", "Hello", SkFont(),
                                                  SkPaint()));
      }
      if (ImGui::MenuItem("GridNode")) {
        node->addChild(std::make_shared<GridNode>(
            "New Grid", SkRect::MakeXYWH(0, 0, 200, 200), 20.0f, SkPaint()));
      }
      ImGui::EndMenu();
    }
    if (node->getParent() && ImGui::MenuItem("Delete Node")) {
      node->getParent()->removeChild(node);
      if (selected_node == node) {
        selected_node = nullptr; // Deselect if deleted
      }
    }
    ImGui::EndPopup();
  }

  if (node_open) {
    ImGui::Indent(8);
    int child_id = 0;
    for (const auto &child : node->getChildren()) {
      draw_node_recursive(child, child_id++);
    }
    ImGui::Unindent(8);
    ImGui::TreePop();
  }
}

void App::scenegraph_window() {
  ImGui::Begin("Scene Graph");
  if (timeline.get_scene_count() > 0) {
    std::shared_ptr<Node> root_node = timeline.get_current_scene().getRoot();
    if (root_node) {
      draw_node_recursive(root_node, 0);
    } else {
      ImGui::Text("No root node found for the current scene.");
    }
  } else {
    ImGui::Text("No scenes in the timeline.");
  }
  ImGui::End();
}

void App::properties_window() {
  ImGui::Begin("Properties");
  if (selected_node) {
    ImGui::Text("Selected Node: %s", selected_node->getName().c_str());
    selected_node->drawPropertiesUI();
  } else {
    ImGui::Text("No node selected.");
  }
  ImGui::End();
}

void App::script_editor_window() {
  if (selected_node) {
    ImGui::Begin("Script Editor");
    // Load Button
    if (ImGui::Button(FONT_AWESOME_ICON_FOLDER
                      " Load Script")) { // Placeholder for icon
      IGFD::FileDialogConfig config;
      config.path = ".";
      ImGuiFileDialog::Instance()->OpenDialog("ChooseFileDlgKey", "Choose File",
                                              ".chai", config);
    }
    // Set initial size for the file dialog
    if (ImGuiFileDialog::Instance()->Display("ChooseFileDlgKey",
                                             ImGuiWindowFlags_NoCollapse,
                                             ImVec2(800, 600))) {
      if (ImGuiFileDialog::Instance()->IsOk()) { // action if OK
        std::string filePathName =
            ImGuiFileDialog::Instance()->GetFilePathName();
        std::string filePath = ImGuiFileDialog::Instance()->GetCurrentPath();
        std::ifstream file(filePathName);
        if (file) {
          std::string content((std::istreambuf_iterator<char>(file)),
                              std::istreambuf_iterator<char>());
          editor->SetText(content);
          selected_node->setScriptCode(content, script_manager);
        } else {
          std::cerr << "Error: Could not open file " << filePathName
                    << std::endl;
        }
      }
      ImGuiFileDialog::Instance()->Close();
    }

    ImGui::SameLine();
    // Save Button
    if (ImGui::Button(FONT_AWESOME_ICON_SAVE
                      " Save Script")) { // Placeholder for icon
      IGFD::FileDialogConfig config;
      config.path = ".";
      ImGuiFileDialog::Instance()->OpenDialog("SaveFileDlgKey", "Save File",
                                              ".chai", config);
    }
    // Set initial size for the file dialog
    if (ImGuiFileDialog::Instance()->Display(
            "SaveFileDlgKey", ImGuiWindowFlags_NoCollapse, ImVec2(800, 600))) {
      if (ImGuiFileDialog::Instance()->IsOk()) { // action if OK
        std::string filePathName =
            ImGuiFileDialog::Instance()->GetFilePathName();
        std::ofstream file(filePathName);
        if (file) {
          file << editor->GetText();
          file.close();
          selected_node->setScriptCode(editor->GetText(), script_manager);
        } else {
          std::cerr << "Error: Could not save file " << filePathName
                    << std::endl;
        }
      }
      ImGuiFileDialog::Instance()->Close();
    }

    editor->Render("Script Editor");
    if (ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows) &&
        !ImGui::IsAnyItemActive() && !ImGui::IsMouseClicked(0)) {
      ImGui::SetKeyboardFocusHere(-1);
    }
    if (selected_node != previous_selected_node) {
      editor->SetText(selected_node->getScriptCode());
      previous_selected_node = selected_node;
    }
    if (editor->IsTextChanged()) {
      selected_node->setScriptCode(editor->GetText(), script_manager);
      editor->ClearTextChangedFlag();
    }
    ImGui::End();
  } else {
    if (previous_selected_node) {
      editor->SetText(""); // Clear editor if no node is selected
      previous_selected_node = nullptr;
    }
  }
}

void App::imgui_draw() {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();

  set_docking();

  timeline_window();
  scenegraph_window();
  properties_window();
  script_editor_window();
  // node_editor_window();

  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void App::setup_style() {

  const char *ini_data = R"(
[Window][###DockSpaceHost]
Pos=0,0
Size=957,1008
Collapsed=0

[Window][Debug##Default]
Pos=60,60
Size=400,400
Collapsed=0

[Window][Timeline]
Pos=6,908
Size=589,94
Collapsed=0
DockId=0x00000002,0

[Window][Scene Graph]
Pos=597,6
Size=354,358
Collapsed=0
DockId=0x00000005,0

[Window][Properties]
Pos=597,366
Size=354,636
Collapsed=0
DockId=0x00000006,0

[Window][Script Editor]
Pos=597,366
Size=354,636
Collapsed=0
DockId=0x00000006,1

[Docking][Data]
DockSpace     ID=0x810865DE Window=0xCCA0B85B Pos=6,6 Size=945,996 Split=X
  DockNode    ID=0x00000003 Parent=0x810865DE SizeRef=589,996 Split=Y
    DockNode  ID=0x00000001 Parent=0x00000003 SizeRef=945,900 CentralNode=1 Selected=0xE89E0DC0
    DockNode  ID=0x00000002 Parent=0x00000003 SizeRef=945,94 Selected=0x4F89F0DC
  DockNode    ID=0x00000004 Parent=0x810865DE SizeRef=354,996 Split=Y Selected=0xC60D965A
    DockNode  ID=0x00000005 Parent=0x00000004 SizeRef=253,358 Selected=0xC60D965A
    DockNode  ID=0x00000006 Parent=0x00000004 SizeRef=253,636 Selected=0xE89E0DC0
  )";

  ImGui::LoadIniSettingsFromMemory(ini_data, strlen(ini_data));

  ImGuiStyle &style = ImGui::GetStyle();
  ImGuiIO &io = ImGui::GetIO();
#ifdef __EMSCRIPTEN__
  auto font_path = "/assets/fonts/UbuntuMono-R.ttf";
#else
  auto font_path = "fonts/UbuntuMono-R.ttf";
#endif
  // Load default font
  io.FontDefault = io.Fonts->AddFontFromFileTTF(font_path, 18.0f);
  if (!io.FontDefault) {
    std::cerr << "Error: Could not load font file: " << font_path << std::endl;
    exit(1);
  }

  // Merge Font Awesome into the default font
  static const ImWchar icons_ranges[] = {0xf000, 0xf5ff,
                                         0}; // Range for Font Awesome 5 Free
  ImFontConfig icons_config;
  icons_config.MergeMode = true;
  icons_config.PixelSnapH = true;
#ifdef __EMSCRIPTEN__
  io.Fonts->AddFontFromFileTTF("/assets/fonts/fontawesome/fa-solid-900.ttf",
                               18.0f, &icons_config, icons_ranges);
#else
  io.Fonts->AddFontFromFileTTF("fonts/fontawesome/fa-solid-900.ttf", 18.0f,
                               &icons_config, icons_ranges);
#endif

  style.Alpha = 1.0f;
  style.DisabledAlpha = 1.0f;
  style.WindowPadding = ImVec2(6.0f, 6.0f);
  style.WindowRounding = 3.0f;
  style.WindowBorderSize = 1.0f;
  style.WindowMinSize = ImVec2(20.0f, 20.0f);
  style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
  style.WindowMenuButtonPosition = ImGuiDir_Right;
  style.ChildRounding = 3.0f;
  style.ChildBorderSize = 1.0f;
  style.PopupRounding = 3.0f;
  style.PopupBorderSize = 1.0f;
  style.FramePadding = ImVec2(5.0f, 5.0f);
  style.FrameRounding = 3.0f;
  style.FrameBorderSize = 0.0f;
  style.ItemSpacing = ImVec2(8.0f, 8.0f);
  style.ItemInnerSpacing = ImVec2(7.0f, 2.0f);
  style.CellPadding = ImVec2(12.0f, 9.0f);
  style.IndentSpacing = 0.0f;
  style.ColumnsMinSpacing = 5.0f;
  style.ScrollbarSize = 12.0f;
  style.ScrollbarRounding = 16.0f;
  style.GrabMinSize = 10.0f;
  style.GrabRounding = 2.0f;
  style.TabRounding = 3.0f;
  style.TabBorderSize = 1.0f;
  style.ColorButtonPosition = ImGuiDir_Right;
  style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
  style.SelectableTextAlign = ImVec2(0.0f, 0.0f);

  style.Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
  style.Colors[ImGuiCol_TextDisabled] = ImVec4(
      0.2745098173618317f, 0.3176470696926117f, 0.4509803950786591f, 1.0f);
  style.Colors[ImGuiCol_WindowBg] = ImVec4(
      0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
  style.Colors[ImGuiCol_ChildBg] = ImVec4(
      0.09411764889955521f, 0.1019607856869698f, 0.1176470592617989f, 1.0f);
  style.Colors[ImGuiCol_PopupBg] = ImVec4(
      0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
  style.Colors[ImGuiCol_Border] = ImVec4(
      0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
  style.Colors[ImGuiCol_BorderShadow] = ImVec4(
      0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
  style.Colors[ImGuiCol_FrameBg] = ImVec4(
      0.1137254908680916f, 0.125490203499794f, 0.1529411822557449f, 1.0f);
  style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(
      0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
  style.Colors[ImGuiCol_FrameBgActive] = ImVec4(
      0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
  style.Colors[ImGuiCol_TitleBg] = ImVec4(
      0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
  style.Colors[ImGuiCol_TitleBgActive] = ImVec4(
      0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
  style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(
      0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
  style.Colors[ImGuiCol_MenuBarBg] = ImVec4(
      0.09803921729326248f, 0.105882354080677f, 0.1215686276555061f, 1.0f);
  style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(
      0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
  style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(
      0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
  style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(
      0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
  style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(
      0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
  style.Colors[ImGuiCol_CheckMark] =
      ImVec4(0.9725490212440491f, 1.0f, 0.4980392158031464f, 1.0f);
  style.Colors[ImGuiCol_SliderGrab] =
      ImVec4(0.9725490212440491f, 1.0f, 0.4980392158031464f, 1.0f);
  style.Colors[ImGuiCol_SliderGrabActive] =
      ImVec4(1.0f, 0.7960784435272217f, 0.4980392158031464f, 1.0f);
  style.Colors[ImGuiCol_Button] = ImVec4(
      0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
  style.Colors[ImGuiCol_ButtonHovered] = ImVec4(
      0.1803921610116959f, 0.1882352977991104f, 0.196078434586525f, 1.0f);
  style.Colors[ImGuiCol_ButtonActive] = ImVec4(
      0.1529411822557449f, 0.1529411822557449f, 0.1529411822557449f, 1.0f);
  style.Colors[ImGuiCol_Header] = ImVec4(
      0.1411764770746231f, 0.1647058874368668f, 0.2078431397676468f, 1.0f);
  style.Colors[ImGuiCol_HeaderHovered] =
      ImVec4(0.105882354080677f, 0.105882354080677f, 0.105882354080677f, 1.0f);
  style.Colors[ImGuiCol_HeaderActive] = ImVec4(
      0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
  style.Colors[ImGuiCol_Separator] = ImVec4(
      0.1294117718935013f, 0.1490196138620377f, 0.1921568661928177f, 1.0f);
  style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(
      0.1568627506494522f, 0.1843137294054031f, 0.250980406999588f, 1.0f);
  style.Colors[ImGuiCol_SeparatorActive] = ImVec4(
      0.1568627506494522f, 0.1843137294054031f, 0.250980406999588f, 1.0f);
  style.Colors[ImGuiCol_ResizeGrip] = ImVec4(
      0.1450980454683304f, 0.1450980454683304f, 0.1450980454683304f, 1.0f);
  style.Colors[ImGuiCol_ResizeGripHovered] =
      ImVec4(0.9725490212440491f, 1.0f, 0.4980392158031464f, 1.0f);
  style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
  style.Colors[ImGuiCol_Tab] = ImVec4(0.0784313753247261f, 0.08627451211214066f,
                                      0.1019607856869698f, 1.0f);
  style.Colors[ImGuiCol_TabHovered] = ImVec4(
      0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
  style.Colors[ImGuiCol_TabActive] = ImVec4(
      0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
  style.Colors[ImGuiCol_TabUnfocused] = ImVec4(
      0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
  style.Colors[ImGuiCol_TabUnfocusedActive] =
      ImVec4(0.125490203499794f, 0.2745098173618317f, 0.572549045085907f, 1.0f);
  style.Colors[ImGuiCol_PlotLines] = ImVec4(
      0.5215686559677124f, 0.6000000238418579f, 0.7019608020782471f, 1.0f);
  style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(
      0.03921568766236305f, 0.9803921580314636f, 0.9803921580314636f, 1.0f);
  style.Colors[ImGuiCol_PlotHistogram] = ImVec4(
      0.8823529481887817f, 0.7960784435272217f, 0.5607843399047852f, 1.0f);
  style.Colors[ImGuiCol_PlotHistogramHovered] =
      ImVec4(0.95686274766922f, 0.95686274766922f, 0.95686274766922f, 1.0f);
  style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(
      0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
  style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(
      0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
  style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
  style.Colors[ImGuiCol_TableRowBg] = ImVec4(
      0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
  style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(
      0.09803921729326248f, 0.105882354080677f, 0.1215686276555061f, 1.0f);
  style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(
      0.9372549057006836f, 0.9372549057006836f, 0.9372549057006836f, 1.0f);
  style.Colors[ImGuiCol_DragDropTarget] =
      ImVec4(0.4980392158031464f, 0.5137255191802979f, 1.0f, 1.0f);
  style.Colors[ImGuiCol_NavHighlight] =
      ImVec4(0.2666666805744171f, 0.2901960909366608f, 1.0f, 1.0f);
  style.Colors[ImGuiCol_NavWindowingHighlight] =
      ImVec4(0.4980392158031464f, 0.5137255191802979f, 1.0f, 1.0f);
  style.Colors[ImGuiCol_NavWindowingDimBg] =
      ImVec4(0.196078434586525f, 0.1764705926179886f, 0.5450980663299561f,
             0.501960813999176f);
  style.Colors[ImGuiCol_ModalWindowDimBg] =
      ImVec4(0.196078434586525f, 0.1764705926179886f, 0.5450980663299561f,
             0.501960813999176f);
}
