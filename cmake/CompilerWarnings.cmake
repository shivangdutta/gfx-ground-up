# Usage: gfx_enable_warnings(<target>)
# Warnings are on for our own targets only, never for FetchContent dependencies.
function(gfx_enable_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4)
  else()
    target_compile_options(${target} PRIVATE
      -Wall -Wextra -Wpedantic
      -Wshadow
      -Wconversion -Wsign-conversion
    )
  endif()
endfunction()
