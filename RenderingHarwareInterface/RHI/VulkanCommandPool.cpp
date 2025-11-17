#include "VulkanCommandPool.h"
#include "VulkanDevice.h"
#include "IDevice.h"

#include <stdexcept>

void VulkanCommandPool::Create(IDevice* device, unsigned int queueFamilyIndex)
{
    if (!device)
        throw std::runtime_error("VulkanCommandPool::Create: device is null");

    device_ = static_cast<VulkanDevice*>(device);

    VkDevice vkDevice = device_->GetVkDevice();

    VkCommandPoolCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    info.queueFamilyIndex = queueFamilyIndex;

    if (vkCreateCommandPool(vkDevice, &info, nullptr, &commandPool_) != VK_SUCCESS)
        throw std::runtime_error("VulkanCommandPool: failed to create command pool");
}

void VulkanCommandPool::Cleanup()
{
    if (!device_ || commandPool_ == VK_NULL_HANDLE)
        return;

    vkDestroyCommandPool(device_->GetVkDevice(), commandPool_, nullptr);

    commandPool_ = VK_NULL_HANDLE;
    device_ = nullptr;
}
