cmake_minimum_required(VERSION 3.10)

project(zappy_server)

add_subdirectory(lib/lib_vector)

set(CMAKE_C_COMPILER gcc)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})
set(INCLUDES_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(LIB_VECTOR_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lib/lib_vector/include)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -fPIC -O3")
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/lib)

add_executable(${PROJECT_NAME}
    src/main.c
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${INCLUDES_DIRECTORY}
        ${LIB_VECTOR_INCLUDE_DIR}
)

target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE
    libvector
)

add_custom_target(re
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
    COMMENT "Rebuilding the project"
)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g3")

add_custom_target(debug
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --config Debug
    COMMENT "Rebuilding the project in Debug mode"
)

add_custom_target(test
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --config Tests
    COMMENT "Rebuilding the project in Debug mode"
)

add_custom_target(doc
    COMMAND mkdir -p ${CMAKE_SOURCE_DIR}/doc
    COMMAND doxygen ${CMAKE_SOURCE_DIR}/doxygen_config.txt
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Generating documentation with Doxygen in doc folder"
)
