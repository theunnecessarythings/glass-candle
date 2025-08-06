cmake_minimum_required(VERSION 3.13) 
project(glass_candle CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCE_FILES
    main.cpp
    src/app.cpp
    src/scene.cpp
    src/lua_script_manager.cpp
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_demo.cpp
    imgui/backends/imgui_impl_opengl3.cpp
    imgui/backends/imgui_impl_glfw.cpp
    lua/src/lapi.c
    lua/src/lcode.c
    lua/src/lctype.c
    lua/src/ldebug.c
    lua/src/ldo.c
    lua/src/ldump.c
    lua/src/lfunc.c
    lua/src/lgc.c
    lua/src/llex.c
    lua/src/lmem.c
    lua/src/lobject.c
    lua/src/lopcodes.c
    lua/src/lparser.c
    lua/src/lstate.c
    lua/src/lstring.c
    lua/src/ltable.c
    lua/src/ltm.c
    lua/src/lundump.c
    lua/src/lvm.c
    lua/src/lzio.c
    lua/src/lauxlib.c
    lua/src/lbaselib.c
    lua/src/lcorolib.c
    lua/src/ldblib.c
    lua/src/liolib.c
    lua/src/lmathlib.c
    lua/src/loslib.c
    lua/src/lstrlib.c
    lua/src/ltablib.c
    lua/src/lutf8lib.c
    lua/src/loadlib.c
    lua/src/linit.c
)

set_source_files_properties(
    lua/src/lapi.c
    lua/src/lcode.c
    lua/src/lctype.c
    lua/src/ldebug.c
    lua/src/ldo.c
    lua/src/ldump.c
    lua/src/lfunc.c
    lua/src/lgc.c
    lua/src/llex.c
    lua/src/lmem.c
    lua/src/lobject.c
    lua/src/lopcodes.c
    lua/src/lparser.c
    lua/src/lstate.c
    lua/src/lstring.c
    lua/src/ltable.c
    lua/src/ltm.c
    lua/src/lundump.c
    lua/src/lvm.c
    lua/src/lzio.c
    lua/src/lauxlib.c
    lua/src/lbaselib.c
    lua/src/lcorolib.c
    lua/src/ldblib.c
    lua/src/liolib.c
    lua/src/lmathlib.c
    lua/src/loslib.c
    lua/src/lstrlib.c
    lua/src/ltablib.c
    lua/src/lutf8lib.c
    lua/src/loadlib.c
    lua/src/linit.c
    PROPERTIES LANGUAGE C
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
        imgui
        ${SKIA_DIR} 
        include
        scenes
        lua/src
        sol2/include
    )

    # --- Set Emscripten-specific Linker Flags ---
    set(EM_FLAGS "-s USE_GLFW=3 -s FULL_ES3=1 -s ALLOW_MEMORY_GROWTH=1")
    set(EM_FLAGS "${EM_FLAGS}  -s DISABLE_EXCEPTION_THROWING=0 -s DISABLE_EXCEPTION_CATCHING=0  -s SUPPORT_LONGJMP=emscripten -fexceptions")
    set(EM_FLAGS "${EM_FLAGS} -s USE_ZLIB=1 -s USE_FREETYPE=1 -s USE_LIBPNG=1")
    set(EM_FLAGS "${EM_FLAGS} --shell-file ${CMAKE_SOURCE_DIR}/shell.html")
    # set font path for Emscripten
    set(EM_FLAGS "${EM_FLAGS} --embed-file ../fonts@/fonts")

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
        imgui
        ${SKIA_DIR} 
        include
        scenes
        ${FONTCONFIG_INCLUDE_DIRS}
        lua/src
        sol2/include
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

endif()
