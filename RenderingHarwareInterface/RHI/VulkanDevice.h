#pragma once

#include "IDevice.h"
#include "VulkanInstance.h"
#include "VulkanSurface.h"

#include <vector>
#include <optional>
#include <vulkan/vulkan.h>

struct QueueFamilyIndices {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;

    bool IsComplete() const {
        return graphicsFamily.has_value() && presentFamily.has_value();
    }
};

class VulkanDevice final : public IDevice {
public:
    VulkanDevice(VulkanInstance* instance, VulkanSurface* surface): instance_(instance), surface_(surface) {}

    ~VulkanDevice() override = default;

    void Create() override;  
    void Cleanup() override;  

    VkPhysicalDevice GetVkPhysicalDevice() const { return physicalDevice_; }
    VkDevice         GetVkDevice()         const { return device_; }
    VkQueue          GetGraphicsQueue()    const { return graphicsQueue_; }
    VkQueue          GetPresentQueue()     const { return presentQueue_; }
    QueueFamilyIndices FindQueueFamilies(VkPhysicalDevice device);

private:
    VulkanInstance* instance_ = nullptr;
    VulkanSurface* surface_ = nullptr;

    VkPhysicalDevice physicalDevice_ = VK_NULL_HANDLE;
    VkDevice         device_ = VK_NULL_HANDLE;
    VkQueue          graphicsQueue_ = VK_NULL_HANDLE;
    VkQueue          presentQueue_ = VK_NULL_HANDLE;

    void PickPhysicalDevice();
    void CreateLogicalDevice();

    bool IsDeviceSuitable(VkPhysicalDevice device);
    bool CheckDeviceExtensionSupport(VkPhysicalDevice device);
    
};
