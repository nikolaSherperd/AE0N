cmake_minimum_required(VERSION 3.16)
project(AEON VERSION 0.1.0 LANGUAGES C)

option(AEON_BUILD_TESTS "Build AEON tests" ON)
option(AEON_ENABLE_OPENMP "Enable OpenMP acceleration when available" ON)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(aeon
    src/aeon.c
    src/graph.c
    src/memory.c
    src/reasoning.c
    src/storage.c
    src/query.c
    src/runtime.c
)
target_include_directories(aeon PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(aeon PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

if(MSVC)
    target_compile_options(aeon PRIVATE /W4)
else()
    target_compile_options(aeon PRIVATE -Wall -Wextra -Wpedantic)
    target_link_libraries(aeon PUBLIC m)
endif()

if(AEON_ENABLE_OPENMP)
    find_package(OpenMP QUIET)
    if(OpenMP_C_FOUND)
        target_link_libraries(aeon PUBLIC OpenMP::OpenMP_C)
        target_compile_definitions(aeon PUBLIC AEON_HAVE_OPENMP=1)
    endif()
endif()

add_executable(aeon_demo examples/demo.c)
target_link_libraries(aeon_demo PRIVATE aeon)

if(AEON_BUILD_TESTS)
    enable_testing()
    add_executable(aeon_tests tests/test_aeon.c)
    target_link_libraries(aeon_tests PRIVATE aeon)
    add_test(NAME aeon_tests COMMAND aeon_tests)
endif()

install(TARGETS aeon aeon_demo)
install(DIRECTORY include/ DESTINATION include)
