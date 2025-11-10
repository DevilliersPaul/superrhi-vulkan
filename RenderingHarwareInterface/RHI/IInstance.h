#pragma once

class IInstance {
public:
    virtual ~IInstance() = default;

    virtual void Create() = 0;
    virtual void SetupDebug() = 0; 
    virtual void Cleanup() = 0; 
};