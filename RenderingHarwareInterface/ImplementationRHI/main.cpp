
#include <iostream>
#include "../RHI/RHI.h"

int main() {
    try {

        RHI_Init(RenderAPI::VULKAN, 800, 600, "RHI Demo");

        RHI_CreateInstance();
        RHI_CreateSurface();
        RHI_CreateDevice();
        RHI_CreateSwapchain();
        RHI_CreateRenderPass();
        RHI_CreateFramebuffers();
        PipelineConfig config;
        config.cullMode = CullMode::Back;
        config.polygonMode = PolygonMode::Fill;
        config.frontFace = FrontFace::Clockwise;
        config.enableBlending = true;
        RHI_CreatePipeline(config);
        RHI_CreateBuffer();

        while (!RHI_ShouldClose()) {
            RHI_PollEvents();
        }
        RHI_Shutdown();
    }
    catch (const std::exception& exception) {
        std::cerr << "Fatal error: " << exception.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
