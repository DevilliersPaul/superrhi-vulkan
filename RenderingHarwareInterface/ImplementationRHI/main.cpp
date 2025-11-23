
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
        config.cullMode = CullMode::None;
        config.polygonMode = PolygonMode::Fill;
        config.frontFace = FrontFace::CounterClockwise;
        config.enableBlending = false;
        RHI_CreatePipeline(config);
        Vertex2DColor cubeVertices[] = {
            // Face front
            { {-0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 0.0f} },
            { { 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 0.0f} },
            { { 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 0.0f} },
            { { 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 0.0f} },
            { {-0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 0.0f} },
            { {-0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 0.0f} },

            // Face back
            { {-0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 0.0f} },
            { { 0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 0.0f} },
            { { 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f} },
            { { 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f} },
            { {-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f} },
            { {-0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 0.0f} },

            // Face left
            { {-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, 1.0f} },
            { {-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f} },
            { {-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f} },
            { {-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f} },
            { {-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, 1.0f} },
            { {-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, 1.0f} },

            // Face right
            { { 0.5f, -0.5f, -0.5f}, {1.0f, 1.0f, 0.0f} },
            { { 0.5f, -0.5f,  0.5f}, {1.0f, 1.0f, 0.0f} },
            { { 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f, 0.0f} },
            { { 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f, 0.0f} },
            { { 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f, 0.0f} },
            { { 0.5f, -0.5f, -0.5f}, {1.0f, 1.0f, 0.0f} },

            // Face up
            { {-0.5f,  0.5f, -0.5f}, {1.0f, 0.0f, 1.0f} },
            { { 0.5f,  0.5f, -0.5f}, {1.0f, 0.0f, 1.0f} },
            { { 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 1.0f} },
            { { 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 1.0f} },
            { {-0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 1.0f} },
            { {-0.5f,  0.5f, -0.5f}, {1.0f, 0.0f, 1.0f} },

            // Face down
            { {-0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 1.0f} },
            { { 0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 1.0f} },
            { { 0.5f, -0.5f,  0.5f}, {0.0f, 1.0f, 1.0f} },
            { { 0.5f, -0.5f,  0.5f}, {0.0f, 1.0f, 1.0f} },
            { {-0.5f, -0.5f,  0.5f}, {0.0f, 1.0f, 1.0f} },
            { {-0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 1.0f} },
        };
        RHI_CreateVertexBuffer(cubeVertices,static_cast<std::uint32_t>(std::size(cubeVertices)));
        RHI_CreateUniformBuffer();
        RHI_CreateCommandPool();
        RHI_CreateCommandBuffers();

        while (!RHI_ShouldClose()) {
            RHI_PollEvents();
            RHI_DrawFrame();
        }
        RHI_Shutdown();
    }
    catch (const std::exception& exception) {
        std::cerr << "Fatal error: " << exception.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
