cmake_minimum_required(VERSION 3.20)

project(ftxui_test)

set(CMAKE_CXX_STANDARD 17)

find_package(ftxui REQUIRED)

add_executable(main main.cpp
        File.cpp
        File.h)

target_link_libraries(main
        PRIVATE ftxui::screen
        PRIVATE ftxui::dom
        PRIVATE ftxui::component
)