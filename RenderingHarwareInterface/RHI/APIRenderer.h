#pragma once

#include "IInstance.h"
#include "ISurface.h"

enum class RenderAPI {
    VULKAN
};

struct GLFWwindow;     
class VulkanInstance;
class VulkanSurface;
class VulkanDevice;  
class VulkanSwapchain;
class VulkanRenderPass;
class VulkanFramebuffer;
class VulkanPipeline;


class APIRenderer {
public:
    void Init(RenderAPI api);
    void Poll();
    bool ShouldClose() const;
    void Shutdown();

private:
    RenderAPI api_ = RenderAPI::VULKAN;

    GLFWwindow* window_ = nullptr;
    VulkanInstance* instance_ = nullptr;
    VulkanSurface* surface_ = nullptr;
    VulkanDevice* device_ = nullptr;
    VulkanSwapchain* swapchain_ = nullptr;
    VulkanRenderPass* renderPass_ = nullptr;
    VulkanFramebuffer* framebuffer_ = nullptr;
    VulkanPipeline* pipeline_ = nullptr;
};
