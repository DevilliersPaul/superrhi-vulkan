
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
void RHI_CreatePipeline(const PipelineConfig& config) {
    g_renderer.CreatePipeline(config);
}
void RHI_CreateVertexBuffer(const Vertex2DColor* vertices,std::uint32_t vertexCount) {
    g_renderer.CreateVertexBuffer(vertices, vertexCount);
}
void RHI_CreateCommandPool() {
    g_renderer.CreateCommandPool();
}
void RHI_CreateCommandBuffers() { 
    g_renderer.CreateCommandBuffers();
}
void RHI_DrawFrame() { 
    g_renderer.DrawFrame();
}
void RHI_CreateUniformBuffer() {
    g_renderer.CreateUniformBuffer();
}
void RHI_DestroyCommandBuffers() {
    g_renderer.DestroyCommandBuffers();
}
void RHI_DestroyCommandPool() {
    g_renderer.DestroyCommandPool();
}
void RHI_DestroyVertexBuffer() {
    g_renderer.DestroyVertexBuffer();
}
void RHI_DestroyUniformBuffer() {
    g_renderer.DestroyUniformBuffer();
}
void RHI_DestroyPipeline() {
    g_renderer.DestroyPipeline();
}
void RHI_DestroyFramebuffers() {
    g_renderer.DestroyFramebuffers();
}
void RHI_DestroyRenderPass() {
    g_renderer.DestroyRenderPass();
}
void RHI_DestroySwapchain() {
    g_renderer.DestroySwapchain();
}
void RHI_DestroyDevice() {
    g_renderer.DestroyDevice();
}
void RHI_DestroySurface() {
    g_renderer.DestroySurface();
}
void RHI_DestroyInstance() {
    g_renderer.DestroyInstance();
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
