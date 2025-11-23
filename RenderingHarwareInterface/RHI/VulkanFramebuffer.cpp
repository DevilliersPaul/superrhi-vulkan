#include "VulkanFramebuffer.h"

#include <stdexcept>

static uint32_t FindMemoryType(
    VkPhysicalDevice physicalDevice,
    uint32_t typeFilter,
    VkMemoryPropertyFlags properties)
{
    VkPhysicalDeviceMemoryProperties memProperties;
    vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);

    for (uint32_t i = 0; i < memProperties.memoryTypeCount; ++i) {
        if ((typeFilter & (1u << i)) &&
            (memProperties.memoryTypes[i].propertyFlags & properties) == properties)
        {
            return i;
        }
    }

    throw std::runtime_error("failed to find suitable memory type");
}

void VulkanFramebuffer::Create() {
    VkDevice vkDevice = device_->GetVkDevice();
    VkPhysicalDevice phys = device_->GetVkPhysicalDevice();
    VkExtent2D extent = swapchain_->GetExtent();
    VkRenderPass renderPass = renderPass_->GetVkRenderPass();
    auto& imageViews = swapchain_->GetImageViews();

    framebuffers_.resize(imageViews.size());
    depthImages_.resize(imageViews.size());
    depthMemories_.resize(imageViews.size());
    depthImageViews_.resize(imageViews.size());

    VkFormat depthFormat = VK_FORMAT_D32_SFLOAT;

    for (size_t i = 0; i < imageViews.size(); ++i) {
        VkImageCreateInfo imgInfo{};
        imgInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        imgInfo.imageType = VK_IMAGE_TYPE_2D;
        imgInfo.format = depthFormat;
        imgInfo.extent.width = extent.width;
        imgInfo.extent.height = extent.height;
        imgInfo.extent.depth = 1;
        imgInfo.mipLevels = 1;
        imgInfo.arrayLayers = 1;
        imgInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        imgInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        imgInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        imgInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        imgInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

        if (vkCreateImage(vkDevice, &imgInfo, nullptr, &depthImages_[i]) != VK_SUCCESS) {
            throw std::runtime_error("failed to create depth image");
        }

        VkMemoryRequirements memReq{};
        vkGetImageMemoryRequirements(vkDevice, depthImages_[i], &memReq);

        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memReq.size;
        allocInfo.memoryTypeIndex = FindMemoryType(
            phys,
            memReq.memoryTypeBits,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
        );

        if (vkAllocateMemory(vkDevice, &allocInfo, nullptr, &depthMemories_[i]) != VK_SUCCESS) {
            throw std::runtime_error("failed to allocate depth image memory");
        }

        vkBindImageMemory(vkDevice, depthImages_[i], depthMemories_[i], 0);

        VkImageViewCreateInfo viewInfo{};
        viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        viewInfo.image = depthImages_[i];
        viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        viewInfo.format = depthFormat;
        viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        viewInfo.subresourceRange.baseMipLevel = 0;
        viewInfo.subresourceRange.levelCount = 1;
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.layerCount = 1;

        if (vkCreateImageView(vkDevice, &viewInfo, nullptr, &depthImageViews_[i]) != VK_SUCCESS) {
            throw std::runtime_error("failed to create depth image view");
        }

        VkImageView attachments[2] = { imageViews[i], depthImageViews_[i] };

        VkFramebufferCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        createInfo.renderPass = renderPass;
        createInfo.attachmentCount = 2;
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

    for (auto view : depthImageViews_) {
        vkDestroyImageView(vkDevice, view, nullptr);
    }
    depthImageViews_.clear();

    for (size_t i = 0; i < depthImages_.size(); ++i) {
        if (depthImages_[i] != VK_NULL_HANDLE) {
            vkDestroyImage(vkDevice, depthImages_[i], nullptr);
        }
        if (depthMemories_[i] != VK_NULL_HANDLE) {
            vkFreeMemory(vkDevice, depthMemories_[i], nullptr);
        }
    }
    depthImages_.clear();
    depthMemories_.clear();
}
