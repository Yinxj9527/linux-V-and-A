cmake_minimum_required(VERSION 3.16)
project(h264lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET libavformat libavcodec libavutil)

add_executable(media_info src/media_info.cpp)
target_link_libraries(media_info PRIVATE PkgConfig::FFMPEG)
target_compile_options(media_info PRIVATE -Wall -Wextra -Wpedantic)
