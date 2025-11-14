#pragma once
#pragma once

enum class CullMode {
    None,
    Back,
    Front
};

enum class PolygonMode {
    Fill,
    Line,
    Point
};

enum class FrontFace {
    Clockwise,
    CounterClockwise
};

struct PipelineConfig {
    CullMode cullMode = CullMode::Back;          
    PolygonMode polygonMode = PolygonMode::Fill;       
    FrontFace frontFace = FrontFace::Clockwise;    
    bool enableBlending = true;                    
};
