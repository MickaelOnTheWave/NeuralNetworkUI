cmake_minimum_required(VERSION 3.15)

project(NeuralNetworkUi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6Widgets REQUIRED)

add_subdirectory(libs)

file(GLOB sources "src/*")

qt_add_executable(NeuralNetworkUi MANUAL_FINALIZATION ${sources})

target_link_libraries (NeuralNetworkUi PRIVATE Qt6::Widgets BasicToolsLib QtToolsLib fann)

qt_finalize_executable(NeuralNetworkUi)
