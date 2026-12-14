# Name:        CMakeLists.txt
# Description: build of the Sunset Riders runtime and its development tools
# Version:     0.7.0
# Created:     22-11-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos
cmake_minimum_required(VERSION 3.20)
project(ssriders VERSION 1.0.5 LANGUAGES C CXX)    # (the port's release: Sunset Riders Most Wanted Edition's OPTIONS shows it)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Every executable lands in build/bin (SSRIDERS_BIN_DIR), whatever the generator or configuration
set(SSRIDERS_BIN_DIR ${CMAKE_SOURCE_DIR}/build/bin CACHE PATH "Where the executables go")
foreach(config IN ITEMS "" _DEBUG _RELEASE _RELWITHDEBINFO _MINSIZEREL)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY${config} ${SSRIDERS_BIN_DIR})
endforeach()

# Release by default: unoptimised, the game's C does not keep its pace on a slow machine. (A generator of several
# configurations takes the one --config names)
get_property(SSRIDERS_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT SSRIDERS_MULTI_CONFIG AND NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "The build's type" FORCE)
endif()

# The packages a player downloads carry SDL inside the window port, built from its own source: the package is the
# executable alone, no library beside it
option(SSRIDERS_STATIC_SDL "Build SDL from its source into the window port" OFF)

# The devices (ports/PLAN.md D): the Nintendo Switch with devkitPro's toolchain, Android with the NDK's, iOS with
# Xcode's generator, Anbernic's H700 with ports/anbernic/zig_aarch64.cmake. A device builds the games alone, from the
# assets pack its package carries (ports/devices.cmake)
option(SSRIDERS_ANBERNIC "Build for Anbernic's H700 handhelds (ports/anbernic/anbernic.cmake)" OFF)
if(NINTENDO_SWITCH OR CMAKE_SYSTEM_NAME STREQUAL "NintendoSwitch")
	set(SSRIDERS_SWITCH ON)
elseif(ANDROID)
	set(SSRIDERS_ANDROID ON)
elseif(CMAKE_SYSTEM_NAME STREQUAL "iOS")
	set(SSRIDERS_IOS ON)
endif()
if(SSRIDERS_SWITCH OR SSRIDERS_ANDROID OR SSRIDERS_IOS OR SSRIDERS_ANBERNIC)
	set(SSRIDERS_DEVICE ON)
endif()

if(MSVC)
	add_compile_options(/W3 /utf-8)
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
	# with SSRIDERS_STATIC_SDL the C runtime goes inside the executables too: they need no Visual C++ redistributable
	# on the player's machine (set before the first library: every one of them with the same runtime)
	if(SSRIDERS_STATIC_SDL)
		set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
		set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)    # (SDL's targets too)
	endif()
endif()

# The board as the program sees it, its video (runtime/src/video.c: the K052109's layers, the K053244/K053245's
# sprites and the K053251, as MAME draws them), its sound chips and the control scripts
add_library(ssriders_runtime STATIC
	runtime/src/machine.c
	runtime/src/video.c
	runtime/src/sound.c
	runtime/src/k053260.c
	runtime/src/ym2151.c
	runtime/src/script.c
	runtime/src/game_data.c
	runtime/src/inflate.c
)
target_include_directories(ssriders_runtime PUBLIC runtime/include PRIVATE runtime/src)

# The ROM set's reader: only the development tools open the ROM
add_library(ssriders_rom_set STATIC runtime/src/rom_set.c)
target_link_libraries(ssriders_rom_set PUBLIC ssriders_runtime)
target_include_directories(ssriders_rom_set PRIVATE runtime/src)

# The Z80 sound program decompiled to C (src/sound/, tools/decompile_sound.py), compiled on its own as an object
# library
file(GLOB SSRIDERS_SOUND_PROGRAM CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/sound/*.c)
if(SSRIDERS_SOUND_PROGRAM)
	add_library(ssriders_sound_program OBJECT ${SSRIDERS_SOUND_PROGRAM})
	target_include_directories(ssriders_sound_program PRIVATE runtime/include ${CMAKE_SOURCE_DIR}/src/sound)
	if(MSVC)
		# (labels the structurer leaves unused, and the Z80's 8-bit values in narrower variables, as The Simpsons')
		target_compile_options(ssriders_sound_program PRIVATE /wd4102 /wd4244)
	endif()

	# The game's own sound board: that program on its timing model and the board's chips (runtime/src/sound_cpu.c,
	# sound_board.c, ssriders/sound_board.h; the YM2151 and the K053260 are ssriders_runtime's), as The Simpsons'
	# simpsons_sound
	add_library(ssriders_sound STATIC runtime/src/sound_cpu.c runtime/src/sound_board.c
		$<TARGET_OBJECTS:ssriders_sound_program>)
	target_include_directories(ssriders_sound PUBLIC runtime/include PRIVATE runtime/src ${CMAKE_SOURCE_DIR}/src/sound)
	target_link_libraries(ssriders_sound PUBLIC ssriders_runtime)

	# A development tool: the sound board alone on the commands kref wrote (kref --sound-commands), into a WAV and a
	# frame's hashes (runtime/src/sound_run.c). It reads the ROM set
	if(NOT SSRIDERS_DEVICE)
		add_executable(ssriders_sound_run runtime/src/sound_run.c)
		target_link_libraries(ssriders_sound_run PRIVATE ssriders_sound ssriders_rom_set)
	endif()
endif()

# The game: the decompiled 68000 program (src/, tools/decompile.py; SSRIDERS_DECOMPILED_DIR picks another copy) on
# its runtime (runtime/src/game_program.c: the frame, the interrupts, the TRAPs, the tables it reads by name), with
# the sound board, on the assets alone (game/assets.h: assets.c the program's data, assets_graphics.c the tiles,
# the sprites and the EEPROM, from PNG sheets (png.c), assets_sound.c the samples and the sound program's data,
# music.c its music from MIDI files; assets_pack.c over the shared module, tools/core/runtime/assets, loads them whole
# from the folder, from the pack or from the ROM set through assets_layout.c, and writes the pack).
# ports/headless runs it with no screen, a script's controls and a hash a frame, as kref writes them; its
# --assets-check reads the ROM set to compare the assets with it, and ssriders_assets_check compares the folder's
# pack with the ROM set's
set(SSRIDERS_DECOMPILED_DIR ${CMAKE_SOURCE_DIR}/src CACHE PATH "The game's C (tools/decompile.py)")
file(GLOB SSRIDERS_DECOMPILED CONFIGURE_DEPENDS ${SSRIDERS_DECOMPILED_DIR}/*.c ${SSRIDERS_DECOMPILED_DIR}/*/*.c)
list(FILTER SSRIDERS_DECOMPILED EXCLUDE REGEX "/sound/[^/]*\.c$")    # (the sound program's, tools/decompile_sound.py)
if(SSRIDERS_DECOMPILED AND TARGET ssriders_sound)
	include(${CMAKE_SOURCE_DIR}/tools/core/runtime/assets/assets.cmake)
	add_library(ssriders_game STATIC runtime/src/game_program.c runtime/src/assets.c runtime/src/assets_graphics.c
		runtime/src/assets_sound.c runtime/src/music.c runtime/src/png.c runtime/src/tasks.c runtime/src/game.c
		runtime/src/assets_pack.c runtime/src/assets_layout.c ${SSRIDERS_DECOMPILED})
	target_include_directories(ssriders_game PUBLIC runtime/include ${SSRIDERS_DECOMPILED_DIR} PRIVATE runtime/src)
	# (the ROM set's reader is the game's first run too: the assets straight from the set, through the layout)
	target_link_libraries(ssriders_game PUBLIC ssriders_runtime ssriders_sound ssriders_rom_set arcade_assets)
	if(MSVC)
		target_compile_options(ssriders_game PRIVATE /bigobj /wd4244 /wd4146)
	else()
		target_compile_options(ssriders_game PRIVATE -fno-strict-aliasing)
	endif()

	if(NOT SSRIDERS_DEVICE)
		add_executable(ssriders_game_headless ports/headless/main.c)
		target_link_libraries(ssriders_game_headless PRIVATE ssriders_game ssriders_rom_set)
	endif()

	# The assets pack's check (ports/headless/assets_check.c): the folder's pack and the ROM set's the same, byte for
	# byte; and the writer of runtime/src/assets_layout.c (--write-layout)
	if(NOT SSRIDERS_DEVICE)
		add_executable(ssriders_assets_check ports/headless/assets_check.c)
		target_include_directories(ssriders_assets_check PRIVATE runtime/src)
		target_link_libraries(ssriders_assets_check PRIVATE ssriders_game arcade_assets_tool)
	endif()

	# The game in a window (ports/sdl). SDL 3, one version on every platform that has it (ports/PLAN.md): from the
	# system, or on Windows its development package for Visual C++ unpacked in build/downloads/sdl3, a library beside
	# the executable; or, with SSRIDERS_STATIC_SDL, SDL built from its own source into the executable (its release's
	# source archive by its hash, the one in build/downloads/sdl3-source where it is there)
	set(SSRIDERS_SDL_VERSION 3.4.20)
	set(SSRIDERS_SDL_SHA256 f3bb06f55bed9557227a700af2ea62e49497ebdf58037732a731a5fb3ef8581f)
	set(SSRIDERS_SDL_ARCHIVE SDL3-${SSRIDERS_SDL_VERSION}.tar.gz)
	if(SSRIDERS_DEVICE)
		# (a device's SDL and its games: ports/devices.cmake, after the console's targets)
		set(SDL3_FOUND FALSE)
	elseif(SSRIDERS_STATIC_SDL)
		set(SSRIDERS_SDL_URL
			https://github.com/libsdl-org/SDL/releases/download/release-${SSRIDERS_SDL_VERSION}/${SSRIDERS_SDL_ARCHIVE})
		if(EXISTS ${CMAKE_SOURCE_DIR}/build/downloads/sdl3-source/${SSRIDERS_SDL_ARCHIVE})
			set(SSRIDERS_SDL_URL ${CMAKE_SOURCE_DIR}/build/downloads/sdl3-source/${SSRIDERS_SDL_ARCHIVE})
		endif()
		include(FetchContent)
		FetchContent_Declare(SDL3 URL ${SSRIDERS_SDL_URL} URL_HASH SHA256=${SSRIDERS_SDL_SHA256})
		set(SDL_SHARED OFF CACHE BOOL "" FORCE)
		set(SDL_STATIC ON CACHE BOOL "" FORCE)
		set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
		FetchContent_MakeAvailable(SDL3)
		set(SSRIDERS_SDL SDL3::SDL3-static)
		set(SDL3_FOUND TRUE)
	else()
		set(SSRIDERS_SDL3_UNPACKED "")
		if(WIN32)
			file(GLOB SSRIDERS_SDL3_UNPACKED ${CMAKE_SOURCE_DIR}/build/downloads/sdl3/SDL3-*/cmake)
		endif()
		find_package(SDL3 CONFIG QUIET HINTS ${SSRIDERS_SDL3_UNPACKED})
		set(SSRIDERS_SDL SDL3::SDL3)
	endif()

	if(SDL3_FOUND)
		# SDL_GameControllerDB (ports/sdl/controllerdb, zlib License): the community's mappings of game controllers,
		# this platform's lines inside the executable, for the controllers SDL does not know of by itself
		if(APPLE)
			set(SSRIDERS_CONTROLLER_PLATFORM "Mac OS X")
		elseif(WIN32)
			set(SSRIDERS_CONTROLLER_PLATFORM "Windows")
		else()
			set(SSRIDERS_CONTROLLER_PLATFORM "Linux")
		endif()
		set(SSRIDERS_CONTROLLER_DB_C ${CMAKE_BINARY_DIR}/controller_db.c)
		add_custom_command(OUTPUT ${SSRIDERS_CONTROLLER_DB_C}
			COMMAND ${CMAKE_COMMAND} -DDB=${CMAKE_SOURCE_DIR}/ports/sdl/controllerdb/gamecontrollerdb.txt
				"-DPLATFORM=${SSRIDERS_CONTROLLER_PLATFORM}" -DOUT=${SSRIDERS_CONTROLLER_DB_C}
				-P ${CMAKE_SOURCE_DIR}/ports/sdl/controllerdb/embed.cmake
			DEPENDS ${CMAKE_SOURCE_DIR}/ports/sdl/controllerdb/gamecontrollerdb.txt
				${CMAKE_SOURCE_DIR}/ports/sdl/controllerdb/embed.cmake
			COMMENT "SDL_GameControllerDB's mappings for ${SSRIDERS_CONTROLLER_PLATFORM}"
			VERBATIM)
		add_library(ssriders_controller_db STATIC ${SSRIDERS_CONTROLLER_DB_C})
		target_compile_definitions(ssriders_controller_db INTERFACE SSRIDERS_CONTROLLER_DB)

		# A ROM set packed by 7-Zip (ports/sdl/rom_set_7z.c), with the LZMA SDK's 7z decoder (ports/sdl/lzma, public
		# domain)
		file(GLOB SSRIDERS_LZMA CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/ports/sdl/lzma/*.c)
		add_library(ssriders_7z STATIC ports/sdl/rom_set_7z.c ${SSRIDERS_LZMA})
		target_compile_definitions(ssriders_7z PRIVATE Z7_EXTRACT_ONLY)
		target_include_directories(ssriders_7z PUBLIC ports/sdl)

		# Its first run makes the assets pack from the player's ROM set (ports/sdl/first_run.c, ssriders_rom_set), its
		# window written with Kenney Mini (CC0, ports/sdl/font), a picture beside the executable
		add_executable(ssriders WIN32 MACOSX_BUNDLE ports/sdl/main.c ports/sdl/first_run.c ports/sdl/letters.c
			ports/sdl/controls.c ports/sdl/font/font.bmp)
		target_link_libraries(ssriders PRIVATE ssriders_game ssriders_rom_set ssriders_7z ssriders_controller_db
			${SSRIDERS_SDL})
		set_source_files_properties(ports/sdl/font/font.bmp PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
		if(NOT APPLE)
			add_custom_command(TARGET ssriders POST_BUILD
				COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/ports/sdl/font/font.bmp
					$<TARGET_FILE_DIR:ssriders>)
		else()
			# (first_run.c's app_folder: the folder a translocated .app was put in, CoreFoundation's URLs)
			target_link_libraries(ssriders PRIVATE "-framework CoreFoundation")
		endif()
		if(UNIX AND NOT APPLE)
			target_link_libraries(ssriders PRIVATE m)
		endif()
		if(WIN32 AND NOT SSRIDERS_STATIC_SDL)
			add_custom_command(TARGET ssriders POST_BUILD
				COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:ssriders>)
		endif()

		# the executable's icon on Windows, which SDL gives the window too: SSRIDERS_PC_ICON, a picture of the player's
		# own; else the port's (ports/sdl/icon/ssriders.ico, tools/make_icon.py); else one made of Sebas's picture
		# (local/, never committed). A picture is made an .ico as CMake configures (again when it changes)
		set(SSRIDERS_PC_ICON "" CACHE FILEPATH "The executable's icon on Windows: a picture of the player's own")
		if(WIN32)
			set(SSRIDERS_ICON_PICTURE "${SSRIDERS_PC_ICON}")
			set(SSRIDERS_ICON_FILE ${CMAKE_SOURCE_DIR}/ports/sdl/icon/ssriders.ico)
			if(NOT SSRIDERS_ICON_PICTURE AND NOT EXISTS ${SSRIDERS_ICON_FILE})
				set(SSRIDERS_ICON_PICTURE ${CMAKE_SOURCE_DIR}/local/icon_cormano.png)
			endif()
			if(EXISTS "${SSRIDERS_ICON_PICTURE}")
				set(SSRIDERS_ICON_FILE ${CMAKE_BINARY_DIR}/icon/own_icon.ico)
				find_package(Python3 COMPONENTS Interpreter)
				if(Python3_FOUND)
					execute_process(COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/make_icon.py
						--ico ${SSRIDERS_ICON_PICTURE} ${SSRIDERS_ICON_FILE} RESULT_VARIABLE SSRIDERS_ICON_MADE)
					set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${SSRIDERS_ICON_PICTURE})
				endif()
				if(NOT Python3_FOUND OR NOT SSRIDERS_ICON_MADE EQUAL 0)
					message(WARNING "${SSRIDERS_ICON_PICTURE} could not be made an icon (tools/make_icon.py --ico)")
					set(SSRIDERS_ICON_FILE "")
				endif()
			endif()
			if(EXISTS "${SSRIDERS_ICON_FILE}")
				file(WRITE ${CMAKE_BINARY_DIR}/icon/ssriders_icon.rc
					"// the executable's icon (CMakeLists.txt)\n1 ICON \"${SSRIDERS_ICON_FILE}\"\n")
				target_sources(ssriders PRIVATE ${CMAKE_BINARY_DIR}/icon/ssriders_icon.rc)
				message(STATUS "The executable's icon: ${SSRIDERS_ICON_FILE}")
			endif()
		endif()
	elseif(NOT SSRIDERS_DEVICE)
		message(STATUS "No SDL 3: the window port (ssriders) is not built")
	endif()
endif()

find_package(Python3 COMPONENTS Interpreter)

# The reference tools: the original program on MAME's cores (tools/core/konami/reference). The sound board is
# ksound_053260's (MAME's Z80 at 8 MHz, its K053260 and ymfm's YM2151 at 3.579545 MHz, routed as tmnt2.cpp's
# ssriders does), and its video is kvideo_053245's (MAME's K052109, K053244/K053245 and K053251, drawn as tmnt2.cpp
# draws ssriders'). The game's own video (runtime/src/video.c) is compared with it through the picture hashes
# (kref --video-hashes against ssriders_game_headless --video-hashes: tools/check_scenarios.py --video), not inside
# kref (K_GAME_VIDEO OFF: its --video-check is TMNT's still), kref does not read its assets (game/assets.h has only the
# program's data so far: ssriders_game_headless --assets-check compares it), and the board has an EEPROM instead of
# DIP switches
option(SSRIDERS_REFERENCE_TOOLS "Build the MAME-based reference tools" ON)
if(SSRIDERS_REFERENCE_TOOLS AND NOT SSRIDERS_DEVICE)
	if(NOT Python3_FOUND)
		message(FATAL_ERROR "The reference tools need Python 3 (MAME's 68000 core is written by m68000gen.py)")
	endif()
	set(K_GAME_RUNTIME ssriders_rom_set)
	set(K_BOARD ssriders)
	set(K_VIDEO_CHIPS 053245)
	set(K_GAME_VIDEO OFF)
	# kref --graphics-uses: the reference's chips mark what they draw, with the work RAM's mode, the attract mode's
	# step, the game's scene and its step, and the stage at each use (tools/graphics_subjects.py)
	set(K_GRAPHICS_KEY 0x104001 0x104003 0x104005 0x104007 0x104300)
	set(K_SOUND_CHIPS 053260)
	set(K_SOUND_DEFINITIONS K_SOUND_CPU_CLOCK=SSRIDERS_SOUND_CPU_CLOCK
		K_MIX_FM0_LEFT=1.0f K_MIX_FM0_RIGHT=0.0f K_MIX_FM1_LEFT=0.0f K_MIX_FM1_RIGHT=1.0f K_MIX_PCM=0.7f)
	set(K_GAME_ASSETS OFF)
	# kref --timing frames, which the game's hashes compare with: instructions take no time, and the frames come
	# where the program waits (ssriders/frame.h). A kref built with it runs that way unless --timing cycles says
	# otherwise, and the scenarios' other measures (the code they run, the graphics they show) are at the board's
	# pace: so it is OFF by default, and ON in a build of its own, with its SSRIDERS_BIN_DIR
	option(SSRIDERS_FRAME_TIMING "Build kref with --timing frames, its default then (ssriders/frame.h)" OFF)
	set(K_GAME_FRAME_WAIT ${SSRIDERS_FRAME_TIMING})
	# (the boot waits for the test switch too: ssriders_frame_idle_at)
	set(K_SEVERAL_FRAME_WAITS ON)
	set(K_GAME_DIP OFF)
	# kref --sound-timing build/sound/timing.txt --sound-board-check FILE: the game's own sound board beside MAME's
	# under the same timing model, frame by frame. The check runs without the
	# game's assets, on ksound_053260's timing model for a Z80 with a clock of its own. OFF by default, as a kref
	# without src/sound/ has no board to compare
	option(SSRIDERS_SOUND_BOARD_CHECK "Link the game's own sound board into kref (--sound-board-check)" OFF)
	if(SSRIDERS_SOUND_BOARD_CHECK AND TARGET ssriders_sound)
		set(K_GAME_SOUND ssriders_sound)
	endif()
	include(${CMAKE_SOURCE_DIR}/tools/core/konami/reference/reference.cmake)
endif()

# The console version (console/PLAN.md), built from the arcade's targets above
include(${CMAKE_SOURCE_DIR}/console/console.cmake)

# The computers' names and icons (ports/PLAN.md C; Windows' icon is the window's block's): on macOS the .apps
# "Sunset Riders Arcade" and "Sunset Riders Most Wanted Edition" with the port's .icns (tools/make_icon.py) in their Resources, on Linux
# the .png beside the games (their package's installer takes it: ports/linux). The packages' other names for Linux are
# the CI's and ports/raspberrypi's
if(TARGET ssriders AND CMAKE_SYSTEM_NAME STREQUAL "Darwin")
	set_target_properties(ssriders PROPERTIES OUTPUT_NAME "Sunset Riders Arcade"
		MACOSX_BUNDLE_BUNDLE_NAME "Sunset Riders Arcade"
		MACOSX_BUNDLE_GUI_IDENTIFIER io.github.cheviman.sunset-riders-arcade)
	set(SSRIDERS_APPS ssriders)
	if(TARGET ssriders_console)
		set_target_properties(ssriders_console PROPERTIES OUTPUT_NAME "Sunset Riders Most Wanted Edition"
			MACOSX_BUNDLE_BUNDLE_NAME "Sunset Riders Most Wanted Edition" MACOSX_BUNDLE_GUI_IDENTIFIER io.github.cheviman.sunset-riders)
		target_link_libraries(ssriders_console PRIVATE objc)    # (main.c's mac_full_screen: the window's NSWindow)
		list(APPEND SSRIDERS_APPS ssriders_console)
	endif()
	foreach(app IN LISTS SSRIDERS_APPS)
		set_target_properties(${app} PROPERTIES MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
			MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION})
		if(EXISTS ${CMAKE_SOURCE_DIR}/ports/sdl/icon/ssriders.icns)
			target_sources(${app} PRIVATE ports/sdl/icon/ssriders.icns)
			set_source_files_properties(ports/sdl/icon/ssriders.icns PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
			set_target_properties(${app} PROPERTIES MACOSX_BUNDLE_ICON_FILE ssriders.icns)
		endif()
	endforeach()
elseif(TARGET ssriders AND CMAKE_SYSTEM_NAME STREQUAL "Linux"
		AND EXISTS ${CMAKE_SOURCE_DIR}/ports/sdl/icon/ssriders.png)
	add_custom_command(TARGET ssriders POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/ports/sdl/icon/ssriders.png
			$<TARGET_FILE_DIR:ssriders>)
endif()

# The Windows package (ssriders_package): what a player downloads, build/package/ssriders-windows-x64.zip, a folder
# ssriders with Sunset Riders Arcade.exe and Sunset Riders Most Wanted Edition.exe, the console version (SDL and the C runtime inside
# them), the pictures they read beside them (font.bmp, input_prompts.bmp, chevimanports.bmp), the package's README.txt
# and recomplauncher.json (docs/package: how RecompLauncher sets the game up, starts it and shows its settings), the
# project's LICENSE.txt, and licenses/ with the terms of what is in it or what it follows:
# MAME's and ymfm's (the board's video and sound), arcade-lan's (the LAN game, where there is one), SDL's,
# SDL_GameControllerDB's and Kenney's. Nothing of the ROM set: the game takes its assets out of the player's on its
# first run
if(WIN32 AND SSRIDERS_STATIC_SDL AND TARGET ssriders_console)
	set(SSRIDERS_PACKAGE_DIR ${CMAKE_SOURCE_DIR}/build/package)
	set(SSRIDERS_PACKAGE_NAME ssriders-windows-x64)
	set(SSRIDERS_PACKED ${SSRIDERS_PACKAGE_DIR}/ssriders)
	set(SSRIDERS_PACKED_LAN "")    # (arcade-lan's terms, where the console has its LAN game)
	if(TARGET arcade_lan)
		set(SSRIDERS_PACKED_LAN COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/lan/LICENSE
			${SSRIDERS_PACKED}/licenses/arcade-lan.txt)
	endif()
	file(MAKE_DIRECTORY ${SSRIDERS_PACKAGE_DIR})
	add_custom_target(ssriders_package
		COMMAND ${CMAKE_COMMAND} -E rm -rf ${SSRIDERS_PACKED} ${SSRIDERS_PACKAGE_DIR}/${SSRIDERS_PACKAGE_NAME}.zip
		COMMAND ${CMAKE_COMMAND} -E make_directory ${SSRIDERS_PACKED}/licenses
		COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:ssriders> "${SSRIDERS_PACKED}/Sunset Riders Arcade.exe"
		COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:ssriders_console> "${SSRIDERS_PACKED}/Sunset Riders Most Wanted Edition.exe"
		COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/ports/sdl/font/font.bmp
			${CMAKE_SOURCE_DIR}/ports/sdl/prompts/input_prompts.bmp ${CMAKE_SOURCE_DIR}/console/art/chevimanports.bmp
			${SSRIDERS_PACKED}
		COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/docs/package/README.txt ${SSRIDERS_PACKED}/README.txt
		COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/docs/package/recomplauncher.json
			${SSRIDERS_PACKED}/recomplauncher.json
		COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/LICENSE ${SSRIDERS_PACKED}/LICENSE.txt
		COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/docs/package/licenses/MAME.txt
			${SSRIDERS_PACKED}/licenses/MAME.txt
		COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/tools/core/konami/reference/ymfm/LICENSE
			${SSRIDERS_PACKED}/licenses/ymfm.txt
		${SSRIDERS_PACKED_LAN}
		COMMAND ${CMAKE_COMMAND} -E copy ${sdl3_SOURCE_DIR}/LICENSE.txt ${SSRIDERS_PACKED}/licenses/SDL3.txt
		COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/ports/sdl/controllerdb/LICENSE
			${SSRIDERS_PACKED}/licenses/SDL_GameControllerDB.txt
		COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/ports/sdl/font/License.txt
			${SSRIDERS_PACKED}/licenses/Kenney-Mini.txt
		COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/ports/sdl/prompts/License.txt
			${SSRIDERS_PACKED}/licenses/Kenney-Input-Prompts.txt
		COMMAND ${CMAKE_COMMAND} -E tar cf ${SSRIDERS_PACKAGE_NAME}.zip --format=zip ssriders
		WORKING_DIRECTORY ${SSRIDERS_PACKAGE_DIR}
		DEPENDS ssriders ssriders_console
		COMMENT "Packing Sunset Riders Arcade and Sunset Riders Most Wanted Edition: build/package/${SSRIDERS_PACKAGE_NAME}.zip"
		VERBATIM)
endif()

# The devices' branches built on a computer (ports/device_check.cmake)
option(SSRIDERS_DEVICE_CHECK "Build the window ports as a device's, to check them with no device" OFF)
include(${CMAKE_SOURCE_DIR}/ports/device_check.cmake)

# The devices' games (ports/devices.cmake)
include(${CMAKE_SOURCE_DIR}/ports/devices.cmake)

# The computers' tools that make the devices' files on the player's computer (ports/makers.cmake)
include(${CMAKE_SOURCE_DIR}/ports/makers.cmake)
