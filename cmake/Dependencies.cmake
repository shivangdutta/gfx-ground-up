include(FetchContent)

# All dependencies are pinned to a commit hash (tag noted in the comment).
# Later stages add GLFW, glad, Vulkan SDK / VMA, ImGui here.

# glm: used in stage 01 only to cross-check my own math against a reference.
FetchContent_Declare(glm
  GIT_REPOSITORY https://github.com/g-truc/glm.git
  GIT_TAG        0af55ccecd98d4e5a8d1fad7de25ba429d60e863 # 1.0.1
)
FetchContent_MakeAvailable(glm)
