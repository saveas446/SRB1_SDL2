cmake_minimum_required(VERSION 3.16)
# Build the game itself
project(SRB1_SDL2 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2_PKG sdl2)

add_executable(SRB1_SDL2 
	src/geo.c
	src/main.c
	src/object.c
	
	#Object behaviours
	src/obj_earless.c
	
	#Backend
	SDL2/main.c
)

target_compile_options(SRB1_SDL2 PRIVATE
	-g
)

target_include_directories(SRB1_SDL2 PRIVATE ${SDL2_INCLUDE_DIRS})

target_link_libraries(SRB1_SDL2 PRIVATE SDL2 SDL2main)

message(STATUS "Project: ${PROJECT_NAME}")

# Build the level editor
project(SceneEdit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(SceneEdit
    src/scenedit/editor.cpp
	src/scenedit/geoedit.ui
)

target_compile_options(SceneEdit PRIVATE
	-Wwrite-strings
)

target_link_libraries(SceneEdit PRIVATE Qt6::Widgets)

message(STATUS "Project: ${PROJECT_NAME}")