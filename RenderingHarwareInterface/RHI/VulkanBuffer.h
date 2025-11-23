#pragma once

#include "IBuffer.h"
#include "VulkanDevice.h"
#include <vulkan/vulkan.h>

class VulkanBuffer : public IBuffer {
public:
    VulkanBuffer() = default;
    ~VulkanBuffer() override = default;

    void CreateVertexBuffer(VulkanDevice* device,const Vertex2DColor* data,std::size_t size) override;

    void CreateUniformBuffer(VulkanDevice* device, VkDeviceSize size);

    void* Map();
    void Unmap();

    VkBuffer GetBuffer() const { return buffer_; }
    void Cleanup() override;

private:
    VulkanDevice* device_ = nullptr;
    VkBuffer buffer_ = VK_NULL_HANDLE;
    VkDeviceMemory memory_ = VK_NULL_HANDLE;
    VkDeviceSize size_ = 0;
};
