#pragma once

class IFramebuffer {
public:
    virtual ~IFramebuffer() = default;

    virtual void Create() = 0;
    virtual void Cleanup() = 0;
};
