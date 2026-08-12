cmake_minimum_required(VERSION 3.22)
project(NesApuVisualizer VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(JUCE)

juce_add_gui_app(NesApuVisualizer
    PRODUCT_NAME "NES 2A03 Visualizer"
)
juce_generate_juce_header(NesApuVisualizer)

target_sources(NesApuVisualizer PRIVATE
    Source/Main.cpp
    Source/MainComponent.cpp
    Source/AudioEngine.cpp
    Source/WaveDisplay.cpp

    Source/NesChannels/NesChannelBase.h
    Source/NesChannels/PulseChannel.h
    Source/NesChannels/TriangleChannel.h
    Source/NesChannels/NoiseChannel.h
)

target_compile_definitions(NesApuVisualizer PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:NesApuVisualizer,JUCE_PRODUCT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:NesApuVisualizer,JUCE_VERSION>"
)

target_link_libraries(NesApuVisualizer PRIVATE
    juce::juce_audio_basics
    juce::juce_audio_devices
    juce::juce_gui_basics
    juce::juce_gui_extra
    juce::juce_dsp
    juce::juce_core
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
)