cmake_minimum_required(VERSION 3.25)
project(gfx_ground_up LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # clangd / editor tooling

# Single-config generators (Makefiles, Ninja): default to Debug for learning.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(Dependencies)

# One folder per stage. A stage is only built once its folder has a CMakeLists.txt,
# so adding a new stage is: create the folder, add the CMakeLists.txt, re-run cmake.
set(GFX_STAGES
  01-math
  02-rasterizer
  03-opengl
)
foreach(stage IN LISTS GFX_STAGES)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${stage}/CMakeLists.txt")
    add_subdirectory(${stage})
  endif()
endforeach()
