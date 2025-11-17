#pragma once
#include "ICommandPool.h"
#include <volk.h>

class VulkanDevice;

class VulkanCommandPool final : public ICommandPool {
public:
    VulkanCommandPool() = default;
    ~VulkanCommandPool() override = default;

    void Create(IDevice* device, unsigned int queueFamilyIndex) override;
    void Cleanup() override;

    VkCommandPool GetVkCommandPool() const { return commandPool_; }

private:
    VulkanDevice* device_ = nullptr;
    VkCommandPool commandPool_ = VK_NULL_HANDLE;
};
