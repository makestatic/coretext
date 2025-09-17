cmake_minimum_required(VERSION 4.0)

project(coretext
    VERSION 0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -s")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(SOURCES
    ./source/main.cc
    ./source/core.cc
    ./source/editor.cc
)

find_package(Curses REQUIRED)

add_executable(coretext ${SOURCES})

include(CTest)

add_executable(test_core test/test_core.cc source/core.cc)

add_test(NAME test_core COMMAND test_core)

target_link_libraries(coretext PRIVATE ${CURSES_LIBRARIES})

if(MSVC)
    target_compile_options(coretext PRIVATE /W4 /permissive-)
else()
    target_compile_options(coretext PRIVATE -Wall -Wextra -pedantic -Wshadow -Wconversion)
endif()

target_compile_definitions(coretext PRIVATE
    $<$<CONFIG:Debug>:DEBUG_BUILD>
)
