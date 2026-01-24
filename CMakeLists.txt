cmake_minimum_required(VERSION 3.16)
project(SRB1_SDL2 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2_PKG sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED SDL2_image)

add_executable(${PROJECT_NAME} 
	src/main.c
	src/object.c
	src/SDL2/main.c
)

target_compile_options(${PROJECT_NAME} PRIVATE
	-g
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_IMAGE_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${SDL2_LIBRARIES}
    ${SDL2_IMAGE_LIBRARIES}
)

message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "C standard: ${CMAKE_C_STANDARD}")