
#include "RHI.h"
#include "APIRenderer.h"

static APIRenderer g_renderer;

void RHI_Init(RenderAPI api, int width, int height, const char* title) {
    g_renderer.Init(api, width, height, title);
}

void RHI_CreateInstance() {
    g_renderer.CreateInstance();
}
void RHI_CreateSurface() {
    g_renderer.CreateSurface();
}
void RHI_CreateDevice() {
    g_renderer.CreateDevice();
}
void RHI_CreateSwapchain() {
    g_renderer.CreateSwapchain();
}
void RHI_CreateRenderPass() {
    g_renderer.CreateRenderPass();
}
void RHI_CreateFramebuffers() {
    g_renderer.CreateFramebuffers();
}
void RHI_CreatePipeline(const PipelineConfig& cfg) {
    g_renderer.CreatePipeline(cfg);
}
void RHI_CreateBuffer() {
    g_renderer.CreateBuffer();
}

void RHI_PollEvents() {
    g_renderer.Poll();
}
bool RHI_ShouldClose() {
    return g_renderer.ShouldClose();
}

void RHI_Shutdown() {
    g_renderer.Shutdown();
}
