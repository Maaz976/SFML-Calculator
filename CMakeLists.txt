cmake_minimum_required(VERSION 3.10)
project(Calculator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

# Add all your source files here
add_executable(calculator
    main.cpp
    buttons.cpp
    logic.cpp
)

target_link_libraries(calculator sfml-graphics sfml-window sfml-system)
