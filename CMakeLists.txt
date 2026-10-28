cmake_minimum_required(VERSION 3.25)

project(magdalene-game LANGUAGES C CXX)

message("${CMAKE_CURRENT_LIST_DIR}/src/")

file(GLOB SOURCE_FILES "${CMAKE_CURRENT_LIST_DIR}/src/*.cpp")
file(GLOB HEADER_FILES "${CMAKE_CURRENT_LIST_DIR}/src/*.hpp")
list(APPEND SOURCE_FILES ${HEADER_FILES})
# i fucking hate this library
list(APPEND SOURCE_FILES "${CMAKE_CURRENT_LIST_DIR}/fuckglad/glad/src/gl.c")
add_executable(${PROJECT_NAME} ${SOURCE_FILES})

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

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE
        -fsanitize=memory,undefined
        -fsanitize-recover=memory
        -fno-omit-frame-pointer
        -fsanitize=signed-integer-overflow
        -fsanitize=unsigned-integer-overflow
        -fsanitize=bounds
        -fsanitize=null
        -O0
        -g
    )
    target_link_options(${PROJECT_NAME} PRIVATE
        -fsanitize=memory,undefined
        -fsanitize-recover=memory)
    target_link_libraries(${PROJECT_NAME} PRIVATE ubsan)
endif()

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
target_link_libraries(${PROJECT_NAME} PRIVATE spng::spng)

find_package(imgui REQUIRED)
if (NOT imgui_FOUND)
    message(FATAL_ERROR "imgui not found.")
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE imgui::imgui)

# fuck VIM for erasing these 5 lines for NO FUCKING REASON
# fuck VIM. all my homies hate VIM
find_package(boost_process REQUIRED)
if (NOT boost_process_FOUND)
    message(FATAL_ERROR "boost_process not found.")
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE boost_process)

find_package(boost_filesystem REQUIRED)
if (NOT boost_filesystem_FOUND)
    message(FATAL_ERROR "boost_filesystem not found.")
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE boost_filesystem)

find_package(RapidJSON REQUIRED)
if (NOT RapidJSON_FOUND)
    message(FATAL_ERROR "rapidjson not found.")
endif()
include_directories(${RAPIDJSON_INCLUDE_DIRS})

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
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
