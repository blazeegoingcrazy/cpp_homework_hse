cmake_minimum_required(VERSION 3.16)

project(geometry CXX)

# Prefer C++23, fall back to C++20 (the minimum this project requires)
if("cxx_std_23" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
  set(CMAKE_CXX_STANDARD 23)
else()
  set(CMAKE_CXX_STANDARD 20)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(WITH_ASAN "Build with AddressSanitizer" OFF)

if(WITH_ASAN)
  set(SANITIZE_COMPILE_OPT -fsanitize=address -fno-omit-frame-pointer)
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  # GTest 1.15 trips -Wcharacter-conversion on newer clang (char8_t printing);
  # its own build promotes warnings to errors
  foreach(_t IN ITEMS gtest gtest_main gmock gmock_main)
    target_compile_options(${_t} PRIVATE -Wno-character-conversion)
  endforeach()
endif()

# Implementation may live in geometry.hpp or be split into src/*.cpp;
# geometry.hpp is the umbrella header the tests include
file(GLOB GEOMETRY_IMPL_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
if(GEOMETRY_IMPL_SOURCES)
  add_library(geometry_impl STATIC ${GEOMETRY_IMPL_SOURCES})
  target_include_directories(geometry_impl PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
  if(WITH_ASAN)
    target_compile_options(geometry_impl PRIVATE ${SANITIZE_COMPILE_OPT})
  endif()
else()
  add_library(geometry_impl INTERFACE)
  target_include_directories(geometry_impl INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
endif()

include(GoogleTest)

enable_testing()

function(apply_asan_flags target)
  if(NOT WITH_ASAN)
    return()
  endif()
  target_compile_options(${target} PRIVATE ${SANITIZE_COMPILE_OPT})
  target_link_options(${target} PRIVATE -fsanitize=address)
endfunction()

function(add_geometry_test name source)
  add_executable(${name} ${source})
  target_link_libraries(${name} PRIVATE geometry_impl GTest::gtest_main GTest::gtest)
  # The heavy fuzzing/funny suites are built without ASan (same as the
  # course platform) to keep the instrumented runs fast
  if(WITH_ASAN AND NOT name MATCHES "fuzzing|funny")
    apply_asan_flags(${name})
  endif()
  if(APPLE AND WITH_ASAN)
    set(_gtest_props PROPERTIES TIMEOUT 60 ENVIRONMENT "ASAN_OPTIONS=detect_leaks=1")
  else()
    set(_gtest_props PROPERTIES TIMEOUT 60)
  endif()
  gtest_discover_tests(${name} ${_gtest_props})
endfunction()

add_geometry_test(test_geometry tests/public_test.cpp)
add_geometry_test(test_geometry_internal tests/internal/test.cpp)
add_geometry_test(test_geometry_fuzzing tests/internal/fuzzing/test.cpp)
add_geometry_test(test_geometry_funny tests/internal/funny/test.cpp)
add_geometry_test(test_geometry_playground tests/playground.cpp)

target_compile_definitions(test_geometry_internal PRIVATE
  GEOMETRY_ALGO_TESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/internal/algo_test")
