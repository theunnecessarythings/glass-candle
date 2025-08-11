#include "util.h"
#include "script_manager.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace easing {

float linear(float t) { return t; }

float easeInSine(float t) { return 1 - cos((t * M_PI) / 2); }
float easeOutSine(float t) { return sin((t * M_PI) / 2); }
float easeInOutSine(float t) { return -(cos(M_PI * t) - 1) / 2; }

float easeInQuad(float t) { return t * t; }
float easeOutQuad(float t) { return 1 - (1 - t) * (1 - t); }
float easeInOutQuad(float t) {
  return t < 0.5 ? 2 * t * t : 1 - pow(-2 * t + 2, 2) / 2;
}

float easeInCubic(float t) { return t * t * t; }
float easeOutCubic(float t) { return 1 - pow(1 - t, 3); }
float easeInOutCubic(float t) {
  return t < 0.5 ? 4 * t * t * t : 1 - pow(-2 * t + 2, 3) / 2;
}

float easeInQuart(float t) { return t * t * t * t; }
float easeOutQuart(float t) { return 1 - pow(1 - t, 4); }
float easeInOutQuart(float t) {
  return t < 0.5 ? 8 * t * t * t * t : 1 - pow(-2 * t + 2, 4) / 2;
}

float easeInQuint(float t) { return t * t * t * t * t; }
float easeOutQuint(float t) { return 1 - pow(1 - t, 5); }
float easeInOutQuint(float t) {
  return t < 0.5 ? 16 * t * t * t * t * t : 1 - pow(-2 * t + 2, 5) / 2;
}

float easeInExpo(float t) { return t == 0 ? 0 : pow(2, 10 * t - 10); }
float easeOutExpo(float t) { return t == 1 ? 1 : 1 - pow(2, -10 * t); }
float easeInOutExpo(float t) {
  return t == 0    ? 0
         : t == 1  ? 1
         : t < 0.5 ? pow(2, 20 * t - 10) / 2
                   : (2 - pow(2, -20 * t + 10)) / 2;
}

float easeInCirc(float t) { return 1 - sqrt(1 - pow(t, 2)); }
float easeOutCirc(float t) { return sqrt(1 - pow(t - 1, 2)); }
float easeInOutCirc(float t) {
  return t < 0.5 ? (1 - sqrt(1 - pow(2 * t, 2))) / 2
                 : (sqrt(1 - pow(-2 * t + 2, 2)) + 1) / 2;
}

float easeInBack(float t) {
  const float c1 = 1.70158f;
  const float c3 = c1 + 1;
  return c3 * t * t * t - c1 * t * t;
}
float easeOutBack(float t) {
  const float c1 = 1.70158f;
  const float c3 = c1 + 1;
  return 1 + c3 * pow(t - 1, 3) + c1 * pow(t - 1, 2);
}
float easeInOutBack(float t) {
  const float c1 = 1.70158f;
  const float c2 = c1 * 1.525f;
  return t < 0.5 ? (pow(2 * t, 2) * ((c2 + 1) * 2 * t - c2)) / 2
                 : (pow(2 * t - 2, 2) * ((c2 + 1) * (t * 2 - 2) + c2) + 2) / 2;
}

float easeInElastic(float t) {
  const float c4 = (2 * M_PI) / 3;
  return t == 0   ? 0
         : t == 1 ? 1
                  : -pow(2, 10 * t - 10) * sin((t * 10 - 10.75) * c4);
}
float easeOutElastic(float t) {
  const float c4 = (2 * M_PI) / 3;
  return t == 0   ? 0
         : t == 1 ? 1
                  : pow(2, -10 * t) * sin((t * 10 - 0.75) * c4) + 1;
}
float easeInOutElastic(float t) {
  const float c5 = (2 * M_PI) / 4.5;
  return t == 0   ? 0
         : t == 1 ? 1
         : t < 0.5
             ? -(pow(2, 20 * t - 10) * sin((20 * t - 11.125) * c5)) / 2
             : (pow(2, -20 * t + 10) * sin((20 * t - 11.125) * c5)) / 2 + 1;
}

    float easeOutBounce(float t) {
  const float n1 = 7.5625f;
  const float d1 = 2.75f;

  if (t < 1 / d1) {
    return n1 * t * t;
  } else if (t < 2 / d1) {
    t -= 1.5f / d1;
    return n1 * t * t + 0.75f;
  } else if (t < 2.5 / d1) {
    t -= 2.25f / d1;
    return n1 * t * t + 0.9375f;
  } else if (t < 2.625 / d1) {
    t -= 2.625f / d1;
    return n1 * t * t + 0.984375f;
  } else {
    t -= 2.75f / d1;
    return n1 * t * t + 0.99609375f;
  }
}

float easeInBounce(float t) { return 1 - easeOutBounce(1 - t); }

float easeInOutBounce(float t) {
  return t < 0.5 ? (1 - easeOutBounce(1 - 2 * t)) / 2
                 : (1 + easeOutBounce(2 * t - 1)) / 2;
}

} // namespace easing

// --- Interpolation ---
float lerp(float start, float end, float t) {
  return start * (1.0f - t) + end * t;
}

SkPoint lerp(const SkPoint &start, const SkPoint &end, float t) {
  return SkPoint::Make(lerp(start.x(), end.x(), t),
                       lerp(start.y(), end.y(), t));
}

SkColor lerp(SkColor start, SkColor end, float t) {
  return SkColorSetARGB(
      static_cast<U8CPU>(lerp(static_cast<float>(SkColorGetA(start)),
                              static_cast<float>(SkColorGetA(end)), t)),
      static_cast<U8CPU>(lerp(static_cast<float>(SkColorGetR(start)),
                              static_cast<float>(SkColorGetR(end)), t)),
      static_cast<U8CPU>(lerp(static_cast<float>(SkColorGetG(start)),
                              static_cast<float>(SkColorGetG(end)), t)),
      static_cast<U8CPU>(lerp(static_cast<float>(SkColorGetB(start)),
                              static_cast<float>(SkColorGetB(end)), t)));
}

// --- Math Utilities ---
float map(float value, float inMin, float inMax, float outMin, float outMax) {
  // Avoid division by zero
  if (inMin == inMax) {
    return outMin;
  }
  return (value - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

#include <chrono>
#include <dlfcn.h>
#include <filesystem>
#include <iostream>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>

namespace fs = std::filesystem;

// Forward-declare your engine-side types (from a stable header).
struct ScriptManager;
struct Timeline;

// Function type exported by the plugin
using CreateTimelineFunc = void (*)(ScriptManager &, Timeline &);

struct HotReloadState {
  std::mutex mtx;
  void *handle = nullptr;
  std::string loaded_path; // actual file we dlopened (the unique copy)
  CreateTimelineFunc create_timeline = nullptr;
  uint64_t generation = 0;
};

static HotReloadState g_hot;

static bool run_command(const std::string &cmd) {
  int result = std::system(cmd.c_str());
  if (result != 0) {
    std::cerr << "[hot] Command failed (" << result << "): " << cmd << "\n";
    return false;
  }
  return true;
}

static bool build_library(const std::string &build_dir) {
  std::string cmd = "cmake --build " + build_dir + " --target scenes";
  std::cout << "[hot] Building: " << cmd << "\n";
  return run_command(cmd);
}

// Copies lib to a unique name so the dynamic loader cannot return a cached
// image.
static std::optional<std::string> make_unique_copy(const std::string &so_path) {
  try {
    auto ts = std::chrono::duration_cast<std::chrono::milliseconds>(
                  std::chrono::system_clock::now().time_since_epoch())
                  .count();
    std::string unique = so_path + ".hot." + std::to_string(ts);
    fs::copy_file(so_path, unique, fs::copy_options::overwrite_existing);
    return unique;
  } catch (const std::exception &e) {
    std::cerr << "[hot] Copy failed: " << e.what() << "\n";
    return std::nullopt;
  }
}

static bool load_library(const std::string &so_path) {
  std::lock_guard<std::mutex> lock(g_hot.mtx);

  // Unload previous (and remove its unique file) before loading a new one
  if (g_hot.handle) {
    dlclose(g_hot.handle);
    g_hot.handle = nullptr;
    if (!g_hot.loaded_path.empty()) {
      std::error_code ec;
      fs::remove(g_hot.loaded_path, ec); // best-effort cleanup
    }
    g_hot.loaded_path.clear();
    g_hot.create_timeline = nullptr;
  }

  auto unique = make_unique_copy(so_path);
  if (!unique)
    return false;

  void *handle = dlopen(unique->c_str(), RTLD_NOW | RTLD_LOCAL);
  if (!handle) {
    std::cerr << "[hot] dlopen failed: " << dlerror() << "\n";
    // Cleanup the unique file on failure
    std::error_code ec;
    fs::remove(*unique, ec);
    return false;
  }

  dlerror(); // clear
  auto sym = dlsym(handle, "create_timeline");
  const char *err = dlerror();
  if (err) {
    std::cerr << "[hot] dlsym(create_timeline) failed: " << err << "\n";
    dlclose(handle);
    std::error_code ec;
    fs::remove(*unique, ec);
    return false;
  }

  g_hot.handle = handle;
  g_hot.loaded_path = *unique;
  g_hot.create_timeline = reinterpret_cast<CreateTimelineFunc>(sym);
  g_hot.generation++;

  std::cout << "[hot] Loaded " << g_hot.loaded_path << " (gen "
            << g_hot.generation << ")\n";
  return true;
}

// Call after (re)loading to rebuild runtime state
static bool rebuild_timeline(ScriptManager &sm, Timeline &tl) {
  std::lock_guard<std::mutex> lock(g_hot.mtx);
  if (!g_hot.create_timeline) {
    std::cerr << "[hot] create_timeline not available.\n";
    return false;
  }
  tl.clear_scenes(); // Clear existing scenes before rebuilding
  g_hot.create_timeline(sm, tl);
  return true;
}

void watch_and_reload(const std::string &watch_dir,
                      const std::string &build_dir, const std::string &so_path,
                      ScriptManager &sm, Timeline &tl,
                      std::chrono::milliseconds debounce) {
  fs::path dir(watch_dir);
  if (!fs::exists(dir) || !fs::is_directory(dir)) {
    std::cerr << "[hot] Directory does not exist: " << watch_dir << "\n";
    return;
  }

  // Initial load (assumes project already built at least once)
  if (!load_library(so_path)) {
    std::cerr << "[hot] Initial load failed. Will still watch for changes.\n";
  } else {
    rebuild_timeline(sm, tl);
  }

  std::unordered_map<fs::path, fs::file_time_type> times;

  auto stamp_dir = [&](const fs::path &root) {
    for (auto it = fs::recursive_directory_iterator(root);
         it != fs::recursive_directory_iterator(); ++it) {
      const auto &p = it->path();
      std::error_code ec;
      auto stat = it->status(ec);
      if (ec)
        continue;
      if (fs::is_regular_file(stat)) {
        times[p] = fs::last_write_time(p, ec);
      }
    }
  };

  stamp_dir(dir);

  auto last_change = std::chrono::steady_clock::time_point::min();
  bool pending = false;

  while (true) {
    std::this_thread::sleep_for(std::chrono::milliseconds(150));

    bool saw_change = false;
    // Detect modifications, creations, deletions
    std::unordered_map<fs::path, fs::file_time_type> current;
    for (auto it = fs::recursive_directory_iterator(dir);
         it != fs::recursive_directory_iterator(); ++it) {
      const auto &p = it->path();
      std::error_code ec;
      auto stat = it->status(ec);
      if (ec)
        continue;
      if (fs::is_regular_file(stat)) {
        current[p] = fs::last_write_time(p, ec);
      }
    }

    // Created or modified
    for (const auto &[p, t] : current) {
      auto it = times.find(p);
      if (it == times.end() || it->second != t) {
        std::cout << "[hot] Changed: " << p << "\n";
        saw_change = true;
      }
    }
    // Deleted
    for (const auto &[p, _] : times) {
      if (!current.count(p)) {
        std::cout << "[hot] Deleted: " << p << "\n";
        saw_change = true;
      }
    }

    if (saw_change) {
      last_change = std::chrono::steady_clock::now();
      pending = true;
      times.swap(current);
    }

    if (pending && std::chrono::steady_clock::now() - last_change >= debounce) {
      pending = false;
      std::cout << "[hot] Rebuilding after debounce...\n";
      if (!build_library(build_dir)) {
        std::cerr << "[hot] Build failed; keeping previous library loaded.\n";
        continue;
      }
      // Try to load the freshly built library (with a unique copy), then
      // rebuild timeline
      if (load_library(so_path)) {
        if (!rebuild_timeline(sm, tl)) {
          std::cerr << "[hot] Reloaded lib, but rebuild_timeline failed.\n";
        } else {
          std::cout << "[hot] Reloaded and rebuilt timeline.\n";
        }
      } else {
        std::cerr << "[hot] Reload failed; keeping previous library loaded.\n";
      }
    }
  }
}
