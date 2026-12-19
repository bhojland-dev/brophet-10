cmake_minimum_required(VERSION 3.22)
project(Brophet10 VERSION 0.1.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version")
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Universal binary on macOS")

# JUCE: use a local checkout if JUCE_DIR is given, otherwise fetch it.
set(JUCE_DIR "" CACHE PATH "Path to a local JUCE checkout (optional)")
if(JUCE_DIR)
  add_subdirectory(${JUCE_DIR} JUCE EXCLUDE_FROM_ALL)
else()
  include(FetchContent)
  FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.12
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
endif()

set(BROPHET_FORMATS VST3 Standalone)
if(APPLE)
  list(APPEND BROPHET_FORMATS AU)
endif()

juce_add_plugin(Brophet10
  COMPANY_NAME "Brophet"
  PRODUCT_NAME "Brophet-10"
  BUNDLE_ID "dk.brophet10.synth"
  ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Icon/brophet10-icon.png"
  PLUGIN_MANUFACTURER_CODE Bro1
  PLUGIN_CODE Bp10
  FORMATS ${BROPHET_FORMATS}
  IS_SYNTH TRUE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT FALSE
  IS_MIDI_EFFECT FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS FALSE
  COPY_PLUGIN_AFTER_BUILD FALSE
  VST3_CATEGORIES Instrument Synth
  AU_MAIN_TYPE kAudioUnitType_MusicDevice)

# Panel images made by tools/ui/render-assets.js.
file(GLOB BROPHET_UI_IMAGES CONFIGURE_DEPENDS Resources/UI/*.jpg Resources/UI/*.png)

juce_add_binary_data(BrophetData SOURCES
  Resources/Fonts/BarlowSemiCondensed-SemiBold.ttf
  ${BROPHET_UI_IMAGES})

target_sources(Brophet10 PRIVATE
  Source/PluginProcessor.cpp
  Source/PluginEditor.cpp
  Source/Presets.cpp
  Source/PatchFile.cpp)

target_compile_definitions(Brophet10 PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(Brophet10
  PRIVATE BrophetData juce::juce_audio_utils
  PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)

# Offline render test: plays every patch through the engine and checks the output.
option(BROPHET_BUILD_TESTS "Build the offline render test" ON)
if(BROPHET_BUILD_TESTS)
  juce_add_console_app(BrophetRenderTest PRODUCT_NAME "BrophetRenderTest")
  target_sources(BrophetRenderTest PRIVATE Tests/RenderTest.cpp Source/Presets.cpp Source/PatchFile.cpp)
  target_include_directories(BrophetRenderTest PRIVATE Source)
  target_compile_definitions(BrophetRenderTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=1)
  target_link_libraries(BrophetRenderTest
    PRIVATE juce::juce_audio_basics juce::juce_audio_formats juce::juce_core
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
endif()
