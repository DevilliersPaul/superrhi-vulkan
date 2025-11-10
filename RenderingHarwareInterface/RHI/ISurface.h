#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

class IInstance;

class ISurface {
public:
    virtual ~ISurface() = default;
    virtual void Create(IInstance* instance, GLFWwindow* window) = 0;
    virtual void Cleanup() = 0;
};