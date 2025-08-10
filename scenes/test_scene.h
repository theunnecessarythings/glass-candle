#pragma once
#include "animation.h"
#include "include/core/SkColor.h"
#include "include/core/SkPaint.h"
#include "include/core/SkPoint.h"
#include "include/effects/SkGradientShader.h"
#include "nodes.h"
#include "scene.h"
#include "util.h"

class TestScene : public Scene {
public:
  TestScene(const SkRect &world_bounds, ScriptManager &scriptManager);
  void render(SkCanvas *canvas) override;
  void update(float dt, ScriptManager &scriptManager) override;
};

class TestScene2 : public Scene {
public:
  TestScene2(const SkRect &world_bounds, ScriptManager &scriptManager);
  void update(float dt, ScriptManager &scriptManager) override;
  void render(SkCanvas *canvas) override;
};

class TestScene3 : public Scene {
public:
  TestScene3(const SkRect &world_bounds, ScriptManager &scriptManager);
  void render(SkCanvas *canvas) override;
  void update(float dt, ScriptManager &scriptManager) override;
};

extern "C" void create_timeline(ScriptManager &script_manager,
                                Timeline &timeline);
