cmake_minimum_required(VERSION 3.29)
project(display_test)

set(CMAKE_CXX_STANDARD 20)

add_executable(mono_vlsb_test
        test_main_mono_vlsb.cpp
        mono_vlsb_test.cpp
        mono_vlsb_test.h
        ../src/framebuf.cpp
        ../src/mono_vlsb.cpp
)

target_include_directories(mono_vlsb_test  PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ../include
)

add_executable(mono_hlsb_test
        test_main_mono_hlsb.cpp
        mono_hlsb_test.cpp
        mono_hlsb_test.h
        ../src/framebuf.cpp
        ../src/mono_horiz.cpp
)

target_include_directories(mono_hlsb_test  PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ../include
)
