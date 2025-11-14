#include "APIRenderer.h"
#include "VulkanInstance.h"
#include "VulkanSurface.h"
#include "VulkanDevice.h" 
#include "VulkanSwapChain.h"
#include "VulkanRenderPass.h"
#include "VulkanFramebuffer.h"
#include "VulkanPipeLine.h"
#include "PipelineConfig.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <stdexcept>
#include <iostream>

void APIRenderer::Init(RenderAPI api) {
    api_ = api;

    if (!glfwInit()) throw std::runtime_error("GLFW init failed");
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    window_ = glfwCreateWindow(800, 600, "RHI Renderer", nullptr, nullptr);

    if (!window_) throw std::runtime_error("Failed to create window");

    switch (api_) {
    case RenderAPI::VULKAN: {
        instance_ = new VulkanInstance();
        instance_->Create();
        instance_->SetupDebug();

        surface_ = new VulkanSurface();
        surface_->Create(instance_, window_);

        device_ = new VulkanDevice(instance_,surface_);
        device_->Create();

        swapchain_ = new VulkanSwapchain(instance_, surface_, device_);
        swapchain_->Create(instance_,surface_,device_,window_);

        renderPass_ = new VulkanRenderPass(device_, swapchain_);
        renderPass_->Create();

        framebuffer_ = new VulkanFramebuffer(device_,swapchain_,renderPass_);
        framebuffer_->Create();

        pipeline_ = new VulkanPipeline(device_, swapchain_, renderPass_);
        PipelineConfig config;
        config.cullMode = CullMode::Back;
        config.polygonMode = PolygonMode::Fill;
        config.frontFace = FrontFace::Clockwise;
        config.enableBlending = true;
        pipeline_->CreateGraphics(config);

        std::cout << "[RHI] Vulkan instance + surface + device + swapchain + renderPass + framebuffer + pipeline created\n";
        break;
    }
    default:
        throw std::runtime_error("Unsupported Render API");
    }
}

void APIRenderer::Poll() {
    glfwPollEvents();
}

bool APIRenderer::ShouldClose() const {
    return glfwWindowShouldClose(window_);
}

void APIRenderer::Shutdown() {
    if (pipeline_) { pipeline_->Cleanup(); delete renderPass_; renderPass_ = nullptr; }
    if (renderPass_) { renderPass_->Cleanup(); delete renderPass_; renderPass_ = nullptr; }
    if (swapchain_) { swapchain_->Cleanup(); delete device_; device_ = nullptr; }
    if (device_) {device_->Cleanup();delete device_;device_ = nullptr;}
    if (surface_) { surface_->Cleanup(); delete surface_; surface_ = nullptr; }
    if (instance_) { instance_->Cleanup(); delete instance_; instance_ = nullptr; }

    if (window_) {
        glfwDestroyWindow(window_);
        window_ = nullptr;
    }
    glfwTerminate();
}
