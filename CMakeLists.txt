cmake_minimum_required(VERSION 3.20)
project(aoc CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # lets clangd/VS Code see your flags

add_compile_options(-Wall -Wextra -Wno-sign-compare -fsanitize=address,undefined)
add_link_options(-fsanitize=address,undefined)

# One executable per solution file: <year>/day_N.cpp -> target <year>_day_N
# Puzzle inputs live in inputs/<year>/day_N.txt (gitignored)
file(GLOB SOLUTIONS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/[0-9][0-9][0-9][0-9]/*.cpp)
foreach(src ${SOLUTIONS})
  get_filename_component(name ${src} NAME_WE)
  get_filename_component(dir ${src} DIRECTORY)
  get_filename_component(year ${dir} NAME)
  set(target ${year}_${name})

  add_executable(${target} ${src})
  set_target_properties(${target} PROPERTIES
    OUTPUT_NAME ${name}
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${year})
  target_include_directories(${target} PRIVATE ${CMAKE_SOURCE_DIR}/include)
  target_compile_definitions(${target} PRIVATE
    AOC_YEAR="${year}"
    AOC_INPUT_DIR="${CMAKE_SOURCE_DIR}/inputs")

  add_custom_target(run-${target}
    COMMAND ${target}
    DEPENDS ${target} USES_TERMINAL)
endforeach()
