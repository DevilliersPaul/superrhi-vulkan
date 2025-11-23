#pragma once

#include <cstdint>
#include <cstddef>

class VulkanDevice;    
struct Vertex2DColor;    

class IBuffer {
public:
    virtual ~IBuffer() = default;

    virtual void CreateVertexBuffer(VulkanDevice* device,const Vertex2DColor* data,std::size_t size) = 0;
    virtual void Cleanup() = 0;
};
