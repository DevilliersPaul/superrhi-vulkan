#pragma once

class IRenderPass {
public:
    virtual ~IRenderPass() = default;

    virtual void Create() = 0;
    virtual void Cleanup() = 0;
};
