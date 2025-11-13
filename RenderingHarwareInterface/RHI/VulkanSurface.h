#pragma once
#include "ISurface.h"
#include "VulkanInstance.h"
#include <volk.h> 

class VulkanSurface final : public ISurface {
public:
    VulkanSurface() = default;
    ~VulkanSurface() override = default;

    void Create(IInstance* instance, GLFWwindow* window) override;
    void Cleanup() override;

    VkSurfaceKHR GetVkSurface() { return surface_; }

private:
    VulkanInstance* instance_ = nullptr;   
    VkSurfaceKHR    surface_ = VK_NULL_HANDLE;
};
