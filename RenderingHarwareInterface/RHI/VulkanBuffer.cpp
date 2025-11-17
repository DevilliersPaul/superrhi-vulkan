#include "VulkanBuffer.h"
#include "VulkanDevice.h"   
#include "IDevice.h"        

#include <stdexcept>
#include <cstring>          

void VulkanBuffer::CreateVertexBuffer(IDevice* device, const void* vertexData, uint32_t dataSize)
{
    device_ = static_cast<VulkanDevice*>(device);

    VkDevice vkDevice = device_->GetVkDevice();
    VkPhysicalDevice physDevice = device_->GetVkPhysicalDevice();

    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = dataSize;                        
    bufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(vkDevice, &bufferInfo, nullptr, &buffer_) != VK_SUCCESS) {
        throw std::runtime_error("VulkanBuffer: failed to create vertex buffer");
    }

    VkMemoryRequirements memRequirements{};
    vkGetBufferMemoryRequirements(vkDevice, buffer_, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = FindMemoryType(
        memRequirements.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
    );

    if (vkAllocateMemory(vkDevice, &allocInfo, nullptr, &memory_) != VK_SUCCESS) {
        throw std::runtime_error("VulkanBuffer: failed to allocate vertex buffer memory");
    }

    if (vkBindBufferMemory(vkDevice, buffer_, memory_, 0) != VK_SUCCESS) {
        throw std::runtime_error("VulkanBuffer: failed to bind vertex buffer memory");
    }

    void* mapped = nullptr;
    if (vkMapMemory(vkDevice, memory_, 0, dataSize, 0, &mapped) != VK_SUCCESS) {
        throw std::runtime_error("VulkanBuffer: failed to map vertex buffer memory");
    }

    std::memcpy(mapped, vertexData, dataSize);
    vkUnmapMemory(vkDevice, memory_);
}

void VulkanBuffer::Cleanup()
{
    if (!device_) return;

    VkDevice vkDevice = device_->GetVkDevice();

    if (buffer_ != VK_NULL_HANDLE) {
        vkDestroyBuffer(vkDevice, buffer_, nullptr);
        buffer_ = VK_NULL_HANDLE;
    }
    if (memory_ != VK_NULL_HANDLE) {
        vkFreeMemory(vkDevice, memory_, nullptr);
        memory_ = VK_NULL_HANDLE;
    }

    device_ = nullptr;
}

uint32_t VulkanBuffer::FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties)
{
    VkPhysicalDevice physDevice = device_->GetVkPhysicalDevice();

    VkPhysicalDeviceMemoryProperties memProperties{};
    vkGetPhysicalDeviceMemoryProperties(physDevice, &memProperties);

    for (uint32_t i = 0; i < memProperties.memoryTypeCount; ++i) {
        bool typeOk = typeFilter & (1u << i);
        bool flagsOk = (memProperties.memoryTypes[i].propertyFlags & properties) == properties;
        if (typeOk && flagsOk) {
            return i;
        }
    }

    throw std::runtime_error("VulkanBuffer: failed to find suitable memory type");
}
