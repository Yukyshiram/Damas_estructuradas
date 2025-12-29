cmake_minimum_required(VERSION 3.20)
project(damas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(damas
  src/main.cpp
  src/engine.cpp
  src/ui.cpp
  src/scores.cpp
)
target_include_directories(damas PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(damas PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)