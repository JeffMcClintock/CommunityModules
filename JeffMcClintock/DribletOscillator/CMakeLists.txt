cmake_minimum_required(VERSION 3.30)

project(DribletOscillator)

gmpi_plugin(
	PROJECT_NAME ${PROJECT_NAME}
	HAS_DSP
	SOURCE_FILES
	  DribletOscillator.cpp
)
