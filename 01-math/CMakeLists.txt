# Stage 01: math. Sources live in src/ (headers can sit next to them).
# Nothing is built until src/main.cpp exists.
file(GLOB_RECURSE MATH_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

if(MATH_SOURCES)
  add_executable(math_demo ${MATH_SOURCES})
  target_include_directories(math_demo PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
  target_link_libraries(math_demo PRIVATE glm::glm)
  gfx_enable_warnings(math_demo)
endif()
