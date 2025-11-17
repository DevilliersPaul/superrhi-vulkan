#pragma once
#include <cstdint>

class ICommandBuffer {
public:
    virtual ~ICommandBuffer() = default;

    virtual void Allocate(std::uint32_t count) = 0;
    virtual void Reset(std::uint32_t frameIndex) = 0;
    virtual void Record(std::uint32_t imageIndex) = 0;

    virtual void Cleanup() = 0;
};
