#pragma once

#include "IPipeline.h"
#include "VulkanDevice.h"
#include "VulkanSwapchain.h"
#include "VulkanRenderPass.h"

#include <vulkan/vulkan.h>
#include <vector>
#include <string>

class VulkanPipeline final : public IPipeline {
public:
    VulkanPipeline(VulkanDevice* device,
        VulkanSwapchain* swapchain,
        VulkanRenderPass* renderPass)
        : device_(device), swapchain_(swapchain), renderPass_(renderPass) {
    }

    ~VulkanPipeline() override = default;

    void CreateGraphics(const PipelineConfig& config) override;
    void Cleanup() override;

    VkPipeline GetVkPipeline() const { return graphicsPipeline_; }
    VkPipelineLayout GetPipelineLayout() const { return pipelineLayout_; }
    VkDescriptorSetLayout GetDescriptorSetLayout() const { return descriptorSetLayout_; }

    void CreateDescriptorPool(uint32_t maxSets);
    void CreateDescriptorSets(uint32_t imageCount, VkBuffer uniformBuffer, VkDeviceSize range);
    VkDescriptorSet GetDescriptorSet(uint32_t index) const { return descriptorSets_[index]; }

private:
    VulkanDevice* device_ = nullptr;
    VulkanSwapchain* swapchain_ = nullptr;
    VulkanRenderPass* renderPass_ = nullptr;

    PipelineConfig config_{};
    VkPipelineLayout pipelineLayout_ = VK_NULL_HANDLE;
    VkPipeline graphicsPipeline_ = VK_NULL_HANDLE;
    VkDescriptorSetLayout descriptorSetLayout_ = VK_NULL_HANDLE;
    VkDescriptorPool descriptorPool_ = VK_NULL_HANDLE;
    std::vector<VkDescriptorSet> descriptorSets_;

    VkShaderModule CreateShaderModule(const std::vector<char>& code);
    static std::vector<char> ReadFile(const std::string& filename);
};
