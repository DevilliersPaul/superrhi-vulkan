#pragma once

#include "PipelineConfig.h"
#include "VertexTypes.h"

enum class RenderAPI {
    VULKAN,
    MODERN_GL
};

void RHI_Init(RenderAPI api, int width, int height, const char* title);

void RHI_CreateInstance();
void RHI_CreateSurface();
void RHI_CreateDevice();
void RHI_CreateSwapchain();
void RHI_CreateRenderPass();
void RHI_CreateFramebuffers();
void RHI_CreatePipeline(const PipelineConfig& cfg);
void RHI_CreateVertexBuffer(const Vertex2DColor* vertices,std::uint32_t vertexCount);
void RHI_CreateCommandPool();
void RHI_CreateCommandBuffers();
void RHI_DrawFrame();
void RHI_CreateUniformBuffer();

void RHI_DestroyInstance();
void RHI_DestroySurface();
void RHI_DestroyDevice();
void RHI_DestroySwapchain();
void RHI_DestroyRenderPass();
void RHI_DestroyFramebuffers();
void RHI_DestroyPipeline();
void RHI_DestroyVertexBuffer();
void RHI_DestroyUniformBuffer();
void RHI_DestroyCommandPool();
void RHI_DestroyCommandBuffers();


void RHI_PollEvents();
bool RHI_ShouldClose();

void RHI_Shutdown();
