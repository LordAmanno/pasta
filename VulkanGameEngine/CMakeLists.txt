cmake_minimum_required(VERSION 3.20)
project(VulkanGameEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add global definitions for Vulkan platform
add_compile_definitions(VK_USE_PLATFORM_WIN32_KHR)
add_compile_definitions(NOMINMAX)

include(FetchContent)

# 1. Fetch Vulkan Headers (so we don't need SDK installed)
FetchContent_Declare(
    VulkanHeaders
    GIT_REPOSITORY https://github.com/KhronosGroup/Vulkan-Headers.git
    GIT_TAG v1.3.275
)
FetchContent_MakeAvailable(VulkanHeaders)

# 2. Fetch volk (Dynamic loader, so we don't need vulkan-1.lib from SDK)
FetchContent_Declare(
    volk
    GIT_REPOSITORY https://github.com/zeux/volk.git
    GIT_TAG master
)
FetchContent_MakeAvailable(volk)

# 3. Fetch GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.8
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
# set(GLFW_VULKAN_STATIC ON CACHE BOOL "" FORCE) # Let GLFW load Vulkan dynamically if needed
FetchContent_MakeAvailable(glfw)

# 4. Fetch vk-bootstrap (Simplifies Vulkan initialization)
FetchContent_Declare(
    vk-bootstrap
    GIT_REPOSITORY https://github.com/charles-lunarg/vk-bootstrap.git
    GIT_TAG v0.7
)
FetchContent_MakeAvailable(vk-bootstrap)

add_executable(VulkanGameEngine src/main.cpp src/Engine.cpp)

# Link volk and GLFW. Note: We do NOT link Vulkan::Vulkan anymore.
target_link_libraries(VulkanGameEngine PRIVATE volk glfw vk-bootstrap)
# Include headers from our fetched content
target_include_directories(VulkanGameEngine PRIVATE 
    ${volk_SOURCE_DIR}
    ${VulkanHeaders_SOURCE_DIR}/include
)

# Define VK_NO_PROTOTYPES so we can use volk
target_compile_definitions(VulkanGameEngine PRIVATE VK_NO_PROTOTYPES)
