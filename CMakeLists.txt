cmake_minimum_required(VERSION 3.20)
project(library_inventory LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(ENABLE_SANITIZERS "Check memory and undefined behavior" OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
  if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
  endif()
endif()

add_library(library_core src/book.cpp src/inventory.cpp src/csv.cpp src/number.cpp
  src/files.cpp src/display.cpp src/console.cpp)
target_include_directories(library_core PUBLIC include)
add_executable(library_inventory src/main.cpp)
target_link_libraries(library_inventory PRIVATE library_core)

include(CTest)
if(BUILD_TESTING)
  include(FetchContent)
  # Fixed revision from Google's CMake quickstart; no moving branch dependency.
  FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
  add_executable(library_tests tests/book_test.cpp tests/inventory_test.cpp
    tests/csv_test.cpp tests/number_test.cpp tests/files_test.cpp tests/display_test.cpp
    tests/console_test.cpp)
  target_link_libraries(library_tests PRIVATE library_core GTest::gtest_main)
  include(GoogleTest)
  gtest_discover_tests(library_tests)
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  add_test(NAME ApplicationIntegration
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_test.py
      $<TARGET_FILE:library_inventory>)
endif()
