#include "VulkanCommandPool.h"
#include "VulkanDevice.h"
#include "IDevice.h"

#include <stdexcept>

void VulkanCommandPool::Create(IDevice* device)
{
    device_ = static_cast<VulkanDevice*>(device);

    VkDevice vkDevice = device_->GetVkDevice();
    VkPhysicalDevice physDevice = device_->GetVkPhysicalDevice();
    QueueFamilyIndices indices = device_->FindQueueFamilies(physDevice);

    VkCommandPoolCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    info.queueFamilyIndex = indices.graphicsFamily.value();

    if (vkCreateCommandPool(vkDevice, &info, nullptr, &commandPool_) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create command pool");
    }
}


void VulkanCommandPool::Cleanup()
{
    if (!device_ || commandPool_ == VK_NULL_HANDLE)
        return;

    vkDestroyCommandPool(device_->GetVkDevice(), commandPool_, nullptr);

    commandPool_ = VK_NULL_HANDLE;
    device_ = nullptr;
}
