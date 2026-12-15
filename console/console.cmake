# Name:        console.cmake
# Description: build of the console version (Sunset Riders Most Wanted Edition, console/PLAN.md), included by
#              CMakeLists.txt after the arcade's targets, whose sources and libraries it takes
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos

# The same game with the console's own versions of the functions console/replaced.txt lists (console/*.c,
# SSRIDERS_CONSOLE: their originals are the decompiled C's CONSOLE_ORIGINAL definitions, tools/decompile.py), a
# headless build of it for scripted checks (--actions) and its window
if(NOT TARGET ssriders_game)
	return()
endif()

# (VIDEO > WIDE is console/wide*.c's: while there is none, stub_wide.c stands in for it)
file(GLOB SSRIDERS_CONSOLE_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/console/*.c)
file(GLOB SSRIDERS_WIDE_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/console/wide*.c)
if(SSRIDERS_WIDE_SOURCES)
	list(REMOVE_ITEM SSRIDERS_CONSOLE_SOURCES ${CMAKE_SOURCE_DIR}/console/stub_wide.c)
endif()
if(PROJECT_VERSION)
	set(SSRIDERS_CONSOLE_VERSION ${PROJECT_VERSION})
else()
	set(SSRIDERS_CONSOLE_VERSION 0.1.0)
endif()

get_target_property(SSRIDERS_GAME_SOURCES ssriders_game SOURCES)
add_library(ssriders_console_game STATIC ${SSRIDERS_GAME_SOURCES} ${SSRIDERS_CONSOLE_SOURCES})
target_include_directories(ssriders_console_game PUBLIC runtime/include ${SSRIDERS_DECOMPILED_DIR} console
	PRIVATE runtime/src)
# (OPTIONS' menu shows the version: a testing build adds SSRIDERS_VERSION_SUFFIX from the environment)
target_compile_definitions(ssriders_console_game PUBLIC SSRIDERS_CONSOLE
	SSRIDERS_VERSION="${SSRIDERS_CONSOLE_VERSION}$ENV{SSRIDERS_VERSION_SUFFIX}")
target_link_libraries(ssriders_console_game PUBLIC ssriders_runtime ssriders_sound ssriders_rom_set arcade_assets)
if(MSVC)
	target_compile_options(ssriders_console_game PRIVATE /bigobj /wd4244 /wd4146)
else()
	target_compile_options(ssriders_console_game PRIVATE -fno-strict-aliasing)
endif()

# MULTIPLAYER, the LAN game (console/PLAN.md 11, console/lan.c): arcade-lan, a repository of its own (lan/, or
# ARCADE_LAN_DIR where it is), as simpsons-port's; without it the pages say NO NETWORK. iOS refuses broadcasts to an app
# without Apple's multicast entitlement: the rooms there found by the library's SEEKs and sweeps
set(ARCADE_LAN_DIR ${CMAKE_SOURCE_DIR}/lan CACHE PATH "arcade-lan's sources, for the console's LAN game")
if(EXISTS ${ARCADE_LAN_DIR}/CMakeLists.txt)
	if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
		set(ARCADE_LAN_NO_BROADCAST ON CACHE BOOL "" FORCE)
	endif()
	add_subdirectory(${ARCADE_LAN_DIR} ${CMAKE_BINARY_DIR}/arcade_lan)
	target_link_libraries(ssriders_console_game PUBLIC arcade_lan)
	target_compile_definitions(ssriders_console_game PUBLIC SSRIDERS_LAN)
endif()

# The pictures read beside the executable: the console's splash, and the window's font.bmp (its first run, before there
# is a ROM set, ports/sdl; the console's own letters are the game's) and input_prompts.bmp (CONTROLS' keys and buttons)
function(ssriders_console_files target)
	set(pictures ${CMAKE_SOURCE_DIR}/console/art/chevimanports.bmp)
	if(EXISTS ${CMAKE_SOURCE_DIR}/ports/sdl/font/font.bmp)
		list(APPEND pictures ${CMAKE_SOURCE_DIR}/ports/sdl/font/font.bmp)
	else()
		message(WARNING "No ports/sdl/font/font.bmp (the window port's): the first run of ${target} has no letters")
	endif()
	list(APPEND pictures ${CMAKE_SOURCE_DIR}/ports/sdl/prompts/input_prompts.bmp)
	# (in a macOS .app they go into its Resources, where SDL_GetBasePath finds them: nothing but the program in its
	# MacOS folder, which codesign would refuse)
	get_target_property(bundle ${target} MACOSX_BUNDLE)
	if(APPLE AND bundle)
		set_source_files_properties(${pictures} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
		target_sources(${target} PRIVATE ${pictures})
		return()
	endif()
	add_custom_command(TARGET ${target} POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different ${pictures} $<TARGET_FILE_DIR:${target}>)
endfunction()

if(NOT SSRIDERS_DEVICE)    # (a device: its games alone, ports/devices.cmake)
	add_executable(ssriders_console_game_headless ports/headless/console_main.c)
	target_link_libraries(ssriders_console_game_headless PRIVATE ssriders_console_game)
	ssriders_console_files(ssriders_console_game_headless)
endif()

# The window: the arcade's own (ports/sdl, its SSRIDERS_CONSOLE parts) built on the console's game
if(TARGET ssriders)
	get_target_property(SSRIDERS_WINDOW_SOURCES ssriders SOURCES)
	get_target_property(SSRIDERS_WINDOW_LIBRARIES ssriders LINK_LIBRARIES)
	list(TRANSFORM SSRIDERS_WINDOW_LIBRARIES REPLACE "^ssriders_game$" "ssriders_console_game")
	add_executable(ssriders_console WIN32 MACOSX_BUNDLE ${SSRIDERS_WINDOW_SOURCES})
	target_link_libraries(ssriders_console PRIVATE ${SSRIDERS_WINDOW_LIBRARIES})
	ssriders_console_files(ssriders_console)
	if(WIN32 AND NOT SSRIDERS_STATIC_SDL)
		add_custom_command(TARGET ssriders_console POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:ssriders_console>)
	endif()
endif()

# Optional read-only Boss Rush arenas. Owned game data is never part of the
# source tree or required by the normal build; see tools/boss_rush/README.md.
set(SSRIDERS_BOSS_RUSH_BANK "" CACHE FILEPATH "Private, source-matched Boss Rush arena bank")
option(SSRIDERS_BOSS_RUSH_CAPTURE "Build the private native Boss Rush capture fixture" OFF)
option(SSRIDERS_BOSS_RUSH_TEST_PARTIAL "Allow a partial arena bank for local tests" OFF)
mark_as_advanced(SSRIDERS_BOSS_RUSH_CAPTURE SSRIDERS_BOSS_RUSH_TEST_PARTIAL)
if(SSRIDERS_BOSS_RUSH_BANK OR SSRIDERS_BOSS_RUSH_CAPTURE)
	find_package(Python3 REQUIRED COMPONENTS Interpreter)
	set(boss_tools "${CMAKE_SOURCE_DIR}/tools/boss_rush")
endif()
if(SSRIDERS_BOSS_RUSH_BANK)
	if(NOT SSRIDERS_DECOMPILED_DIR STREQUAL "${CMAKE_SOURCE_DIR}/src")
		message(FATAL_ERROR "A Boss Rush arena bank requires this checkout's exact game sources")
	endif()
	set(boss_generated "${CMAKE_CURRENT_BINARY_DIR}/boss_rush_bank.c")
	file(GLOB_RECURSE boss_source_inputs CONFIGURE_DEPENDS
		"${CMAKE_SOURCE_DIR}/src/*.c" "${CMAKE_SOURCE_DIR}/src/*.h"
		"${CMAKE_SOURCE_DIR}/console/*.c" "${CMAKE_SOURCE_DIR}/console/*.h"
		"${CMAKE_SOURCE_DIR}/runtime/*.c" "${CMAKE_SOURCE_DIR}/runtime/*.h")
	set(boss_partial)
	if(SSRIDERS_BOSS_RUSH_TEST_PARTIAL)
		list(APPEND boss_partial --test-partial)
	endif()
	add_custom_command(OUTPUT "${boss_generated}"
		COMMAND "${Python3_EXECUTABLE}" "${boss_tools}/bank.py"
			--root "${CMAKE_SOURCE_DIR}" ${boss_partial}
			embed "${SSRIDERS_BOSS_RUSH_BANK}" "${boss_generated}"
		DEPENDS "${SSRIDERS_BOSS_RUSH_BANK}" "${boss_tools}/bank.py" ${boss_source_inputs}
		VERBATIM)
	add_library(ssriders_boss_bank_data OBJECT "${boss_generated}")
	target_sources(ssriders_console_game PRIVATE $<TARGET_OBJECTS:ssriders_boss_bank_data>)
	target_compile_definitions(ssriders_console_game PRIVATE SSRIDERS_BOSS_BANK)
endif()
if(SSRIDERS_BOSS_RUSH_CAPTURE)
	if(CMAKE_CROSSCOMPILING OR SSRIDERS_DEVICE)
		message(FATAL_ERROR "Generate Boss Rush captures with a native developer build")
	endif()
	set(boss_fixture "${CMAKE_CURRENT_BINARY_DIR}/boss_rush_fixture.c")
	add_custom_command(OUTPUT "${boss_fixture}"
		COMMAND "${Python3_EXECUTABLE}" "${boss_tools}/capture_hooks.py"
			"${CMAKE_SOURCE_DIR}/console/bounty.c" "${boss_fixture}"
		DEPENDS "${boss_tools}/capture_hooks.py" "${CMAKE_SOURCE_DIR}/console/bounty.c"
		VERBATIM)
	set(boss_capture_sources ${SSRIDERS_CONSOLE_SOURCES})
	list(REMOVE_ITEM boss_capture_sources "${CMAKE_SOURCE_DIR}/console/bounty.c")
	add_library(ssriders_boss_capture_game STATIC ${SSRIDERS_GAME_SOURCES} ${boss_capture_sources} "${boss_fixture}")
	target_include_directories(ssriders_boss_capture_game PUBLIC runtime/include ${SSRIDERS_DECOMPILED_DIR} console
		PRIVATE runtime/src)
	target_compile_definitions(ssriders_boss_capture_game PUBLIC SSRIDERS_CONSOLE SSRIDERS_BOSS_CAPTURE
		SSRIDERS_VERSION="${SSRIDERS_CONSOLE_VERSION}")
	target_link_libraries(ssriders_boss_capture_game PUBLIC ssriders_runtime ssriders_sound ssriders_rom_set arcade_assets)
	if(MSVC)
		target_compile_options(ssriders_boss_capture_game PRIVATE /bigobj /wd4244 /wd4146)
	else()
		target_compile_options(ssriders_boss_capture_game PRIVATE -fno-strict-aliasing)
	endif()
	if(SSRIDERS_BOSS_RUSH_BANK)
		target_sources(ssriders_boss_capture_game PRIVATE $<TARGET_OBJECTS:ssriders_boss_bank_data>)
		target_compile_definitions(ssriders_boss_capture_game PRIVATE SSRIDERS_BOSS_BANK)
	endif()
	add_executable(ssriders_boss_capture "${boss_tools}/capture.c")
	target_link_libraries(ssriders_boss_capture PRIVATE ssriders_boss_capture_game)
	ssriders_console_files(ssriders_boss_capture)
endif()
