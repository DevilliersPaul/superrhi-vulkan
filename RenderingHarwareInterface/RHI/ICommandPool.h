#pragma once

class IDevice;

class ICommandPool {
public:
    virtual ~ICommandPool() = default;
    virtual void Create(IDevice* device, unsigned int queueFamilyIndex) = 0;

    virtual void Cleanup() = 0;
};
