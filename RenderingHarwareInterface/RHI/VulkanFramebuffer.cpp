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

        VkFramebufferCreateInfo ci{};
        ci.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        ci.renderPass = renderPass;
        ci.attachmentCount = 1;
        ci.pAttachments = attachments;
        ci.width = extent.width;
        ci.height = extent.height;
        ci.layers = 1;

        if (vkCreateFramebuffer(vkDevice, &ci, nullptr, &framebuffers_[i]) != VK_SUCCESS) {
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
