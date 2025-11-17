#pragma once
#include <cstdint>

class IDevice;
class IBuffer {
public:
    virtual ~IBuffer() = default;

    virtual void CreateVertexBuffer(IDevice* device,const void* vertexData,uint32_t dataSize) = 0;
    virtual void Cleanup() = 0;
};
