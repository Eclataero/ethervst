cmake_minimum_required(VERSION 3.22)
project(ETHER VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Point this at your JUCE checkout, or pass -DJUCE_DIR=... to CMake.
if(NOT DEFINED JUCE_DIR)
    message(FATAL_ERROR "Set JUCE_DIR to your JUCE folder, e.g. -DJUCE_DIR=C:/JUCE")
endif()
add_subdirectory(${JUCE_DIR} JUCE)

juce_add_plugin(ETHER
    COMPANY_NAME "ECLAT AERO"
    BUNDLE_ID "audio.eclataero.ether"
    PLUGIN_MANUFACTURER_CODE Eclt
    PLUGIN_CODE Ethr
    FORMATS VST3 Standalone
    PRODUCT_NAME "ETHER"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

juce_generate_juce_header(ETHER)
target_sources(ETHER PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)
target_compile_definitions(ETHER PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(ETHER PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
