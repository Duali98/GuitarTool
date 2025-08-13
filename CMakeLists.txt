cmake_minimum_required(VERSION 3.19)
project(GuitarTrainerJUCE VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Fetch JUCE
FetchContent_Declare(
	JUCE
	GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
	GIT_TAG 8.0.3
)
FetchContent_MakeAvailable(JUCE)

# Enable faster builds on gcc/clang
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
	add_compile_options(-O3 -ffast-math -fno-omit-frame-pointer -fstrict-aliasing)
endif()

# App sources
set(SRC
	src/Main.cpp
	src/App.h
	src/App.cpp
	src/LookAndFeelDark.h
	src/LookAndFeelDark.cpp
	src/MainComponent.h
	src/MainComponent.cpp
	src/FretboardComponent.h
	src/FretboardComponent.cpp
	src/MusicTheory.h
	src/MusicTheory.cpp
	src/TrainerComponent.h
	src/TrainerComponent.cpp
	src/Audio/PitchDetector.h
	src/Audio/PitchDetector.cpp
	src/Audio/AudioInputProcessor.h
	src/Audio/AudioInputProcessor.cpp
	src/ScaleChordControls.h
	src/ScaleChordControls.cpp
	src/SettingsComponent.h
	src/SettingsComponent.cpp
)

add_executable(GuitarTrainerJUCE ${SRC})

# JUCE modules
target_link_libraries(GuitarTrainerJUCE PRIVATE
	juce::juce_gui_basics
	juce::juce_gui_extra
	juce::juce_audio_basics
	juce::juce_audio_devices
	juce::juce_audio_formats
	juce::juce_audio_utils
	juce::juce_dsp
)

# On Linux link with pthread and dl if needed
if(UNIX AND NOT APPLE)
	target_link_libraries(GuitarTrainerJUCE PRIVATE pthread dl)
endif()

# Define JUCE application configs
target_compile_definitions(GuitarTrainerJUCE PRIVATE
	JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:GuitarTrainerJUCE,OUTPUT_NAME>"
	JUCE_APPLICATION_VERSION_STRING="${PROJECT_VERSION}"
	JUCE_MODAL_LOOPS_PERMITTED=1
	JUCE_WEB_BROWSER=0
	JUCE_USE_CURL=0
)

# Set compile warnings
if (MSVC)
	target_compile_options(GuitarTrainerJUCE PRIVATE /W4 /permissive-)
else()
	target_compile_options(GuitarTrainerJUCE PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

# Install rule
install(TARGETS GuitarTrainerJUCE RUNTIME DESTINATION bin)