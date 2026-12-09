#include "Adachi/Renderer/Framebuffer.h"
#include "Adachi/Renderer/GraphicsAPI.h"

// Factroy pairs
// Window
#include "Adachi/Core/Window.h"
#include "Platform/GLFW/GLFWCreatedWindow.h"
// Renderer
#include "Adachi/Renderer/Renderer.h"
#include "Platform/OpenGL/OpenGLRenderer.h"

// Buffer
#include "Adachi/Renderer/Buffer.h"
#include "Platform/OpenGL/OpenGLBuffer.h"

// VertexArray
#include "Adachi/Renderer/VertexArray.h"
#include "Platform/OpenGL/OpenGLVertexArray.h"

// Shader
#include "Adachi/Renderer/Shader.h"
#include "Platform/OpenGL/OpenGLShader.h"

// Framebuffer
#include "Adachi/Renderer/Framebuffer.h"
#include "Platform/OpenGL/OpenGLFramebuffer.h"

// UniformBuffer
#include "Adachi/Renderer/UniformBuffer.h"
#include "Platform/OpenGL/OpenGLUniformbuffer.h"

// Texture
#include "Adachi/Renderer/Texture.h"
#include "Platform/OpenGL/OpenGLTexture.h"


#include <cstdint>
#include <memory>

namespace Adachi{
GraphicsAPI s_GraphicsAPI = GraphicsAPI::OpenGL;

std::unique_ptr<Window> Window::Create(const Window::Config& config){
    return std::make_unique<GLFWCreatedWindow>(config);
}

std::unique_ptr<Renderer> Renderer::Create(const Window& window){
    return std::make_unique<OpenGLRenderer>(window);
}

std::shared_ptr<VertexBuffer> VertexBuffer::Create(const void *data, uint32_t size, BufferLayout bufferlayout, PrimitiveTopology topology)
{
    return std::make_shared<OpenGLVertexBuffer>(data, size, std::move(bufferlayout), topology);
}

std::shared_ptr<IndexBuffer> IndexBuffer::Create(const void* data, uint32_t count, IndexType indextype, PrimitiveTopology topology)
{
    return std::make_shared<OpenGLIndexBuffer>(data, count, indextype, topology);
}

std::shared_ptr<VertexArray> VertexArray::Create()
{
    return std::make_shared<OpenGLVertexArray>();
}

std::shared_ptr<Shader> Shader::Create(const ShaderProgramSource& src)
{
    return std::make_shared<OpenGLShader>(src);
}

std::shared_ptr<Framebuffer> Framebuffer::CreateDefault(int32_t width, int32_t height, DepthSetting depthSetting)
{
    return std::make_shared<OpenGLDefaultFramebuffer>(width, height, depthSetting);
}

std::shared_ptr<Framebuffer> Framebuffer::CreateCustom(int32_t width, int32_t height, 
        DepthSetting depthSetting, 
        std::initializer_list<ColorAttachmentDescription> colorDesc)
{
    return std::make_shared<OpenGLCustomFramebuffer>(width, height, depthSetting, colorDesc);
}

std::shared_ptr<UniformBuffer> UniformBuffer::Create(const std::string& name, uint32_t bindingPoint, std::initializer_list<UniformElementWithName> elements)
{
    return std::make_shared<OpenGLUniformbuffer>(name, bindingPoint, elements);
}

std::shared_ptr<Texture> Texture::Create(ImageData& data, TextureSemantic semanic, TextureDesc desc)
{
    return std::make_shared<OpenGLTexture>(data, semanic, desc);
}

}