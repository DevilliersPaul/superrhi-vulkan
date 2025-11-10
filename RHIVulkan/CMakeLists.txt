cmake_minimum_required(VERSION 3.31)
project(vulkanTest)
add_executable(vulkanTest main.cpp)

include(CPM.cmake)

# Dependencies
find_package(Vulkan REQUIRED)

set(GLFW_BUILD_DOCS     OFF CACHE BOOL "")
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "")
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "")

CPMAddPackage(URL "https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.zip" NAME glfw)
CPMAddPackage(URL "https://github.com/zeux/volk/archive/refs/tags/1.4.304.zip" NAME volk)

target_compile_definitions(vulkanTest PUBLIC VK_NO_PROTOTYPES VULKAN_HPP_NO_STRUCT_CONSTRUCTORS GLFW_INCLUDE_VULKAN)
target_link_libraries     (vulkanTest PUBLIC Vulkan::Headers volk glfw)
target_compile_features   (vulkanTest PRIVATE cxx_std_20)