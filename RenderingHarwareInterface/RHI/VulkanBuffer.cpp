#include "VulkanBuffer.h"
#include <stdexcept>
#include <cstring>

static uint32_t FindMemoryType(
    VkPhysicalDevice physicalDevice,
    uint32_t typeFilter,
    VkMemoryPropertyFlags properties)
{
    VkPhysicalDeviceMemoryProperties memProperties;
    vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);

    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
        if ((typeFilter & (1u << i)) &&
            (memProperties.memoryTypes[i].propertyFlags & properties) == properties)
        {
            return i;
        }
    }

    throw std::runtime_error("failed to find suitable memory type");
}

void VulkanBuffer::CreateVertexBuffer(VulkanDevice* device,
    const Vertex2DColor* data,
    std::size_t size)
{
    device_ = device;
    size_ = size;

    VkDevice vkDevice = device_->GetVkDevice();
    VkPhysicalDevice vkPhysical = device_->GetVkPhysicalDevice();

    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = size_;
    bufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    vkCreateBuffer(vkDevice, &bufferInfo, nullptr, &buffer_);

    VkMemoryRequirements memReq{};
    vkGetBufferMemoryRequirements(vkDevice, buffer_, &memReq);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memReq.size;
    allocInfo.memoryTypeIndex = FindMemoryType(
        vkPhysical,
        memReq.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
    );

    vkAllocateMemory(vkDevice, &allocInfo, nullptr, &memory_);
    vkBindBufferMemory(vkDevice, buffer_, memory_, 0);

    void* mapped = nullptr;
    vkMapMemory(vkDevice, memory_, 0, size_, 0, &mapped);
    std::memcpy(mapped, data, size_);
    vkUnmapMemory(vkDevice, memory_);
}


void VulkanBuffer::CreateUniformBuffer(VulkanDevice* device, VkDeviceSize size)
{
    device_ = device;
    size_ = size;

    VkDevice vkDevice = device_->GetVkDevice();
    VkPhysicalDevice vkPhysical = device_->GetVkPhysicalDevice();

    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = size_;
    bufferInfo.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(vkDevice, &bufferInfo, nullptr, &buffer_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create uniform buffer");
    }

    VkMemoryRequirements memReq{};
    vkGetBufferMemoryRequirements(vkDevice, buffer_, &memReq);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memReq.size;
    allocInfo.memoryTypeIndex = FindMemoryType(
        vkPhysical,
        memReq.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
    );

    if (vkAllocateMemory(vkDevice, &allocInfo, nullptr, &memory_) != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate uniform buffer memory");
    }

    vkBindBufferMemory(vkDevice, buffer_, memory_, 0);
}

void* VulkanBuffer::Map()
{
    if (!device_ || memory_ == VK_NULL_HANDLE)
        throw std::runtime_error("VulkanBuffer::Map: invalid buffer");

    VkDevice vkDevice = device_->GetVkDevice();
    void* data = nullptr;
    if (vkMapMemory(vkDevice, memory_, 0, size_, 0, &data) != VK_SUCCESS) {
        throw std::runtime_error("failed to map buffer memory");
    }
    return data;
}

void VulkanBuffer::Unmap()
{
    if (!device_ || memory_ == VK_NULL_HANDLE)
        return;

    VkDevice vkDevice = device_->GetVkDevice();
    vkUnmapMemory(vkDevice, memory_);
}

void VulkanBuffer::Cleanup()
{
    if (!device_)
        return;

    VkDevice vkDevice = device_->GetVkDevice();

    if (buffer_ != VK_NULL_HANDLE) {
        vkDestroyBuffer(vkDevice, buffer_, nullptr);
        buffer_ = VK_NULL_HANDLE;
    }

    if (memory_ != VK_NULL_HANDLE) {
        vkFreeMemory(vkDevice, memory_, nullptr);
        memory_ = VK_NULL_HANDLE;
    }

    size_ = 0;
}
