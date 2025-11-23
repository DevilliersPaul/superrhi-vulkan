
#pragma once

#include "RHI.h"  
#include "MVP.h"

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
    void CreateVertexBuffer(const Vertex2DColor* vertices,std::uint32_t vertexCount);
    void CreateCommandPool();
    void CreateCommandBuffers();
    void CreateUniformBuffer();
    void DrawFrame();

    void DestroyInstance();
    void DestroySurface();
    void DestroyDevice();
    void DestroySwapchain();
    void DestroyRenderPass();
    void DestroyFramebuffers();
    void DestroyPipeline();
    void DestroyVertexBuffer();
    void DestroyUniformBuffer();
    void DestroyCommandPool();
    void DestroyCommandBuffers();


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
    std::uint32_t vertexCount_ = 0;
    IBuffer* uniformBuffer_ = nullptr;
    MVP mvp_{};
}; 
