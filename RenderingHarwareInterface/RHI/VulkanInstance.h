#pragma once
#include "IInstance.h"
#include <vector>
#include "volk.h"                     

extern const std::vector<const char*> validationLayers;
extern const bool enableValidationLayers;

class VulkanInstance final : public IInstance {
public:
    VulkanInstance() = default;
    ~VulkanInstance() override = default;

    void Create() override;           
    void SetupDebug() override;
    void Cleanup() override;

    VkInstance GetVkInstance() const { return instance_; }

private:
    VkInstance instance_ = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT debugMessenger_ = VK_NULL_HANDLE;

    void PopulateDebugCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);

    static VkResult CreateDebugUtilsMessengerEXT_(
        VkInstance instance,
        const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo,
        const VkAllocationCallbacks* pAllocator,
        VkDebugUtilsMessengerEXT* pDebugMessenger);

    static void DestroyDebugUtilsMessengerEXT_(
        VkInstance instance,
        VkDebugUtilsMessengerEXT debugMessenger,
        const VkAllocationCallbacks* pAllocator);
};
