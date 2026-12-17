cmake_minimum_required(VERSION 3.16)
project(xteink_kindle_remote_tests CXX)

# The firmware builds as gnu++2a; the protocol header must also stay valid C++17.
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 20)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(kindle_remote_tests
  hid_descriptor.cpp
  protocol_test.cpp
  report_map_test.cpp
  buttons_test.cpp)
target_include_directories(kindle_remote_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src/kindle_remote)
target_compile_options(kindle_remote_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_link_libraries(kindle_remote_tests PRIVATE GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(kindle_remote_tests)
