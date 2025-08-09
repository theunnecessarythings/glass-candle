#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "imgui.h"
#include "include/core/SkColor.h"
#include "include/core/SkPaint.h"
#include "include/core/SkPoint.h"
#include <chaiscript/chaiscript.hpp>

namespace chaiscript {
class Boxed_Value;
}

// Forward declaration
class Node;

namespace PropertyEditor {
bool EditFloat(const char *label, float *v, float v_speed = 1.0f,
               float v_min = 0.0f, float v_max = 0.0f,
               const char *format = "%.3f", ImGuiSliderFlags flags = 0);
bool EditFloat2(const char *label, float v[2], float v_speed = 1.0f,
                float v_min = 0.0f, float v_max = 0.0f,
                const char *format = "%.3f", ImGuiSliderFlags flags = 0);
bool EditInt(const char *label, int *v, float v_speed = 1.0f, int v_min = 0,
             int v_max = 0, const char *format = "%d",
             ImGuiSliderFlags flags = 0);
bool EditText(const char *label, char *buf, size_t buf_size,
              ImGuiInputTextFlags flags = 0);
bool EditColor(const char *label, SkColor *color);
void drawPaintPropertiesUI(SkPaint &paint);
} // namespace PropertyEditor

// Base class for all properties
class PropertyBase {
public:
  std::string label;
  Node *owner;

  PropertyBase(const std::string &label, Node *owner)
      : label(label), owner(owner) {}
  virtual ~PropertyBase() = default;
  virtual void drawUI() = 0;
  virtual void setChaiValue(chaiscript::Boxed_Value value) = 0;
  virtual chaiscript::Boxed_Value getBoxedValue() = 0;
};

// Templated property class
template <typename T> class Property : public PropertyBase {
public:
  T value;
  std::function<void(const T &)> setter;

  Property(const std::string &label, Node *owner, const T &initial_value,
           std::function<void(const T &)> setter_func)
      : PropertyBase(label, owner), value(initial_value), setter(setter_func) {}

  void drawUI() override;
  void setChaiValue(chaiscript::Boxed_Value value) override {
    if constexpr (std::is_same_v<T, float> || std::is_same_v<T, int>) {
      const auto &type_info = value.get_type_info();
      if (type_info == chaiscript::user_type<double>()) {
        this->value = static_cast<T>(chaiscript::boxed_cast<double>(value));
      } else if (type_info == chaiscript::user_type<float>()) {
        this->value = static_cast<T>(chaiscript::boxed_cast<float>(value));
      } else if (type_info == chaiscript::user_type<int>()) {
        this->value = static_cast<T>(chaiscript::boxed_cast<int>(value));
      } else {
        this->value = chaiscript::boxed_cast<T>(value);
      }
    } else {
      this->value = chaiscript::boxed_cast<T>(value);
    }
    if (setter) {
      setter(this->value);
    }
  }

  virtual chaiscript::Boxed_Value getBoxedValue() override {
    return chaiscript::var(value);
  }
};

template <typename T> void Property<T>::drawUI() {
  if constexpr (std::is_same_v<T, float>) {
    float temp_value = value;
    if (PropertyEditor::EditFloat(label.c_str(), &temp_value, 0.1f)) {
      value = temp_value;
      if (setter)
        setter(value);
    }
  } else if constexpr (std::is_same_v<T, SkPoint>) {
    float temp_value[2] = {value.x(), value.y()};
    if (PropertyEditor::EditFloat2(label.c_str(), temp_value, 0.1f)) {
      value.set(temp_value[0], temp_value[1]);
      if (setter)
        setter(value);
    }
  } else if constexpr (std::is_same_v<T, std::string>) {
    // For string, we need a char buffer for ImGui
    static const size_t BUFFER_SIZE = 4096; // Increased buffer size for scripts
    char buffer[BUFFER_SIZE];
    strncpy(buffer, value.c_str(), BUFFER_SIZE - 1);
    buffer[BUFFER_SIZE - 1] = '\0';

    // Use InputTextMultiline for script editing
    if (ImGui::InputTextMultiline(
            label.c_str(), buffer, BUFFER_SIZE,
            ImVec2(-FLT_MIN, ImGui::GetTextLineHeight() * 16))) {
      value = buffer; // Update the std::string value
      if (setter)
        setter(value);
    }
  } else if constexpr (std::is_same_v<T, SkPaint>) {
    PropertyEditor::drawPaintPropertiesUI(value);
    if (setter)
      setter(value);
  } else if constexpr (std::is_same_v<T, SkColor>) {
    SkColor temp_color = value;
    if (PropertyEditor::EditColor(label.c_str(), &temp_color)) {
      value = temp_color;
      if (setter)
        setter(value);
    }
  } else {
    // Handle other types as needed
    ImGui::Text("%s: Unsupported type", label.c_str());
  }
}
