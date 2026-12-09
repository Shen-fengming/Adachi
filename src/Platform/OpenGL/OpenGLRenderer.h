#pragma once

#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Renderer/Buffer.h"
#include "Adachi/Renderer/Material.h"
#include "Adachi/Renderer/RenderEnums.h"
#include "Adachi/Renderer/Renderer.h"
#include "Adachi/Core/Window.h"

#include "Adachi/Renderer/Shader.h"
#include "Adachi/Renderer/UniformBuffer.h"
#include "Adachi/Renderer/VertexArray.h"

#include "OpenGLContext.h"
#include "OpenGLTexture.h"
#include <cstdint>
#include <optional>
#include <unordered_map>

constexpr size_t MaxShaderResources = 256;

namespace Adachi {

// The requirement to satisfy for a shader to run correctly 
struct ResourceMasks{
    std::bitset<MaxShaderResources> textures;
    std::bitset<MaxShaderResources> shaderUniforms;
    //std::bitset<MaxShaderResources> uniformBuffers;
};

// Created when the renderer binds the material(which is the first binded material that uses such shader) for the first time
// Don't deal with shader recompile
// Tracks shader resource requirements.
// Draw validation must additionally check geometry and render-target state.
struct ShaderRequirements
{
    std::unordered_map<std::string, uint32_t> textureIndices;            // <samplerName, maskIndex>
    std::unordered_map<std::string, uint32_t> shaderUniformIndices;     // <uniformName, maskIndex>
    // std::unordered_map<std::string, uint32_t> uniformBufferIndices;     // <uniformName, maskIndex>

    ResourceMasks required;

    // VertexInputRequirements vertexInputs;
    // RenderTargetRequirements renderTargets;
};

// key for the storage in renderer's material pass requirements storage
struct MaterialRequirementKey
{
    uint64_t ID;
    size_t passIndex;

    bool operator==(const MaterialRequirementKey& other) const {
        return ID == other.ID && passIndex == other.passIndex;
    }
};

// The Remained part of ShaderRequirements after the MaterialPassRequirements
// Created after a binding material operation is operted
// Not a same class with ShaderRequirements because I tried to make it small
struct PendingDrawRequirements
{
    std::shared_ptr<const ShaderRequirements> shader;

    ResourceMasks required;

    // VertexInputRequirements vertexInputs;
    // RenderTargetRequirements renderTargets;
};

class OpenGLStateCache
{
public:
    std::optional<Rect> viewport;

    std::optional<GLuint> bindedFramebufferID;
    std::optional<GLuint> bindedShaderID;
    std::optional<GLuint> bindedVertexArrayID;
    std::optional<GLuint> bindedIndexBufferID;
    std::unordered_map<GLuint, GLuint> bindedTexturesID;    // <texture unit, texture id>
    std::unordered_map<GLuint, GLuint> bindedUniformBufferID;    // <texture unit, texture id>

    std::optional<GLenum> topology;

    std::optional<bool> depthTestEnabled;
    std::optional<GLboolean> depthMaskEnabled;
    std::optional<GLenum> depthFunc;

    std::optional<std::array<GLboolean, 4>> colorMask;
};

// Operate on the data maintained or acquired by RenderPipeline
class OpenGLRenderer final: public Renderer{
public:
    explicit OpenGLRenderer(const Window& window);
    ~OpenGLRenderer() override;
public:
    void Init() override;

    void BeginFrame() override;
    void EndFrame() override;

    void BindShader(const Shader& shader) override;
    void BindTexture(const Texture& texture) override;
    void BindUniformBuffer(const UniformBuffer& uniformBuffer) override;

    void SetDepthBuffer(const DepthSetting& depthSetup) override;
    void SetColorMask(const ColorSetting& setting) override;

    void Draw(VertexArray& vertexArray, IndexBuffer& indexBuffer) override;
    void DrawPatch(VertexArray& vertexArray) override;

private:
    OpenGLContext m_Context;
    OpenGLStateCache m_StateCache;

    static constexpr GLenum ToTopology(PrimitiveTopology topology)
    {
        switch (topology)
        {
            case PrimitiveTopology::TriangleList:  
                return GL_TRIANGLES;
                break;
            case PrimitiveTopology::TriangleStrip: 
                return GL_TRIANGLE_STRIP;
                break;
            case PrimitiveTopology::LineList:      
                return GL_LINES;
                break;
            case PrimitiveTopology::LineStrip:     
                return GL_LINE_STRIP;
                break;
            case PrimitiveTopology::PointList:     
                return GL_POINTS;
                break;
            default: 
                ADACHI_CORE_ERROR_AT("Topology unknown, return triangle list.")
                return GL_TRIANGLES;
        }
    }

// old
public:
    void SetupForImGUI() override;
private:
    friend class RenderEncoder;

    
};

}