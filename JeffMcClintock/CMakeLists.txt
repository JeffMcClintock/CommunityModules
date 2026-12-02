cmake_minimum_required(VERSION 3.15)
project(JeffMcClintock)

add_subdirectory(ADSR)
add_subdirectory(AudioPlayer)
add_subdirectory(Crusher)
add_subdirectory(DelayAnalog)
# see 'Bump' add_subdirectory(Dent)
add_subdirectory(DrawingTest)
add_subdirectory(Dynamics)
add_subdirectory("Environment Detect")
add_subdirectory("IDE Print Value")
add_subdirectory(Logic)
add_subdirectory(Loudness)
# not 1.5 compatible add_subdirectory(MouseTarget)
add_subdirectory(OscillatorHD)
add_subdirectory("OverSampling Detect")
add_subdirectory(PeakFollower)
add_subdirectory(RepaintDiag)
add_subdirectory(SignalLogger)
add_subdirectory("test")
add_subdirectory("Unison")

# not ported to Linux yet (needs an X11 editor window; SynthEdit there is Wayland)
if(WIN32 OR APPLE)
	add_subdirectory(Wrapper_VST3)
endif()

# sample player 3 has it's own independant cmake:
add_subdirectory(SamplePlayer3)
add_subdirectory(SamplePlayer3Multi)


# don't build on macOS yet
if(WIN32)
	add_subdirectory(Wrapper_VST2)
endif(WIN32)
