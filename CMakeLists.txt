# copy paste section
cmake_minimum_required(VERSION 3.13)  # CMake version check
project(
    membrane
    VERSION 0.1.0.1
    LANGUAGES C
)

# config
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/../build/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/../build/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/../build/bin)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(DEBUG)
    set(CMAKE_C_FLAGS_DEBUG "-fsanitize=address -g -O0")
endif()
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_C_FLAGS_RELEASE "-O3")
endif()
find_package(SQLite3 3.54.1)
#end copy paste

# deps
# build

add_executable(main src/main)
target_link_libraries(main PRIVATE SQLite3::SQLite3)
target_link_libraries(main PRIVATE readline)
