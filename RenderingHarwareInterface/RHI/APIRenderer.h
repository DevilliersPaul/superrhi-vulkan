
#pragma once

#include "RHI.h"          

class IInstance;
class ISurface;
class IDevice;
class ISwapchain;
class IRenderPass;
class IFramebuffer;
class IPipeline;
class IBuffer;
class ICommandPool;    
class ICommandBuffer;

struct GLFWwindow;

class APIRenderer {
public:
    APIRenderer() = default;
    ~APIRenderer();

    void Init(RenderAPI api, int width, int height, const char* title);

    void CreateInstance();
    void CreateSurface();
    void CreateDevice();
    void CreateSwapchain();
    void CreateRenderPass();
    void CreateFramebuffers();
    void CreatePipeline(const PipelineConfig& cfg);
    void CreateBuffer();
    void CreateCommandPool();
    void CreateCommandBuffers();
    void DrawFrame();

    void Poll();
    bool ShouldClose() const;

    void Shutdown();

private:
    RenderAPI api_ = RenderAPI::VULKAN;

    GLFWwindow* window_ = nullptr;

    IInstance* instance_ = nullptr;
    ISurface* surface_ = nullptr;
    IDevice* device_ = nullptr;
    ISwapchain* swapchain_ = nullptr;
    IRenderPass* renderPass_ = nullptr;
    IFramebuffer* framebuffer_ = nullptr;
    IPipeline* pipeline_ = nullptr;
    IBuffer* buffer_ = nullptr;
    ICommandPool* commandPool_ = nullptr;
    ICommandBuffer* commandBuffer_ = nullptr;
};
