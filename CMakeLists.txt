cmake_minimum_required(VERSION 3.25)

project(magdalene-game LANGUAGES C CXX)
add_library(magdalene-engine STATIC
    "${CMAKE_CURRENT_LIST_DIR}/src/Renderer.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/Surface.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/Utils.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/Window.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/Renderer.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/Surface.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/Utils.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/Window.hpp"
)
target_include_directories(magdalene-engine PUBLIC "${CMAKE_CURRENT_LIST_DIR}/src")

target_compile_definitions(magdalene-engine PRIVATE _DEBUG=1)
target_compile_options(magdalene-engine PRIVATE -fno-strict-aliasing -fwrapv)
target_compile_options(magdalene-engine PRIVATE -O0 -g)

set_target_properties(magdalene-engine PROPERTIES
  CXX_STANDARD 23
  CXX_STANDARD_REQUIRED ON
  CXX_EXTENSIONS OFF
)

message("${CMAKE_CURRENT_LIST_DIR}/src/")

add_executable(${PROJECT_NAME} ${SOURCE_FILES}
    "${CMAKE_CURRENT_LIST_DIR}/src/main.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/fuckglad/glad/src/gl.c"
)

include_directories("${CMAKE_CURRENT_LIST_DIR}/src")
include_directories("${CMAKE_CURRENT_LIST_DIR}/fuckglad/glad/include")

target_compile_definitions(${PROJECT_NAME} PRIVATE _DEBUG=1)
target_compile_options(${PROJECT_NAME} PRIVATE -fno-strict-aliasing -fwrapv)
target_compile_options(${PROJECT_NAME} PRIVATE -O0 -g)

set_target_properties(${PROJECT_NAME} PROPERTIES
  CXX_STANDARD 23
  CXX_STANDARD_REQUIRED ON
  CXX_EXTENSIONS OFF
)

target_link_libraries(${PROJECT_NAME} PRIVATE magdalene-engine)

include(FetchContent)
include(ExternalProject)

# our OWN fucking find commands are listed in the vendor directory for #
# YOUR convenience, package devs. lazy FUCKS
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake/modules")

find_package(OpenAL REQUIRED)
if (NOT OPENAL_FOUND)
	message(FATAL_ERROR "OpenAL not found.")
endif()
include_directories(${OPENAL_INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE ${OPENAL_LIBRARY})

find_package(ALUT REQUIRED)
if (NOT ALUT_FOUND)
    message(FATAL_ERROR "ALUT not found.")
endif()
include_directories(${ALUT_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${ALUT_LIBRARIES})

find_package(SPNG REQUIRED)
if (NOT spng_FOUND)
    message(FATAL_ERROR "spng not found.")
endif()
target_link_libraries(magdalene-engine PRIVATE spng::spng)

find_package(imgui REQUIRED)
if (NOT imgui_FOUND)
    message(FATAL_ERROR "imgui not found.")
endif()
target_link_libraries(magdalene-engine PRIVATE imgui::imgui)

# fuck VIM for erasing these 5 lines for NO FUCKING REASON
# fuck VIM. all my homies hate VIM
find_package(boost_process REQUIRED)
if (NOT boost_process_FOUND)
    message(FATAL_ERROR "boost_process not found.")
endif()
target_link_libraries(magdalene-engine PRIVATE boost_process)

find_package(boost_filesystem REQUIRED)
if (NOT boost_filesystem_FOUND)
    message(FATAL_ERROR "boost_filesystem not found.")
endif()
target_link_libraries(magdalene-engine PRIVATE boost_filesystem)

find_package(glm REQUIRED)
if (NOT glm_FOUND)
    message(FATAL_ERROR "glm not found.")
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE glm::glm)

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
