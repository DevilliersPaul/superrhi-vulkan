#include "APIRenderer.h"

#include "IInstance.h"
#include "ISurface.h"
#include "IDevice.h"
#include "ISwapchain.h"
#include "IRenderPass.h"
#include "IFramebuffer.h"
#include "IPipeline.h"
#include "IBuffer.h"
#include "ICommandPool.h"
#include "ICommandBuffer.h"



#include "VulkanInstance.h"
#include "VulkanSurface.h"
#include "VulkanDevice.h"
#include "VulkanSwapchain.h"
#include "VulkanRenderPass.h"
#include "VulkanFramebuffer.h"
#include "VulkanPipeline.h"
#include "VulkanBuffer.h"
#include "VulkanCommandPool.h"
#include "VulkanCommandBuffer.h"


#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <volk.h>
#include <stdexcept>
#include <iostream>
#include <glm/glm.hpp>


APIRenderer::~APIRenderer() {
    Shutdown();
}

void APIRenderer::Init(RenderAPI api, int width, int height, const char* title) {
    api_ = api;

    if (!glfwInit())
        throw std::runtime_error("GLFW init failed");

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window_)
        throw std::runtime_error("Failed to create window");

    std::cout << "[RHI] Window created (" << width << "x" << height << ")\n";
}

void APIRenderer::CreateInstance() {
    switch (api_) {
    case RenderAPI::VULKAN: {
        instance_ = new VulkanInstance();
        instance_->Create();        
        static_cast<VulkanInstance*>(instance_)->SetupDebug();
        std::cout << "[RHI] Vulkan instance created\n";
        break;
    }
    case RenderAPI::MODERN_GL: {
        break;
    }
    }
}

void APIRenderer::CreateSurface() {
    switch (api_) {
    case RenderAPI::VULKAN: {
        surface_ = new VulkanSurface();
        surface_->Create(instance_, window_);
        std::cout << "[RHI] Vulkan surface created\n";
        break;
    }
    case RenderAPI::MODERN_GL: {
        break;
    }
    }
}

void APIRenderer::CreateDevice() {
    switch (api_) {
    case RenderAPI::VULKAN: {
        auto* vkInstance = static_cast<VulkanInstance*>(instance_);
        auto* vkSurface = static_cast<VulkanSurface*>(surface_);

        device_ = new VulkanDevice(vkInstance, vkSurface);
        device_->Create();
        std::cout << "[RHI] Vulkan device created\n";
        break;
    }
    case RenderAPI::MODERN_GL: {
        break;
    }
    }
}

void APIRenderer::CreateSwapchain() {
    switch (api_) {
    case RenderAPI::VULKAN: {
        auto* vkInstance = static_cast<VulkanInstance*>(instance_);
        auto* vkSurface = static_cast<VulkanSurface*>(surface_);
        auto* vkDevice = static_cast<VulkanDevice*>(device_);

        swapchain_ = new VulkanSwapchain(vkInstance, vkSurface, vkDevice);

        swapchain_->Create(vkInstance, vkSurface, vkDevice, window_);

        std::cout << "[RHI] Vulkan swapchain created\n";
        break;
    }
    case RenderAPI::MODERN_GL: {
        break;
    }
    }
}

void APIRenderer::CreateRenderPass() {
    switch (api_) {
    case RenderAPI::VULKAN: {
        renderPass_ = new VulkanRenderPass(
            static_cast<VulkanDevice*>(device_),
            static_cast<VulkanSwapchain*>(swapchain_)
        );
        renderPass_->Create();
        std::cout << "[RHI] Vulkan render pass created\n";
        break;
    }
    case RenderAPI::MODERN_GL: {
        break;
    }
    }
}

void APIRenderer::CreateFramebuffers() {
    switch (api_) {
    case RenderAPI::VULKAN: {
        framebuffer_ = new VulkanFramebuffer(
            static_cast<VulkanDevice*>(device_),
            static_cast<VulkanSwapchain*>(swapchain_),
            static_cast<VulkanRenderPass*>(renderPass_)
        );
        framebuffer_->Create();
        std::cout << "[RHI] Vulkan framebuffers created\n";
        break;
    }
    case RenderAPI::MODERN_GL: {
        break;
    }
    }
}

void APIRenderer::CreatePipeline(const PipelineConfig& cfg) {
    switch (api_) {
    case RenderAPI::VULKAN: {
        auto* vkDevice = static_cast<VulkanDevice*>(device_);
        auto* vkSwapchain = static_cast<VulkanSwapchain*>(swapchain_);
        auto* vkRenderPass = static_cast<VulkanRenderPass*>(renderPass_);

        pipeline_ = new VulkanPipeline(vkDevice, vkSwapchain, vkRenderPass);
        pipeline_->CreateGraphics(cfg);
        std::cout << "[RHI] Vulkan pipeline created\n";
        break;
    }
    case RenderAPI::MODERN_GL: {
        break;
    }
    }
}

void APIRenderer::CreateBuffer() {
    switch (api_) {
    case RenderAPI::VULKAN: {
        struct Vertex {
            glm::vec2 pos;
            glm::vec3 color;
        };

        const Vertex vertices[] = {
            {{ 0.0f, -0.5f }, { 1.0f, 0.0f, 0.0f }},
            {{ 0.5f,  0.5f }, { 0.0f, 1.0f, 0.0f }},
            {{-0.5f,  0.5f }, { 0.0f, 0.0f, 1.0f }},
        };

        const uint32_t dataSize = sizeof(vertices);

        buffer_ = new VulkanBuffer();
        buffer_->CreateVertexBuffer(device_,vertices,dataSize);

        std::cout << "[RHI] Vulkan vertex buffer created\n";
        break;
    }
    case RenderAPI::MODERN_GL: {
      
        break;
    }
    }
}
void APIRenderer::CreateCommandPool() {
    if (api_ != RenderAPI::VULKAN)
        return;

    if (!device_) {
        throw std::runtime_error("CreateCommandPool: device is null");
    }

    auto* vkCommandPool = new VulkanCommandPool();
    vkCommandPool->Create(device_); 

    commandPool_ = vkCommandPool;

    std::cout << "[RHI] Vulkan command pool created\n";
}
void APIRenderer::CreateCommandBuffers() {
    if (api_ != RenderAPI::VULKAN)
        return;

    if (!device_ || !swapchain_ || !renderPass_ || !framebuffer_ || !pipeline_ || !buffer_ || !commandPool_) {
        throw std::runtime_error("CreateCommandBuffers: missing resources");
    }

    auto* vkDevice = static_cast<VulkanDevice*>(device_);
    auto* vkSwapchain = static_cast<VulkanSwapchain*>(swapchain_);
    auto* vkRenderPass = static_cast<VulkanRenderPass*>(renderPass_);
    auto* vkFramebuffer = static_cast<VulkanFramebuffer*>(framebuffer_);
    auto* vkPipeline = static_cast<VulkanPipeline*>(pipeline_);
    auto* vkBuffer = static_cast<VulkanBuffer*>(buffer_);
    auto* vkCommandPool = static_cast<VulkanCommandPool*>(commandPool_);

    auto* vkCmdBuffer = new VulkanCommandBuffer(
        vkDevice,
        vkSwapchain,
        vkRenderPass,
        vkFramebuffer,
        vkPipeline,
        vkBuffer,
        vkCommandPool
    );

    uint32_t imageCount = (uint32_t)vkSwapchain->GetImageViews().size();

    vkCmdBuffer->Allocate(imageCount);

    commandBuffer_ = vkCmdBuffer;

    std::cout << "[RHI] Vulkan command buffers created (" << imageCount << " buffers)\n";
}


void APIRenderer::DrawFrame() {
    switch (api_) {
    case RenderAPI::VULKAN: {
        if (!device_ || !swapchain_ || !commandBuffer_)
            return;

        auto* vkDevice = static_cast<VulkanDevice*>(device_);
        auto* vkSwapchain = static_cast<VulkanSwapchain*>(swapchain_);
        auto* vkCmdBuffer = static_cast<VulkanCommandBuffer*>(commandBuffer_);

        VkDevice        device = vkDevice->GetVkDevice();
        VkSwapchainKHR  swapchain = vkSwapchain->GetVkSwapchain();
        VkQueue         graphicsQueue = vkDevice->GetGraphicsQueue();
        VkQueue         presentQueue = vkDevice->GetPresentQueue();
        VkSemaphoreCreateInfo semInfo{};
        semInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkSemaphore imageAvailable = VK_NULL_HANDLE;
        VkSemaphore renderFinished = VK_NULL_HANDLE;

        if (vkCreateSemaphore(device, &semInfo, nullptr, &imageAvailable) != VK_SUCCESS ||
            vkCreateSemaphore(device, &semInfo, nullptr, &renderFinished) != VK_SUCCESS) {
            throw std::runtime_error("failed to create semaphores");
        }
        uint32_t imageIndex = 0;
        VkResult result = vkAcquireNextImageKHR(
            device,
            swapchain,
            UINT64_MAX,
            imageAvailable,  
            VK_NULL_HANDLE,
            &imageIndex
        );

        if (result == VK_ERROR_OUT_OF_DATE_KHR) {
            vkDestroySemaphore(device, imageAvailable, nullptr);
            vkDestroySemaphore(device, renderFinished, nullptr);
            return;
        }
        if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
            vkDestroySemaphore(device, imageAvailable, nullptr);
            vkDestroySemaphore(device, renderFinished, nullptr);
            throw std::runtime_error("failed to acquire swap chain image");
        }

        commandBuffer_->Reset(imageIndex);
        commandBuffer_->Record(imageIndex);

        const auto& vkCmds = vkCmdBuffer->GetVkCommandBuffers();
        VkCommandBuffer cmd = vkCmds[imageIndex];

        VkSemaphore waitSemaphores[] = { imageAvailable };
        VkPipelineStageFlags waitStages[] = {
            VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT
        };
        VkSemaphore signalSemaphores[] = { renderFinished };

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &cmd;
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        if (vkQueueSubmit(graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE) != VK_SUCCESS) {
            vkDestroySemaphore(device, imageAvailable, nullptr);
            vkDestroySemaphore(device, renderFinished, nullptr);
            throw std::runtime_error("failed to submit draw command buffer");
        }
        VkSwapchainKHR swapchains[] = { swapchain };

        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = signalSemaphores;
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = swapchains;
        presentInfo.pImageIndices = &imageIndex;

        result = vkQueuePresentKHR(presentQueue, &presentInfo);
        if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR) {
        }
        else if (result != VK_SUCCESS) {
            vkDestroySemaphore(device, imageAvailable, nullptr);
            vkDestroySemaphore(device, renderFinished, nullptr);
            throw std::runtime_error("failed to present swap chain image");
        }

        vkQueueWaitIdle(presentQueue);

        vkDestroySemaphore(device, imageAvailable, nullptr);
        vkDestroySemaphore(device, renderFinished, nullptr);

        break;
    }
    case RenderAPI::MODERN_GL: {
        break;
    }
    }
}

void APIRenderer::Poll() {
    glfwPollEvents();
}

bool APIRenderer::ShouldClose() const {
    return window_ && glfwWindowShouldClose(window_);
}

void APIRenderer::Shutdown() {
    if (commandBuffer_) { commandBuffer_->Cleanup();delete commandBuffer_;commandBuffer_ = nullptr; }
    if (commandPool_) {commandPool_->Cleanup();delete commandPool_;commandPool_ = nullptr;}
    if (buffer_) { buffer_->Cleanup(), delete buffer_; buffer_ = nullptr; }
    if (pipeline_) { pipeline_->Cleanup();    delete pipeline_;    pipeline_ = nullptr; }
    if (framebuffer_) { framebuffer_->Cleanup(); delete framebuffer_; framebuffer_ = nullptr; }
    if (renderPass_) { renderPass_->Cleanup();  delete renderPass_;  renderPass_ = nullptr; }
    if (swapchain_) { swapchain_->Cleanup();   delete swapchain_;   swapchain_ = nullptr; }
    if (device_) { device_->Cleanup();      delete device_;      device_ = nullptr; }
    if (surface_) { surface_->Cleanup();     delete surface_;     surface_ = nullptr; }
    if (instance_) { instance_->Cleanup();    delete instance_;    instance_ = nullptr; }

    if (window_) {
        glfwDestroyWindow(window_);
        window_ = nullptr;
    }

    glfwTerminate();
    std::cout << "[RHI] Shutdown complete\n";
}
