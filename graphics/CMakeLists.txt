cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME zappy_client)

project(${PROJECT_NAME})

set(RAYLIB_VERSION 5.5)
include(FetchContent)

# ImGui
find_package(imgui 1.91.3 QUIET)
if(NOT imgui_FOUND)
    message(STATUS "Getting Dear ImGui from Github")
    fetchcontent_declare(
    ImGui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.3
  )
    fetchcontent_makeavailable(imgui)
    add_library(
  imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_demo.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  )
    target_include_directories(imgui INTERFACE ${imgui_SOURCE_DIR})
else()
    message(STATUS "Using Local Dear ImGui library")
endif()


# Raylib
find_package(raylib 5.0 QUIET)
if(NOT raylib_FOUND)
    message(STATUS "Getting raylib from Github")
    fetchcontent_declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.0
  )
    fetchcontent_makeavailable(raylib)
else()
    message(STATUS "Using Local raylib library")
endif()

# Raylib cpp
find_package(raylib_cpp 5.0.2 QUIET)
if(NOT raylib_cpp_FOUND)
    message(STATUS "Getting raylib-cpp from Github")
    fetchcontent_declare(
    raylib_cpp
    GIT_REPOSITORY https://github.com/RobLoach/raylib-cpp.git
    GIT_TAG v5.0.2
  )
    fetchcontent_makeavailable(raylib_cpp)
else()
    message(STATUS "Using Local raylib-cpp library")
endif()

find_package(rlimgui QUIET)
if(NOT rlimgui_FOUND)
    message(STATUS "Getting rlImGui from Github")
    fetchcontent_declare(
  rlImGui
  GIT_REPOSITORY https://github.com/raylib-extras/rlImGui
  GIT_TAG c7303258e045b4698c3e0b930b71956b5bbe7dff
  )
    fetchcontent_makeavailable(rlimgui)
    add_library(rlimgui STATIC ${rlimgui_SOURCE_DIR}/rlImGui.cpp)
    target_include_directories(rlimgui INTERFACE ${rlimgui_SOURCE_DIR})
    target_link_libraries(rlimgui PRIVATE imgui raylib)
else()
    message(STATUS "Using Local rlimgui library")
endif()


set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(${PROJECT_NAME} VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

# set(CMAKE_CXX_FLAGS "-O3")
# set(CMAKE_CXX_FLAGS "-pg")
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME} PRIVATE
    src/main.cpp
    src/Client.cpp
    src/Logger.cpp
    src/Handlers.cpp
    src/Events.cpp
    src/utils/Vector.cpp
    src/graphical/Window.cpp
    src/graphical/Cam.cpp
    src/graphical/RayLibModel.cpp
    src/graphical/RayLibCube.cpp
    src/graphical/RayLibRectangle.cpp
    src/graphical/Core.cpp
    src/graphical/UI.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${CMAKE_DL_LIBS}
    imgui rlimgui raylib raylib_cpp
)

include(FetchContent)
fetchcontent_declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
fetchcontent_makeavailable(googletest)
enable_testing()

add_executable(
  tests_exe
  src/utils/Vector.cpp
  src/Logger.cpp

  tests/DataTests.cpp
  tests/MutextTests.cpp
  tests/ByteArrayTests.cpp
  tests/VectorTest.cpp
  tests/BufferTests.cpp
  tests/test.cpp
)

target_compile_options(tests_exe PRIVATE --coverage)

target_link_options(tests_exe PRIVATE --coverage)

target_link_libraries(
  tests_exe
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests_exe)
