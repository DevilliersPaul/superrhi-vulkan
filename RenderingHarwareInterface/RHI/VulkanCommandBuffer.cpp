#include "VulkanCommandBuffer.h"

#include "VulkanDevice.h"
#include "VulkanSwapchain.h"
#include "VulkanRenderPass.h"
#include "VulkanFramebuffer.h"
#include "VulkanPipeline.h"
#include "VulkanBuffer.h"
#include "VulkanCommandPool.h"

#include <stdexcept>
#include <array>


VulkanCommandBuffer::VulkanCommandBuffer(
    VulkanDevice* device,
    VulkanSwapchain* swapchain,
    VulkanRenderPass* renderPass,
    VulkanFramebuffer* framebuffer,
    VulkanPipeline* pipeline,
    VulkanBuffer* vertexBuffer,
    VulkanCommandPool* commandPool,
    std::uint32_t vertexCount)
    : device_(device)
    , swapchain_(swapchain)
    , renderPass_(renderPass)
    , framebuffer_(framebuffer)
    , pipeline_(pipeline)
    , vertexBuffer_(vertexBuffer)
    , commandPool_(commandPool)
    , vertexCount_(vertexCount)
{
}

void VulkanCommandBuffer::Allocate(std::uint32_t count)
{
    if (!device_ || !commandPool_) {
        throw std::runtime_error("VulkanCommandBuffer::Allocate: device or commandPool is null");
    }

    VkDevice vkDevice = device_->GetVkDevice();
    VkCommandPool vkPool = commandPool_->GetVkCommandPool();

    buffers_.resize(count);

    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool = vkPool;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = count;

    if (vkAllocateCommandBuffers(vkDevice, &allocInfo, buffers_.data()) != VK_SUCCESS) {
        throw std::runtime_error("VulkanCommandBuffer: failed to allocate command buffers");
    }
}

void VulkanCommandBuffer::Reset(std::uint32_t frameIndex)
{
    if (frameIndex >= buffers_.size()) {
        throw std::runtime_error("VulkanCommandBuffer::Reset: invalid frameIndex");
    }

    VkCommandBuffer cmd = buffers_[frameIndex];
    vkResetCommandBuffer(cmd, 0);
}

void VulkanCommandBuffer::Record(std::uint32_t imageIndex)
{
    if (imageIndex >= buffers_.size()) {
        throw std::runtime_error("VulkanCommandBuffer::Record: invalid imageIndex");
    }

    VkCommandBuffer cmd = buffers_[imageIndex];

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    if (vkBeginCommandBuffer(cmd, &beginInfo) != VK_SUCCESS) {
        throw std::runtime_error("VulkanCommandBuffer: failed to begin recording command buffer");
    }

    VkRenderPassBeginInfo rpInfo{};
    rpInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    rpInfo.renderPass = renderPass_->GetVkRenderPass();
    rpInfo.framebuffer = framebuffer_->GetFramebuffer(imageIndex);
    rpInfo.renderArea.offset = { 0, 0 };
    rpInfo.renderArea.extent = swapchain_->GetExtent();

    std::array<VkClearValue, 2> clears{};
    clears[0].color = { {0.0f, 0.0f, 0.0f, 1.0f} };
    clears[1].depthStencil = { 1.0f, 0 };
    rpInfo.clearValueCount = 2;
    rpInfo.pClearValues = clears.data();


    vkCmdBeginRenderPass(cmd, &rpInfo, VK_SUBPASS_CONTENTS_INLINE);

    VkExtent2D extent = swapchain_->GetExtent();

    VkViewport viewport{};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(extent.width);
    viewport.height = static_cast<float>(extent.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    vkCmdSetViewport(cmd, 0, 1, &viewport);

    VkRect2D scissor{};
    scissor.offset = { 0, 0 };
    scissor.extent = extent;
    vkCmdSetScissor(cmd, 0, 1, &scissor);

    vkCmdBindPipeline(
        cmd,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipeline_->GetVkPipeline()
    );

    VkBuffer vb = vertexBuffer_->GetBuffer();
    VkDeviceSize offsets[] = { 0 };
    vkCmdBindVertexBuffers(cmd, 0, 1, &vb, offsets);

    VkDescriptorSet set = pipeline_->GetDescriptorSet(imageIndex);
    VkPipelineLayout layout = pipeline_->GetPipelineLayout();

    vkCmdBindDescriptorSets(cmd,VK_PIPELINE_BIND_POINT_GRAPHICS,
                            layout,0,1,&set,0,nullptr);

    vkCmdDraw(cmd, vertexCount_, 1, 0, 0);

    vkCmdEndRenderPass(cmd);

    if (vkEndCommandBuffer(cmd) != VK_SUCCESS) {
        throw std::runtime_error("VulkanCommandBuffer: failed to record command buffer");
    }
}


void VulkanCommandBuffer::Cleanup()
{
    if (!device_ || buffers_.empty())
        return;

    VkDevice vkDevice = device_->GetVkDevice();
    VkCommandPool vkPool = commandPool_->GetVkCommandPool();

    vkFreeCommandBuffers(
        vkDevice,
        vkPool,
        static_cast<std::uint32_t>(buffers_.size()),
        buffers_.data()
    );

    buffers_.clear();
}
