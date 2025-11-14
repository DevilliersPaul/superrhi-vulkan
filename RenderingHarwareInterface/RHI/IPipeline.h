#pragma once
#include "PipelineConfig.h"

class IPipeline {
public:
    virtual ~IPipeline() = default;

    virtual void CreateGraphics(const PipelineConfig& config) = 0;
    virtual void Cleanup() = 0;
};
