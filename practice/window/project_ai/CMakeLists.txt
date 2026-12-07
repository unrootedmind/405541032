cmake_minimum_required(VERSION 3.16)
project(ElectroLab VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ELECTROLAB_BUILD_GUI "Build the Qt GUI application" ON)
option(ELECTROLAB_BUILD_TESTS "Build the Qt-independent acceptance tests" ON)
option(ELECTROLAB_WERROR "Treat compiler warnings as errors" OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---- Core library (header-only, no Qt) -------------------------------------
add_library(electrolab_core INTERFACE)
target_include_directories(electrolab_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(electrolab_core INTERFACE cxx_std_17)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.1)
  target_link_libraries(electrolab_core INTERFACE stdc++fs)
endif()

function(electrolab_set_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    if(ELECTROLAB_WERROR)
      target_compile_options(${target} PRIVATE /WX)
    endif()
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -pedantic)
    if(ELECTROLAB_WERROR)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()

# ---- Tests ------------------------------------------------------------------
if(ELECTROLAB_BUILD_TESTS)
  enable_testing()
  add_executable(electrolab_tests tests/test.cpp)
  target_link_libraries(electrolab_tests PRIVATE electrolab_core)
  electrolab_set_warnings(electrolab_tests)
  add_test(NAME acceptance COMMAND electrolab_tests)
endif()

# ---- Qt GUI -----------------------------------------------------------------
if(ELECTROLAB_BUILD_GUI)
  find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
  find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

  set(CMAKE_AUTOMOC ON)

  add_executable(electrolab
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.hpp
    src/schematicwidget.cpp
    src/schematicwidget.hpp)
  target_link_libraries(electrolab PRIVATE electrolab_core Qt${QT_VERSION_MAJOR}::Widgets)
  electrolab_set_warnings(electrolab)
  if(WIN32)
    set_target_properties(electrolab PROPERTIES WIN32_EXECUTABLE ON)
  endif()
endif()
