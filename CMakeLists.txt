cmake_minimum_required(VERSION 3.16...3.28)
project(MultiFX LANGUAGES CXX)

add_library(Core STATIC
	Source/Application/Input/InputInterpreter.cpp
	Source/DSP/Gain.cpp
	Source/Domain/EffectChain.cpp
	Source/Domain/Gain.cpp
)
target_compile_features(Core PUBLIC cxx_std_20)
target_include_directories(Core PUBLIC Source)

if(MSVC)
	target_compile_options(Core PRIVATE /utf-8)
endif()

include(CTest)
if(BUILD_TESTING AND NOT CMAKE_CROSSCOMPILING)
	find_package(Catch2 3 QUIET)
	if(NOT Catch2_FOUND)
		include(FetchContent)
		FetchContent_Declare(Catch2
			URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.8.0.tar.gz
			URL_HASH SHA256=1ab2de20460d4641553addfdfe6acd4109d871d5531f8f519a52ea4926303087
		)
		FetchContent_MakeAvailable(Catch2)
	endif()

	add_executable(CoreTests
		Tests/CoreTests.cpp
		Tests/Application/Input/InputInterpreterTests.cpp
		Tests/DSP/GainTests.cpp
		Tests/Domain/EffectChainTests.cpp
	)
	target_link_libraries(CoreTests PRIVATE Core Catch2::Catch2WithMain)
	if(MSVC)
		target_compile_options(CoreTests PRIVATE /utf-8)
	endif()
	add_test(NAME CoreTests COMMAND CoreTests)
endif()
