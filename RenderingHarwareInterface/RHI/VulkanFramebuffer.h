#pragma once

#include "IFramebuffer.h"
#include "VulkanDevice.h"
#include "VulkanSwapchain.h"
#include "VulkanRenderPass.h"

#include <vector>
#include <vulkan/vulkan.h>

class VulkanFramebuffer final : public IFramebuffer {
public:
    VulkanFramebuffer(VulkanDevice* device,
        VulkanSwapchain* swapchain,
        VulkanRenderPass* renderPass)
        : device_(device), swapchain_(swapchain), renderPass_(renderPass) {
    }

    ~VulkanFramebuffer() override = default;

    void Create() override;
    void Cleanup() override;

    const std::vector<VkFramebuffer>& GetFramebuffers() const { return framebuffers_; }
    VkFramebuffer GetFramebuffer(uint32_t index) const { return framebuffers_.at(index);}


private:
    VulkanDevice* device_ = nullptr;
    VulkanSwapchain* swapchain_ = nullptr;
    VulkanRenderPass* renderPass_ = nullptr;

    std::vector<VkFramebuffer> framebuffers_;
    std::vector<VkImage> depthImages_;
    std::vector<VkDeviceMemory> depthMemories_;
    std::vector<VkImageView> depthImageViews_;

};
