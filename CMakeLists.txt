cmake_minimum_required (VERSION 3.22)
project (MonoPolyX VERSION 1.0.0 LANGUAGES C CXX)

if (MSVC)
    # static runtime: the plug-in needs no Visual C++ redistributable
    set (CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    add_compile_options (/utf-8 /bigobj)
    add_compile_definitions (_USE_MATH_DEFINES NOMINMAX)
endif()

set (CMAKE_CXX_STANDARD 17)
set (CMAKE_CXX_STANDARD_REQUIRED ON)
set (CMAKE_CXX_EXTENSIONS OFF)
if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set (CMAKE_BUILD_TYPE Release)
endif()
if (APPLE)
    set (CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "")
endif()

option (MPX_BUILD_PLUGIN "Build VST3 / AU / Standalone (needs JUCE)" ON)
option (MPX_BUILD_TESTS  "Build the test suite" ON)
option (MPX_BUILD_TOOLS  "Build the factory bank tools" OFF)
set (JUCE_DIR "" CACHE PATH "Path to a JUCE checkout; when empty JUCE is fetched from GitHub")

# --- independent DSP library: plain C++17, no JUCE -------------------------------
add_library (mpx_core STATIC
    Source/Parameters/ParamTable.cpp Source/SynthEngine/Voice.cpp Source/SynthEngine/Engine.cpp
    Source/VoiceManager/VoiceManager.cpp Source/Effects/Effects.cpp)
set_target_properties (mpx_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
if (MSVC)
    target_compile_options (mpx_core PRIVATE /W4 /wd4244 /wd4305)
else()
    target_compile_options (mpx_core PRIVATE -Wall -Wextra $<$<CONFIG:Release>:-O3>)
endif()

enable_testing()
if (MPX_BUILD_TESTS)
    add_executable (mpx_core_tests Tests/CoreTests.cpp)
    target_link_libraries (mpx_core_tests PRIVATE mpx_core)
    add_test (NAME core COMMAND mpx_core_tests)
endif()
if (MPX_BUILD_TOOLS)
    add_executable (mpx_param_dump Tools/ParamDump.cpp)
    add_executable (mpx_render_bank Tools/RenderBank.cpp)
    target_link_libraries (mpx_param_dump PRIVATE mpx_core)
    target_link_libraries (mpx_render_bank PRIVATE mpx_core)
endif()

if (NOT MPX_BUILD_PLUGIN)
    return()
endif()

# --- JUCE ------------------------------------------------------------------------
if (JUCE_DIR)
    add_subdirectory ("${JUCE_DIR}" JUCE EXCLUDE_FROM_ALL)
else()
    include (FetchContent)
    FetchContent_Declare (JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 9.0.7 GIT_SHALLOW ON)
    FetchContent_MakeAvailable (JUCE)
endif()

set (MPX_SOURCES
    Source/Parameters/PluginParameters.cpp Source/Presets/PresetManager.cpp Source/Plugin/PluginProcessor.cpp
    Source/GUI/Theme.cpp Source/GUI/Panels.cpp Source/GUI/PresetBrowser.cpp Source/GUI/PluginEditor.cpp)

juce_add_binary_data (mpx_data HEADER_NAME BinaryData.h SOURCES
    Resources/FactoryBank.json
    Resources/Fonts/texgyreheroscn-bold.otf Resources/Fonts/texgyreheroscn-bolditalic.otf
    Resources/Fonts/texgyreheroscn-regular.otf Resources/Fonts/texgyreheros-bold.otf)
set_target_properties (mpx_data PROPERTIES POSITION_INDEPENDENT_CODE ON)

set (MPX_FORMATS VST3 Standalone)
if (APPLE)
    list (APPEND MPX_FORMATS AU)
endif()

juce_add_plugin (MonoPolyX
    PRODUCT_NAME "MONO-POLY X"
    COMPANY_NAME "MonoPolyX"
    BUNDLE_ID com.monopolyx.synth
    PLUGIN_MANUFACTURER_CODE Mplx
    PLUGIN_CODE Mpx1
    FORMATS ${MPX_FORMATS}
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES Instrument Synth
    AU_MAIN_TYPE kAudioUnitType_MusicDevice
    COPY_PLUGIN_AFTER_BUILD FALSE)
target_sources (MonoPolyX PRIVATE ${MPX_SOURCES})
target_compile_definitions (MonoPolyX PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries (MonoPolyX
    PRIVATE mpx_core mpx_data juce::juce_audio_utils juce::juce_audio_processors juce::juce_gui_basics
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags)

# --- processor / preset / GUI integration test (console program, not a plug-in) --
if (MPX_BUILD_TESTS)
    juce_add_console_app (mpx_integration_tests)
    target_sources (mpx_integration_tests PRIVATE Tests/IntegrationTests.cpp ${MPX_SOURCES})
    target_compile_definitions (mpx_integration_tests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_MODAL_LOOPS_PERMITTED=1
        JUCE_USE_XRANDR=0 JUCE_USE_XINERAMA=0 JUCE_USE_XCURSOR=0 JUCE_USE_XINPUT=0 JUCE_PLUGINHOST_VST3=0)
    target_link_libraries (mpx_integration_tests PRIVATE mpx_core mpx_data juce::juce_audio_processors juce::juce_gui_basics
        juce::juce_recommended_config_flags)
    add_test (NAME integration COMMAND mpx_integration_tests)
endif()
