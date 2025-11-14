#pragma once

#include "IRenderPass.h"
#include "VulkanDevice.h"
#include "VulkanSwapchain.h"

#include <vulkan/vulkan.h>

class VulkanRenderPass final : public IRenderPass {
public:
    VulkanRenderPass(VulkanDevice* device, VulkanSwapchain* swapchain): device_(device), swapchain_(swapchain) {}

    ~VulkanRenderPass() override = default;

    void Create() override;
    void Cleanup() override;

    VkRenderPass GetVkRenderPass() const { return renderPass_; }

private:
    VulkanDevice* device_ = nullptr;
    VulkanSwapchain* swapchain_ = nullptr;

    VkRenderPass renderPass_ = VK_NULL_HANDLE;
};
