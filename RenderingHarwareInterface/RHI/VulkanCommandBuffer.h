#pragma once

#include "ICommandBuffer.h"
#include <volk.h>
#include <vector>

class VulkanDevice;
class VulkanSwapchain;
class VulkanRenderPass;
class VulkanFramebuffer;
class VulkanPipeline;
class VulkanBuffer;
class VulkanCommandPool;

class VulkanCommandBuffer final : public ICommandBuffer {
public:
    VulkanCommandBuffer(VulkanDevice* device,
                        VulkanSwapchain* swapchain,
                        VulkanRenderPass* renderPass,
                        VulkanFramebuffer* framebuffer,
                        VulkanPipeline* pipeline,
                        VulkanBuffer* vertexBuffer,
                        VulkanCommandPool* commandPool,
                        std::uint32_t vertexCount);

    ~VulkanCommandBuffer() override = default;

    void Allocate(std::uint32_t count) override;
    void Reset(std::uint32_t frameIndex) override;
    void Record(std::uint32_t imageIndex) override;
    void Cleanup() override;

    const std::vector<VkCommandBuffer>& GetVkCommandBuffers() const { return buffers_; }

private:
    VulkanDevice* device_ = nullptr;
    VulkanSwapchain* swapchain_ = nullptr;
    VulkanRenderPass* renderPass_ = nullptr;
    VulkanFramebuffer* framebuffer_ = nullptr;
    VulkanPipeline* pipeline_ = nullptr;
    VulkanBuffer* vertexBuffer_ = nullptr;
    VulkanCommandPool* commandPool_ = nullptr;
    std::uint32_t vertexCount_ = 0;

    std::vector<VkCommandBuffer> buffers_;
};
