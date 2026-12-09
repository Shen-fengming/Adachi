#pragma once

#include <initializer_list>
#include <memory>
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

#include "Adachi/Renderer/UniformBuffer.h"
#include "RenderEnums.h"
#include "Buffer.h"
#include "UniformValue.h"
#include "Shader.h"
#include "Texture.h"


namespace Adachi{

struct MaterialForPass
{
    std::shared_ptr<Shader> Shader;

    struct SamplerInfo{
        std::vector<std::shared_ptr<Texture>> Textures;
        std::vector<int32_t> TextureUnits;

        SamplerInfo(std::initializer_list<std::shared_ptr<Texture>> textures)
        : Textures(textures)
        {
            TextureUnits.reserve(Textures.size());

            for (const auto& texture : Textures)
                TextureUnits.push_back(texture->GetTextureUnit());
        }
    };
    std::unordered_map<std::string, SamplerInfo> TexturesGroup;

    std::unordered_map<std::string, UniformElement> ShaderUniformGroup;

    struct UniformBlockInfo{
        std::shared_ptr<UniformBuffer> Buffer;
        int32_t BindingPoint;

        UniformBlockInfo(std::shared_ptr<UniformBuffer> uniformBuffer)
        : Buffer(uniformBuffer),BindingPoint(uniformBuffer->GetBindingPoint())
        {}
    };
    std::unordered_map<std::string, UniformBlockInfo> UniformBufferGroup;
};

// Material Check result

struct Material{
    Material(const std::string& name): m_Name(name), m_Id(GenerateMaterialId()){}

    void AddMaterialForPass(
        size_t passIndex,
        std::shared_ptr<Shader> shader, 
        std::unordered_map<std::string, UniformElement> shaderUniformValueGroup,
        std::unordered_map<std::string, MaterialForPass::SamplerInfo> texturesGroup,
        std::unordered_map<std::string, MaterialForPass::UniformBlockInfo> uniformBufferGroup
    );

    uint64_t GetID() const {return m_Id;}
    
    // Modify
    void SetUniformValue(size_t passIndex, const std::string& uniformName, const UniformValue& uniformValue);
    // SetTexture
    // SetUniformBuffer

    // To abondon
    Shader& GetShader(PassName technique) const;
    const MaterialForPass& GetCurrentPassMaterial(PassName technique) const;
    const PrimitiveTopology& GetCurrentTopology(PassName technique) const;

    uint64_t GenerateMaterialId()
    {
        static std::atomic<uint64_t> next{1}; // 0 means invalid
        return next.fetch_add(1, std::memory_order_relaxed);
    }

    std::string m_Name;
    std::unordered_map<uint32_t, MaterialForPass> m_MaterialForPass;

    uint64_t m_Id;
};

}