#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

#include "Adachi/Renderer/Material.h"
#include "Adachi/Renderer/RenderEnums.h"
#include "Adachi/Scene/Render/RenderScene.h"
#include "Adachi/Renderer/Renderable.h"
#include "Adachi/Renderer/Renderer.h"
#include "Adachi/Renderer/UniformBuffer.h"

namespace Adachi {

class RenderEncoder{
public:
    RenderEncoder(Renderer& renderer, PassName technique, std::unordered_map<std::string, std::unique_ptr<UniformBuffer>>& buffers):
    m_Renderer(renderer), m_Technique(technique), m_UniformBuffers(buffers)
    {
    }
public:
    void SetUniformBuffer(const std::string& bufferName, const std::string& elementName, const UniformValue& elementValue);
    //void SetShaderUniform(const Renderable& renderable, const std::string& uniformName, const UniformValue& uniformValue);
    void SetShaderUniformOfRenderable(const RenderablePart& renderable, const std::string& uniformName, const UniformValue& uniformValue);
    void BindMaterialOf(const RenderablePart& renderable);

    void Draw(const RenderablePart& renderable);
    
private:
    Renderer& m_Renderer;
    std::unordered_map<std::string, std::unique_ptr<UniformBuffer>>& m_UniformBuffers;
    PassName m_Technique;
};

struct RenderPassDesc{
    std::string name;
    std::shared_ptr<Framebuffer> framebuffer;
    
    DepthSetting depthSetting;
    ColorSetting colorSetting;
};

class RenderPipeline{
public:
    RenderPipeline() = default;
    ~RenderPipeline() = default;

    void AddPass(RenderPassDesc rpd) 
    {
        m_PassDescs.push_back(std::move(rpd));
        ++m_PassCount;
    }
    
    void AddUniformBuffer(const std::string& name, std::unique_ptr<UniformBuffer> uniformBuffer)
    {
        m_UniformBuffers[name] = std::move(uniformBuffer);
    }

    void Execute(Renderer& renderer, RenderScene& scene);
private:
    void BeginPass(Renderer& renderer, uint32_t passIndex, RenderScene& scene);
    void BindMaterial(Renderer& renderer, MaterialForPass& material, uint32_t passIndex);

    std::unordered_map<std::string, std::unique_ptr<UniformBuffer>> m_UniformBuffers;

    // new
    std::vector<RenderPassDesc> m_PassDescs;
    uint32_t m_PassCount;   // Execute from min to max
    std::vector<std::vector<size_t>> m_Drawables; // Drawable of every pass
    
    // windowsize
};

}