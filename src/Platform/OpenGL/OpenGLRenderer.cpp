// Put it on the top, or the glfw itself will include gl.h again.
// This way glfw can find gl.h has been included and won't do it again
#include "Adachi/Diagnostics/Log.h"
#include "Adachi/Renderer/Material.h"
#include "Adachi/Renderer/UniformBuffer.h"
#include "Adachi/Renderer/UniformValue.h"
#include "Platform/OpenGL/OpenGLBuffer.h"
#include <OpenGL/gl.h>
#include <glad/gl.h>
#include <memory>
#include <string>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>
#include <cstdint>
#include <unordered_map>
#include <utility>

#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Diagnostics/Profiler.h"
#include "Adachi/Renderer/RenderEnums.h"
#include "Adachi/Renderer/Renderer.h"
#include "OpenGLRenderer.h"
#include "Adachi/Renderer/VertexArray.h"

#include "OpenGLDebug.h"
#include "OpenGLFramebuffer.h"
#include "OpenGLShader.h"
#include "OpenGLUniformbuffer.h"
#include "OpenGLVertexArray.h"
#include "OpenGLTexture.h"


namespace Adachi {
OpenGLRenderer::OpenGLRenderer(const Window &window)
    : Renderer(window),
    m_Context(static_cast<GLFWwindow *>(window.GetNativeHandle())) 
    {}

OpenGLRenderer::~OpenGLRenderer(){}

void OpenGLRenderer::Init()
{
    ADACHI_PROFILE_FUNCTION();

    m_Context.MakeCurrent();
}

void OpenGLRenderer::BeginFrame()
{
    ADACHI_PROFILE_FUNCTION();

    // This should be move to beginpass?
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void OpenGLRenderer::EndFrame()
{
    ADACHI_PROFILE_FUNCTION();

    m_Context.SwapBuffers();
}

void OpenGLRenderer::SetupForImGUI()
{
    SetColorMask({true, true, true, true});
}

void OpenGLRenderer::BindShader(const Shader& shader)
{
    auto& openGLShader = static_cast<const OpenGLShader&>(shader);
    const GLuint shaderID = openGLShader.GetID();

    if (!m_StateCache.bindedShaderID || m_StateCache.bindedShaderID != shaderID)
    {
        openGLShader.Bind();
        m_StateCache.bindedShaderID = shaderID;
    }
}

// Bind TextureUnit According To Material
void OpenGLRenderer::BindTexture(const Texture& texture)
{
    auto& openGLTexture = static_cast<const OpenGLTexture&>(texture);
    auto id = openGLTexture.GetID();
    auto textureUnit = openGLTexture.GetTextureUnit();
    if(id != m_StateCache.bindedTexturesID[textureUnit])
    {
        texture.Bind();
        m_StateCache.bindedTexturesID[textureUnit] = id;
    }
}

void OpenGLRenderer::BindUniformBuffer(const UniformBuffer& uniformBuffer)
{
    auto& openGLUniformBuffer = static_cast<const OpenGLUniformbuffer&>(uniformBuffer);
    auto id = openGLUniformBuffer.GetID();
    auto bindingPoint = openGLUniformBuffer.GetBindingPoint();
    
    if(id != m_StateCache.bindedUniformBufferID[bindingPoint])
    {
        uniformBuffer.Bind();
        m_StateCache.bindedUniformBufferID[bindingPoint] = id;
    }
}

void OpenGLRenderer::Draw(VertexArray& vertexArray, IndexBuffer& indexBuffer)
{
    auto& openGLVertexArray = static_cast<OpenGLVertexArray&>(vertexArray);
    const auto& vertexArrayID = openGLVertexArray.GetID();

    if( !m_StateCache.bindedVertexArrayID || m_StateCache.bindedVertexArrayID != vertexArrayID)
    {
        openGLVertexArray.Bind();
        m_StateCache.bindedVertexArrayID = vertexArrayID;
    }

    auto& openGLIndexBuffer = static_cast<OpenGLIndexBuffer&>(indexBuffer);
    const auto& indexBufferID = openGLIndexBuffer.GetID();
    if( !m_StateCache.bindedIndexBufferID || m_StateCache.bindedIndexBufferID != indexBufferID)
    {
        openGLIndexBuffer.Bind();
        m_StateCache.bindedIndexBufferID = indexBufferID;
    }

    GLCall(glDrawElements(ToTopology(indexBuffer.GetTopology()), indexBuffer.GetCount(), GL_UNSIGNED_SHORT, 0));
};

void OpenGLRenderer::DrawPatch(VertexArray& vertexArray)
{
    auto& openGLVertexArray = static_cast<OpenGLVertexArray&>(vertexArray);
    const auto& vertexArrayID = openGLVertexArray.GetID();

    if( !m_StateCache.bindedVertexArrayID || m_StateCache.bindedVertexArrayID != vertexArrayID)
    {
        openGLVertexArray.Bind();
        m_StateCache.bindedVertexArrayID = vertexArrayID;
    }

    ADACHI_CORE_ASSERT(openGLVertexArray.PreparedForDrawPatch(), "Vertex Buffer or Patch setting empty");

    GLCall(glDrawArrays(GL_PATCHES, 0, openGLVertexArray.GetPatchSize()));
}

void OpenGLRenderer::SetDepthBuffer(const DepthSetting& depthSetup)
{
    if(!m_StateCache.depthTestEnabled || m_StateCache.depthTestEnabled != depthSetup.enabled)
    {
        if(depthSetup.enabled)
        {
            GLCall(glEnable(GL_DEPTH_TEST));
        }
        else 
        {
            GLCall(glDisable(GL_DEPTH_TEST));
        }
        m_StateCache.depthTestEnabled = depthSetup.enabled;
    }

    GLenum depthMaskEnabled = depthSetup.writeEnabled? GL_TRUE : GL_FALSE;
    if(!m_StateCache.depthMaskEnabled || m_StateCache.depthMaskEnabled != depthMaskEnabled)
    {
        glDepthMask(depthMaskEnabled);
        m_StateCache.depthMaskEnabled = depthMaskEnabled;
    }

    GLenum comparison;
    switch (depthSetup.comparison) {
        case CompareOperation::Never: 
            comparison = GL_NEVER;	
            break;
        case CompareOperation::Less:
            comparison = GL_LESS;	
            break;
        case CompareOperation::LessEqual:
            comparison = GL_LEQUAL;	
            break;
        case CompareOperation::Equal:
            comparison = GL_EQUAL;	
            break;
        case CompareOperation::GreaterEqual:
            comparison = GL_GEQUAL;	
            break;
        case CompareOperation::Greater:
            comparison = GL_GREATER;	
            break;
        case CompareOperation::NotEqual:
            comparison = GL_NOTEQUAL;	
            break;
        case CompareOperation::Always:
            comparison = GL_ALWAYS;
            break;
        default:
            ADACHI_CORE_INFO("OpenGL Topology not found: value = {}", static_cast<int>(depthSetup.comparison));
    }

    if(!m_StateCache.depthFunc || m_StateCache.depthFunc!=comparison)
    {
        glDepthFunc(comparison);
        m_StateCache.depthFunc = comparison;
    }

}

void OpenGLRenderer::SetColorMask(const ColorSetting& setting)
{
    const std::array<GLboolean, 4> value{
        static_cast<GLboolean>(setting.red   ? GL_TRUE : GL_FALSE),
        static_cast<GLboolean>(setting.green ? GL_TRUE : GL_FALSE),
        static_cast<GLboolean>(setting.blue  ? GL_TRUE : GL_FALSE),
        static_cast<GLboolean>(setting.alpha ? GL_TRUE : GL_FALSE)
    };
    if (m_StateCache.colorMask && *m_StateCache.colorMask == value)
        return;
    glColorMask(value[0], value[1], value[2], value[3]);
    m_StateCache.colorMask = value;
}

}