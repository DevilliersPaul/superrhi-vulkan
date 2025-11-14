#include "VulkanFramebuffer.h"

#include <stdexcept>

void VulkanFramebuffer::Create() {
    VkDevice   vkDevice = device_->GetVkDevice();
    VkExtent2D extent = swapchain_->GetExtent();
    VkRenderPass renderPass = renderPass_->GetVkRenderPass();
    auto& imageViews = swapchain_->GetImageViews();

    framebuffers_.resize(imageViews.size());

    for (size_t i = 0; i < imageViews.size(); ++i) {
        VkImageView attachments[] = { imageViews[i] };

        VkFramebufferCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        createInfo.renderPass = renderPass;
        createInfo.attachmentCount = 1;
        createInfo.pAttachments = attachments;
        createInfo.width = extent.width;
        createInfo.height = extent.height;
        createInfo.layers = 1;

        if (vkCreateFramebuffer(vkDevice, &createInfo, nullptr, &framebuffers_[i]) != VK_SUCCESS) {
            throw std::runtime_error("failed to create framebuffer");
        }
    }
}

void VulkanFramebuffer::Cleanup() {
    VkDevice vkDevice = device_->GetVkDevice();

    for (auto fb : framebuffers_) {
        vkDestroyFramebuffer(vkDevice, fb, nullptr);
    }
    framebuffers_.clear();
}
