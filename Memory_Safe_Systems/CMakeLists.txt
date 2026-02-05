cmake_minimum_required(VERSION 3.15)
project(MemorySafetyTool C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -pedantic -g -O2")

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Source files
file(GLOB SOURCES "src/*.c")
list(REMOVE_ITEM SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c")

# Create library
add_library(memory_safety ${SOURCES})

# Create executable
add_executable(memory-safety-tool src/main.c)
target_link_libraries(memory-safety-tool memory_safety)

# Test programs
file(GLOB TEST_SOURCES "tests/vulnerable_programs/*.c")
foreach(test_source ${TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
endforeach()

# Install
install(TARGETS memory-safety-tool DESTINATION bin)