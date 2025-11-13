#include "../RHI/APIRenderer.h"
#include <iostream>

int main() {
    try {
        APIRenderer renderer;
        renderer.Init(RenderAPI::VULKAN);

        while (!renderer.ShouldClose()) {
            renderer.Poll();
        }

        renderer.Shutdown();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
