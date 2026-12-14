cmake_minimum_required(VERSION 3.25)

project(magdalene-game LANGUAGES C CXX)

add_subdirectory("../magdalene" "${CMAKE_BINARY_DIR}/magdalene")
add_executable(${PROJECT_NAME} ${SOURCE_FILES}
    "${CMAKE_CURRENT_LIST_DIR}/src/main.cpp"
    src/Player.hpp
    src/Player.cpp
)

target_compile_definitions(${PROJECT_NAME} PRIVATE _DEBUG=1)
target_compile_options(${PROJECT_NAME} PRIVATE -fno-strict-aliasing -fwrapv)
target_compile_options(${PROJECT_NAME} PRIVATE -O0 -g)

set_target_properties(${PROJECT_NAME} PROPERTIES
  CXX_STANDARD 23
  CXX_STANDARD_REQUIRED ON
  CXX_EXTENSIONS OFF
)

target_link_libraries(${PROJECT_NAME} PRIVATE magdalene-engine)

include_directories(magdalene-game "${CMAKE_CURRENT_LIST_DIR}/fuckglad/glad/include")

find_package(glm REQUIRED)
if (NOT glm_FOUND)
    message(FATAL_ERROR "glm not found.")
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE glm::glm)

find_package(OpenAL REQUIRED)
if (NOT OPENAL_FOUND)
    message(FATAL_ERROR "OpenAL not found.")
endif()
include_directories(${OPENAL_INCLUDE_DIR})
target_link_libraries(magdalene-engine PRIVATE ${OPENAL_LIBRARY})

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules")

find_package(ALUT MODULE REQUIRED)
if (NOT ALUT_FOUND)
    message(FATAL_ERROR "ALUT not found.")
endif()
include_directories(${ALUT_INCLUDE_DIRS})
target_link_libraries(magdalene-engine PRIVATE ${ALUT_LIBRARIES})

find_package(SPNG REQUIRED)
if (NOT spng_FOUND)
    message(FATAL_ERROR "spng not found.")
endif()
target_link_libraries(magdalene-engine PRIVATE spng::spng)

if (NOT TARGET glfw)
    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_PROGRESS TRUE
    )
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(glfw)
endif()
target_link_libraries(magdalene-engine PRIVATE glfw)
