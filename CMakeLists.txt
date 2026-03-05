cmake_minimum_required (VERSION 3.10)
project ("ProjectHotStuff")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include dependencies
include(CMake/Dependency.cmake)

include(CMake/SlangToGLSL.cmake)
#include(CMake/SlangToSpirv.cmake)

# Create glad as a library target
file(GLOB GLAD_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/Libs/glad/src/*.c")
add_library(glad STATIC ${GLAD_SOURCES})
target_include_directories(glad PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Libs/glad/include")

# Header-only Nuklear
add_library(nuklear INTERFACE)
target_include_directories(nuklear INTERFACE
	"${CMAKE_CURRENT_SOURCE_DIR}/Libs/nuklear"
)

# stb header-only
add_library(stb INTERFACE)
target_include_directories(stb INTERFACE
	"${CMAKE_CURRENT_SOURCE_DIR}/Libs/stb"
)

add_subdirectory ("Engine")
add_subdirectory ("ProjectHotStuff")
