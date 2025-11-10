#pragma once
#include "IInstance.h"
#define VK_NO_PROTOTYPES
#include <Vulkan/vulkan.h>
#include <vector>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <Volk/volk.h>

extern const std::vector<const char*> validationLayers;
extern const bool enableValidationLayers;

class VulkanInstance final : public IInstance {
public:
    VulkanInstance() = default;
    ~VulkanInstance() override = default;

    void Create() override;      // crée VkInstance + volkLoadInstance
    void SetupDebug() override;  // crée DebugUtils messenger si activé
    void Cleanup() override;     // détruit messenger + instance, volkFinalize

    VkInstance GetVkInstance() const { return instance_; }

private:
    VkInstance instance_ = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT debugMessenger_ = VK_NULL_HANDLE;

    void PopulateDebugCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& ci);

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
