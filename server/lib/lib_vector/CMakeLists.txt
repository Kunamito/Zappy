cmake_minimum_required(VERSION 3.10)

project(libvector)

set(LIB_NAME libvector)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

set(SRC_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/get_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/compare_bytes.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/init_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/free_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/push_back_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/resize_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/pop_back_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vector_size.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/push_front_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/push_index_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/pop_front_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/pop_index_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/concat_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/quick_sort_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/index_of_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/filter_vector.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rem_duplicates_vector.c
)

add_library(${LIB_NAME} STATIC
    ${SRC_FILES}
)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/include/vector.h
    ${CMAKE_CURRENT_BINARY_DIR}/../include/vector.h
    COPYONLY
)

add_test(NAME <name> COMMAND <command> [<arg>...]
    [CONFIGURATIONS <config>...]
    [WORKING_DIRECTORY <dir>]
    [COMMAND_EXPAND_LISTS])

target_include_directories(${LIB_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# TESTS

set(TEST_NAME lib_vector_tests)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")

add_executable(${TEST_NAME})

target_include_directories(${TEST_NAME}
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_test(
 NAME ${TEST_NAME}
 COMMAND ${TEST_NAME}
)

target_sources(${TEST_NAME}
    PUBLIC
    ${SRC_FILES}
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/redirect.c
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/simple_tests.c
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/int_tests.c
)

target_link_libraries(
    ${TEST_NAME}
    PUBLIC
    criterion
)
