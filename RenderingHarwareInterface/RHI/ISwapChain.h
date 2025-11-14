#pragma once

class IInstance;
class ISurface;
class IDevice;
struct GLFWwindow;

class ISwapchain {
public:
    virtual ~ISwapchain() = default;

    virtual void Create(IInstance* instance,ISurface* surface,IDevice* device,GLFWwindow* window) = 0;
    virtual void Cleanup() = 0;
};
