cmake_minimum_required(VERSION 3.20)

project(mario LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(WEB "build for emscripten" OFF)

set(MARIO_SOURCES
	src/cJSON.c
	src/fileio.c
	src/game.c
	src/sound.c
	src/input.c
	src/main.c
	src/resource.c
	src/systemstub_sdl.c
	src/util.c
	src/staticres.c
	src/op_anim_helper.c
	src/op_collide.c
	src/op_logic.c
)
add_executable(mario ${MARIO_SOURCES})

target_include_directories(mario PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(mario PRIVATE MARIO_SDL_VERSION)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    message(STATUS "Setting build type to 'Debug' as none was specified.")
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose the type of build." FORCE)
endif()

if (WEB)
	target_compile_options(mario PRIVATE -sUSE_SDL=3)
	target_link_options(mario PRIVATE -sUSE_SDL=3 -sUSE_WEBGL2=1
		"--preload-file=${CMAKE_CURRENT_SOURCE_DIR}/res@res")

	if(NOT CMAKE_BUILD_TYPE STREQUAL "Release")
		target_compile_options(mario PRIVATE -g)
		target_link_options(mario PRIVATE -g -sASSERTIONS=1 -sSTACK_OVERFLOW_CHECK=1)
	endif()

	set_target_properties(mario PROPERTIES SUFFIX ".html")
else()

if(EXISTS "/opt/homebrew/opt/sdl3")
	list(PREPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/sdl3")
endif()

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_mixer REQUIRED CONFIG)

if(MSVC)
	target_compile_options(mario PRIVATE /W4)
else()
	target_compile_options(mario PRIVATE -Wall -Wextra -Wno-unused-parameter -Wno-uninitialized)
endif()

if(TARGET SDL3::SDL3-shared)
	target_link_libraries(mario PRIVATE SDL3::SDL3-shared SDL3_mixer::SDL3_mixer-shared)
elseif(TARGET SDL3::SDL3)
	target_link_libraries(mario PRIVATE SDL3::SDL3 SDL3_mixer::SDL3_mixer)
else()
	message(FATAL_ERROR "No supported SDL3 CMake target found")
endif()

endif()