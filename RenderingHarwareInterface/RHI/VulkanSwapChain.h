#pragma once

#include "ISwapchain.h"
#include "VulkanInstance.h"
#include "VulkanSurface.h"
#include "VulkanDevice.h"

#include <vector>
#include <vulkan/vulkan.h>

struct SwapchainSupportDetails {
    VkSurfaceCapabilitiesKHR        capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR>   presentModes;
};

class VulkanSwapchain final : public ISwapchain {
public:
    VulkanSwapchain(VulkanInstance* instance,
                    VulkanSurface* surface,
                    VulkanDevice* device): 
                    instance_(instance), surface_(surface), device_(device) {
    }

    ~VulkanSwapchain() override = default;

    void Create(IInstance* instance,
        ISurface* surface,
        IDevice* device,
        GLFWwindow* window) override;

    void Cleanup() override;

    VkSwapchainKHR GetVkSwapchain()          const { return swapchain_; }
    VkFormat       GetImageFormat()          const { return imageFormat_; }
    VkExtent2D     GetExtent()               const { return extent_; }
    const std::vector<VkImageView>& GetImageViews() const { return imageViews_; }

private:
    VulkanInstance* instance_ = nullptr;
    VulkanSurface* surface_ = nullptr;
    VulkanDevice* device_ = nullptr;

    VkSwapchainKHR            swapchain_ = VK_NULL_HANDLE;
    std::vector<VkImage>      images_;
    std::vector<VkImageView>  imageViews_;
    VkFormat                  imageFormat_ = VK_FORMAT_UNDEFINED;
    VkExtent2D                extent_{};

    SwapchainSupportDetails QuerySwapchainSupport(VkPhysicalDevice phys);
    VkSurfaceFormatKHR      ChooseSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& formats);
    VkPresentModeKHR        ChoosePresentMode(const std::vector<VkPresentModeKHR>& modes);
    VkExtent2D              ChooseExtent(const VkSurfaceCapabilitiesKHR& caps,GLFWwindow* window);
};
