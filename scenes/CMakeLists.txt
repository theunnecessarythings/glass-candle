add_library(scenes SHARED
  test_scene.cpp
)

target_precompile_headers(scenes PRIVATE scenes_pch.h)

if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
    target_link_libraries(scenes PUBLIC
      ${SKIA_DIR}/out/Wasm/libskia.a
    )
else()
    target_link_libraries(scenes PUBLIC
      ${SKIA_DIR}/out/Static/libskia.a
    )
endif()

target_include_directories(scenes PUBLIC
  ${SKIA_DIR} 
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/vendor/imgui
  ${CMAKE_SOURCE_DIR}/vendor/chaiscript/include
)
