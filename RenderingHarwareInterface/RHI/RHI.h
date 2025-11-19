#pragma once

#include "PipelineConfig.h"   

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
void RHI_CreateBuffer();
void RHI_CreateCommandPool();
void RHI_CreateCommandBuffers();
void RHI_DrawFrame();

void RHI_PollEvents();
bool RHI_ShouldClose();

void RHI_Shutdown();
