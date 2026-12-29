cmake_minimum_required(VERSION 3.20)
project(DD2Recomp C CXX)

if(WIN32)
    enable_language(RC)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# The engine: the official nesrecomp submodule, unless NESRECOMP_ROOT points
# at another checkout.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/nesrecomp/runner/cyc/project.cmake")
    set(_dd2_engine "${CMAKE_CURRENT_SOURCE_DIR}/nesrecomp")
else()
    set(_dd2_engine "$ENV{HOME}/Downloads/nesrecomp")
endif()
set(NESRECOMP_ROOT "${_dd2_engine}" CACHE PATH "nesrecomp engine checkout")
if(NOT EXISTS "${NESRECOMP_ROOT}/runner/cyc/project.cmake")
    message(FATAL_ERROR "NESRECOMP_ROOT=${NESRECOMP_ROOT} is not a nesrecomp checkout "
                        "(run: git submodule update --init --recursive)")
endif()

# Release/version identity shown in diagnostics and the launcher.
set(NESRECOMP_GAME_VERSION "v2.4" CACHE STRING "Game release version")
option(NESRECOMP_STARTUP_DIAGNOSTICS "Record startup logs and Windows crash dumps" ON)

set(DD2_ROM "${CMAKE_CURRENT_SOURCE_DIR}/dd2.nes" CACHE FILEPATH "Double Dragon II (USA) (Rev 1) ROM")
if(NOT EXISTS "${DD2_ROM}")
    message(FATAL_ERROR "No ROM at ${DD2_ROM}: put your Double Dragon II (USA) (Rev 1) dump there as dd2.nes, "
                        "or pass -DDD2_ROM=/path/to/rom.nes")
endif()
option(NESRECOMP_HEADLESS "Build without SDL window/audio support" OFF)

# The cycle host's Display Shaders stage this directory beside the executable
# as assets/shaders; the launcher lists every .glsl/.glslp it finds there and
# saves the selection in config.ini [Display] Shader.
set(NESRECOMP_SHADER_PRESET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders"
    CACHE PATH "GLSL shader presets staged under assets/shaders")

include("${NESRECOMP_ROOT}/runner/cyc/project.cmake")

set(dd2_options "")
if(NESRECOMP_HEADLESS)
    list(APPEND dd2_options HEADLESS)
endif()

# Profiles are game-owned source. A separate file can be supplied for tests
# or a locally authored story without changing the runtime integration.
set(DD2_STORY_PROFILES "${CMAKE_CURRENT_SOURCE_DIR}/mods/story_profiles.c" CACHE FILEPATH
    "DD2 story profile definitions")

# Relative paths are relative to this directory. seeds.txt lists ROM code
# addresses the recompiler should compile (no game data). capture.txt (code
# the game copies into RAM, which holds bytes of the game) is local only: make
# it with tools/capture.sh; without it that code runs on the interpreter.
set(dd2_capture "")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/capture.txt")
    set(dd2_capture CAPTURE_FILE "capture.txt")
endif()

set(dd2_boxart "")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/packaging/boxart.tga")
    set(dd2_boxart BOXART "${CMAKE_CURRENT_SOURCE_DIR}/packaging/boxart.tga")
endif()

nesrecomp_add_cycle_game(dd2recomp
    ROM          "${DD2_ROM}"
    GAME_CONFIG  "game.toml"
    SEED_FILE    "seeds.txt"
    ${dd2_capture}
    GAME_ID      "double-dragon-2"
    PLAYERS      2
    REGION       NTSC
    ${dd2_boxart}
    MODS
    HOST_EXTRAS  "src/dd2_extras.c" "src/dd2_smooth.c" "src/dd2_widescreen.c" "src/dd2_world_view.c" "src/dd2_wide_sprites.c" "src/dd2_story_card.c" "src/dd2_story_intro.c" "mods/fixed_attacks.c" "mods/level_select.c"
                 "mods/story_routes.c" "mods/story_progression.c" "mods/characters.c" "mods/three_ww.c" "${DD2_STORY_PROFILES}"
    ${dd2_options})

# Follow DD2's aspect toggle at the SDL host's logical-size update.
if(NOT NESRECOMP_HEADLESS)
    target_sources(dd2recomp PRIVATE src/dd2_window.c)
    set(_dd2_window_header "${CMAKE_CURRENT_SOURCE_DIR}/src/dd2_window_host.h")
    if(MSVC)
        set(_dd2_window_include "/FI${_dd2_window_header}")
    else()
        set(_dd2_window_include -include "${_dd2_window_header}")
    endif()
    set_property(SOURCE "${NESRECOMP_ROOT}/runner/cyc/cyc_sdl.c"
        APPEND PROPERTY COMPILE_OPTIONS ${_dd2_window_include})
endif()

# Embed only original illustrations; the font stays in the loaded cartridge.
set(_dd2_intro_header "/* Generated from original campaign art. */\n")
set(_dd2_intro_scenes
    "01-el-secuestro-redibujo" "02-la-noticia-redibujo" "03-el-recuerdo-redibujo"
    "04-la-confusion-redibujo" "05-la-decision-redibujo" "07-la-puerta-redibujo")
set(_dd2_intro_index 0)
foreach(_scene IN LISTS _dd2_intro_scenes)
    set(_png "${CMAKE_CURRENT_SOURCE_DIR}/assets/story/abobo-in-love/intro/${_scene}-nes-256x240.png")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_png}")
    file(READ "${_png}" _dd2_intro_hex HEX)
    string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1,\n" _dd2_intro_bytes "${_dd2_intro_hex}")
    string(APPEND _dd2_intro_header "static const unsigned char intro_png_${_dd2_intro_index}[] = {\n${_dd2_intro_bytes}};\n")
    math(EXPR _dd2_intro_index "${_dd2_intro_index} + 1")
endforeach()
set(_dd2_transition_index 0)
foreach(_scene IN ITEMS 01-love-takes-flight-victoria 02-love-takes-flight-oficina
                        03-love-takes-flight-dimision 04-love-takes-flight-titulo)
    set(_png "${CMAKE_CURRENT_SOURCE_DIR}/assets/story/abobo-in-love/transitions/${_scene}.png")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_png}")
    file(READ "${_png}" _dd2_transition_hex HEX)
    string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1,\n" _dd2_transition_bytes "${_dd2_transition_hex}")
    string(APPEND _dd2_intro_header "static const unsigned char love_takes_flight_${_dd2_transition_index}[] = {\n${_dd2_transition_bytes}};\n")
    math(EXPR _dd2_transition_index "${_dd2_transition_index} + 1")
endforeach()
set(_dd2_transition_index 0)
foreach(_scene IN ITEMS
        abobo-m02-m03-p01-vigente-cartela-256x240
        abobo-m02-m03-p02-cartela-256x240
        abobo-m02-m03-p03-vigente-cartela-256x240
        propuesta-sesion/abobo-m02-m03-p04-titulo-256x240)
    set(_png "${CMAKE_CURRENT_SOURCE_DIR}/assets/story/abobo-in-love/transitions/love-is-in-the-air/${_scene}.png")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_png}")
    file(READ "${_png}" _dd2_transition_hex HEX)
    string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1,\n" _dd2_transition_bytes "${_dd2_transition_hex}")
    string(APPEND _dd2_intro_header "static const unsigned char love_is_in_the_air_${_dd2_transition_index}[] = {\n${_dd2_transition_bytes}};\n")
    math(EXPR _dd2_transition_index "${_dd2_transition_index} + 1")
endforeach()
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/dd2_intro_png.h" CONTENT "${_dd2_intro_header}")
target_include_directories(dd2recomp PRIVATE "${CMAKE_CURRENT_BINARY_DIR}" "${NESRECOMP_ROOT}/runner/src")

# Standalone route validation does not need a ROM at runtime.
add_executable(dd2_story_tests EXCLUDE_FROM_ALL
    tools/story_routes_test.c mods/story_routes.c mods/story_profiles.c)

# Extend the pinned menu at its two call sites. Keep the renderer-independent
# model, mod provider and every other consumer on their original functions.
if(NESRECOMP_CYC_RECOMP_UI_ROOT AND NOT NESRECOMP_HEADLESS)
    target_sources(dd2recomp PRIVATE src/dd2_level_menu.cpp)
    set_property(SOURCE "${NESRECOMP_CYC_RECOMP_UI_ROOT}/src/common/backends/imgui/runtime_ui_imgui.cpp"
        APPEND PROPERTY COMPILE_DEFINITIONS recomp_runtime_ui_page_entry=dd2_draw_entry)
    set_property(SOURCE "${NESRECOMP_ROOT}/runner/cyc/cyc_ui_menu.c"
        APPEND PROPERTY COMPILE_DEFINITIONS
        recomp_runtime_ui_handle_input=dd2_menu_input recomp_runtime_ui_close=dd2_menu_close)
endif()

# Stage only the bundled features, even on manifest-only rebuilds. Never
# replace the user's mods/state.toml or third-party packages.
foreach(package IN ITEMS controls levels story characters widescreen 3ww)
    set(package_dir "mods/packages/dd2.${package}/1.0.0")
    add_custom_target(dd2_${package}_package
        COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:dd2recomp>/${package_dir}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/${package_dir}/manifest.toml"
            "$<TARGET_FILE_DIR:dd2recomp>/${package_dir}/manifest.toml"
        VERBATIM)
    add_dependencies(dd2recomp dd2_${package}_package)
endforeach()

# Player-facing Windows name. Keep the CMake target (and its mod staging
# paths) as dd2recomp; only the produced executable is renamed.
if(WIN32)
    set_target_properties(dd2recomp PROPERTIES OUTPUT_NAME "Double Dragon II CRT")
endif()

# Windows executable icon. Explorer, shortcuts, and SDL's window class all use
# the first icon resource in the executable; this is the same icon the release
# build compiles, with no runtime asset path to keep beside the program.
if(WIN32)
    set(_dd2_icon "${CMAKE_CURRENT_SOURCE_DIR}/assets/icons/cartucho_dragon_II.ico")
    if(NOT EXISTS "${_dd2_icon}")
        message(FATAL_ERROR "Missing Windows icon: ${_dd2_icon}")
    endif()
    file(TO_CMAKE_PATH "${_dd2_icon}" _dd2_icon_path)
    set(_dd2_icon_rc "${CMAKE_CURRENT_BINARY_DIR}/dd2recomp_icon.rc")
    file(WRITE "${_dd2_icon_rc}.in" "1 ICON \"${_dd2_icon_path}\"\n")
    configure_file("${_dd2_icon_rc}.in" "${_dd2_icon_rc}" COPYONLY)
    target_sources(dd2recomp PRIVATE "${_dd2_icon_rc}")
endif()

# The pinned persistence core uses std::system_error without including
# <system_error>; libc++ does not pull that header in transitively. Keep the
# submodule clean. Visual Studio can apply target-level CXX options to C
# sources as well, so scope the workaround to the one C++ file that needs it.
if(TARGET recomp_persistence_core)
    get_target_property(_persistence_dir recomp_persistence_core SOURCE_DIR)
    if(MSVC)
        set_property(SOURCE "${_persistence_dir}/src/worker.cpp" TARGET_DIRECTORY recomp_persistence_core
            APPEND PROPERTY COMPILE_OPTIONS /FIsystem_error)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        set_property(SOURCE "${_persistence_dir}/src/worker.cpp" TARGET_DIRECTORY recomp_persistence_core
            APPEND PROPERTY COMPILE_OPTIONS -include system_error)
    endif()
endif()

if(UNIX)
    target_link_libraries(dd2recomp PRIVATE m)   # lround in dd2_smooth.c
endif()
