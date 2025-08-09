cmake_minimum_required(VERSION 3.13) 
project(glass_candle CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCE_FILES
    main.cpp
    src/app.cpp
    src/scene.cpp
    src/script_manager.cpp
    src/util.cpp
    src/animation.cpp

    vendor/imgui/imgui.cpp
    vendor/imgui/imgui_draw.cpp
    vendor/imgui/imgui_tables.cpp
    vendor/imgui/imgui_widgets.cpp
    vendor/imgui/imgui_demo.cpp
    vendor/imgui/backends/imgui_impl_opengl3.cpp
    vendor/imgui/backends/imgui_impl_glfw.cpp
    vendor/ImGuiFileDialog/ImGuiFileDialog.cpp
    vendor/ImGuiColorTextEdit/TextEditor.cpp
    vendor/ImGuiColorTextEdit/LanguageDefinitions.cpp
    vendor/imgui-node-editor/imgui_node_editor.cpp
    vendor/imgui-node-editor/imgui_node_editor_api.cpp
    vendor/imgui-node-editor/imgui_canvas.cpp
    vendor/imgui-node-editor/crude_json.cpp

)

set(SKIA_DIR "/home/sreeraj/ubuntu/Documents/skia")


# ===================================================================
# =                        WASM BUILD (EMSCRIPTEN)                  =
# ===================================================================
if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
    message(STATUS "Configuring for WebAssembly (Emscripten)")

    set(CMAKE_EXECUTABLE_SUFFIX ".html")

    add_executable(glass_candle ${SOURCE_FILES})
    target_compile_options(glass_candle PUBLIC
        -fexceptions
    )
   
    target_include_directories(glass_candle PUBLIC
        ${SKIA_DIR} 
        include
        scenes

        vendor/imgui
        vendor/ImGuiColorTextEdit
        vendor/chaiscript/include
        vendor/ImGuiColorTextEdit/vendor/regex/include
        vendor/ImGuiFileDialog
        vendor/ChaiScript_Extras/include
        vendor/imgui-node-editor
    )

    # --- Set Emscripten-specific Linker Flags ---
    set(EM_FLAGS "-s USE_GLFW=3 -s FULL_ES3=1 -s ALLOW_MEMORY_GROWTH=1")
    set(EM_FLAGS "${EM_FLAGS}  -s DISABLE_EXCEPTION_THROWING=0 -s DISABLE_EXCEPTION_CATCHING=0  -s SUPPORT_LONGJMP=emscripten -fexceptions")
    set(EM_FLAGS "${EM_FLAGS} -s USE_ZLIB=1 -s USE_FREETYPE=1 -s USE_LIBPNG=1")
    set(EM_FLAGS "${EM_FLAGS} --shell-file ${CMAKE_SOURCE_DIR}/shell.html")
    # set font path for Emscripten
    set(EM_FLAGS "${EM_FLAGS} --embed-file ${CMAKE_SOURCE_DIR}/fonts@/assets/fonts")
    set(EM_FLAGS "${EM_FLAGS} --embed-file ${CMAKE_SOURCE_DIR}/vendor/fontawesome/webfonts@/assets/fonts/fontawesome")

    target_link_libraries(glass_candle
        ${SKIA_DIR}/out/Wasm/libsksg.a 
        ${SKIA_DIR}/out/Wasm/libskia.a 
        ${EM_FLAGS}
    )

    set_target_properties(glass_candle PROPERTIES LINK_FLAGS "${EM_FLAGS}")


# ===================================================================
# =                         NATIVE BUILD (LINUX)                    =
# ===================================================================
else()
    message(STATUS "Configuring for Native Build")

    add_executable(glass_candle ${SOURCE_FILES})

    # --- Find and link Fontconfig ---
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(FONTCONFIG REQUIRED fontconfig)

    target_include_directories(glass_candle PUBLIC
        ${SKIA_DIR} 
        include
        scenes
        ${FONTCONFIG_INCLUDE_DIRS}

        vendor/imgui
        vendor/ImGuiColorTextEdit
        vendor/chaiscript/include
        vendor/ImGuiColorTextEdit/vendor/regex/include
        vendor/ImGuiFileDialog
        vendor/ChaiScript_Extras/include
        vendor/imgui-node-editor
    )

    # --- Link against native libraries ---
    target_link_libraries(glass_candle
        GLEW
        GL
        dl
        pthread
        Xi
        Xcursor
        Xrandr
        Xinerama
        png
        freetype
        z
        webpdemux
        webp
        X11
        jpeg
        glfw
        ${SKIA_DIR}/out/Static/libskia.a 
        ${SKIA_DIR}/out/Static/libsksg.a 
        ${FONTCONFIG_LIBRARIES}
    )

    set_target_properties(glass_candle PROPERTIES CXX_FLAGS "-g -fno-PIE")
    set_target_properties(glass_candle PROPERTIES LINK_FLAGS "-no-pie")

    # Copy fonts to the build directory for native builds
    add_custom_command(TARGET glass_candle POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/fonts"
        "$<TARGET_FILE_DIR:glass_candle>/fonts"
    )
    add_custom_command(TARGET glass_candle POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/vendor/fontawesome/webfonts"
        "$<TARGET_FILE_DIR:glass_candle>/fonts/fontawesome"
    )

endif()
