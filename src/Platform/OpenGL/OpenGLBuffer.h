// src/Platform/OpenGL/OpenGLIndexBuffer.h
#pragma once

#include <cstdint>
#include <glad/gl.h>

#include "Adachi/Renderer/Buffer.h"
#include "Adachi/Renderer/RenderEnums.h"


namespace Adachi {
class OpenGLVertexBuffer: public VertexBuffer{
public:
    explicit OpenGLVertexBuffer(const void* data, uint32_t size, BufferLayout bufferlayout, PrimitiveTopology topology);
    ~OpenGLVertexBuffer();

    void Bind() const override;
    void Unbind()const override;

private:
    uint32_t m_RendererID;
};

class OpenGLIndexBuffer: public IndexBuffer
{
public:
    OpenGLIndexBuffer(const void* data, uint32_t count, IndexType indextype, PrimitiveTopology topology);

    ~OpenGLIndexBuffer() override;

    void Bind() const override;
    void UnBind() const override;
    GLuint GetID(){return m_RendererID;}

    static void PrintOpenGLCurrent();

private:
    unsigned int m_RendererID = 0;
};

}