cmake_minimum_required(VERSION 3.20)
project(PixelQuest LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(../.deps/raylib-5.5 ray)
add_executable(PixelQuest main.cpp)
target_include_directories(PixelQuest PRIVATE ../.deps)
target_link_libraries(PixelQuest PRIVATE raylib curl)

configure_file(sunset.png sunset.png COPYONLY)
configure_file(world.json world.json COPYONLY)

configure_file(BeVietnamPro-Medium.ttf BeVietnamPro-Medium.ttf COPYONLY)
configure_file(../admin-dashboard/vi.json vi.json COPYONLY)
