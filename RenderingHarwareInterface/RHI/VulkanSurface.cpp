#define GLFW_INCLUDE_VULKAN
#include "VulkanSurface.h"
#include <stdexcept>    
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

void VulkanSurface::Create(IInstance* instance, GLFWwindow* window) {
    instance_ = &static_cast<VulkanInstance&>(*instance);
    VkInstance vkInstance = instance_->GetVkInstance();

    if (glfwCreateWindowSurface(vkInstance, window, nullptr, &surface_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create window surface");
    }
}

void VulkanSurface::Cleanup() {
    if (surface_) {
        vkDestroySurfaceKHR(instance_->GetVkInstance(), surface_, nullptr);
        surface_ = VK_NULL_HANDLE;
    }
    instance_ = nullptr;
}
