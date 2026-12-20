cmake_minimum_required(VERSION 3.22)
project(HarmonyOfFlowers VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(JUCE)

juce_add_plugin(HarmonyOfFlowers
    COMPANY_NAME "CreepAudio"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Crpa
    PLUGIN_CODE HwFl
    FORMATS VST3
    PRODUCT_NAME "HarmonyOfFlowers"
)

juce_generate_juce_header(HarmonyOfFlowers)

target_sources(HarmonyOfFlowers PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_include_directories(HarmonyOfFlowers PRIVATE
    ${CMAKE_CURRENT_BINARY_DIR}/JuceHeader
    Source
)

target_compile_definitions(HarmonyOfFlowers PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_compile_options(HarmonyOfFlowers PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/wd4244 /wd4267 /wd4305>
)

target_link_libraries(HarmonyOfFlowers PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
)
