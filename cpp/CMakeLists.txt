cmake_minimum_required(VERSION 3.24)
project(ProblemSolvingTopics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-Wall -Wextra -Werror)

include(FetchContent)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
FetchContent_Declare(
  doctest
  URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.12.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(doctest)

add_library(algorithms INTERFACE)
target_include_directories(algorithms INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp)
add_executable(algorithms_tests ${TEST_SOURCES})
target_link_libraries(algorithms_tests PRIVATE algorithms doctest::doctest)
target_compile_options(algorithms_tests PRIVATE $<$<CXX_COMPILER_ID:GNU>:-Wno-array-bounds>)

enable_testing()
add_test(NAME algorithms_tests COMMAND algorithms_tests)

add_executable(contest_main contest/main.cpp)

file(GLOB STRESS_SUITES LIST_DIRECTORIES true ${CMAKE_CURRENT_SOURCE_DIR}/stress/*)
foreach(suite_dir ${STRESS_SUITES})
  if(IS_DIRECTORY ${suite_dir})
    get_filename_component(suite ${suite_dir} NAME)
    file(GLOB suite_sources ${suite_dir}/*.cpp)
    foreach(source ${suite_sources})
      get_filename_component(program ${source} NAME_WE)
      add_executable(stress_${suite}_${program} ${source})
      target_link_libraries(stress_${suite}_${program} PRIVATE algorithms)
      set_target_properties(stress_${suite}_${program} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/stress/${suite}
        OUTPUT_NAME ${program})
    endforeach()
  endif()
endforeach()
