cmake_minimum_required(VERSION 3.16)
project(Numbers32 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
add_library(numbers_model numbersmodel.cpp numbersmodel.h)
target_link_libraries(numbers_model PUBLIC Qt6::Core)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_add_executable(Numbers32 MACOSX_BUNDLE main.cpp numberswindow.cpp numberswindow.h)
target_link_libraries(Numbers32 PRIVATE numbers_model Qt6::Widgets)
set_target_properties(Numbers32 PROPERTIES MACOSX_BUNDLE_GUI_IDENTIFIER org.ooplabs.Numbers32)
