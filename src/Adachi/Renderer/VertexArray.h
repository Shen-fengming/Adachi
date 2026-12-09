#pragma once

#include <memory>

#include "Buffer.h"
#include "RenderEnums.h"

namespace Adachi{
class VertexArray{
public:
    virtual ~VertexArray() = default;

    virtual void Bind() const = 0;
    virtual void Unbind() const = 0;

    virtual void AddVertexBuffer(std::shared_ptr<VertexBuffer> vertexBuffer) = 0;     //Can add multiple 
    virtual void SetPatch(TerrainMeshDesc desc) = 0;

    static std::shared_ptr<VertexArray> Create();
};
}