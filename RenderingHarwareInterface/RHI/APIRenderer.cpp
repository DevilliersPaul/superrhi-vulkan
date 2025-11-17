#include "APIRenderer.h"

#include "IInstance.h"
#include "ISurface.h"
#include "IDevice.h"
#include "ISwapchain.h"
#include "IRenderPass.h"
#include "IFramebuffer.h"
#include "IPipeline.h"
#include "IBuffer.h"

#include "VulkanInstance.h"
#include "VulkanSurface.h"
#include "VulkanDevice.h"
#include "VulkanSwapchain.h"
#include "VulkanRenderPass.h"
#include "VulkanFramebuffer.h"
#include "VulkanPipeline.h"
#include "VulkanBuffer.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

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
        buffer_->CreateVertexBuffer(
            device_,               
            vertices,              
            dataSize               
        );

        std::cout << "[RHI] Vulkan vertex buffer created\n";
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
