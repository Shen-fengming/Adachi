#include "Material.h"
#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Diagnostics/Log.h"
#include "Adachi/Renderer/RenderEnums.h"
#include "Adachi/Renderer/UniformValue.h"
#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>

namespace Adachi
{
void Material::AddMaterialForPass(
    size_t passIndex,
    std::shared_ptr<Shader> shader, 
    std::unordered_map<std::string, UniformElement> shaderUniformGroup,
    std::unordered_map<std::string, MaterialForPass::SamplerInfo> texturesGroup,
    std::unordered_map<std::string, MaterialForPass::UniformBlockInfo> uniformBufferGroup
)
{
    size_t index = m_MaterialForPass.size();

    for(auto& [name, uniform]: shaderUniformGroup)
    {
        auto result = shader->ExamineUniformValue(name, uniform.Value);

        if(!result)
        {
            ADACHI_CORE_ERROR_AT("Material {}, Pass {}'s shader uniform examine failed.", m_Name, index);
            return;
        }
    }

    for(auto& [name, textures]: texturesGroup)
    {
        auto result = shader->ExamineTexture(name, textures.Textures);

        if(!result)
        {
            ADACHI_CORE_ERROR_AT("Material {}, Pass {}'s texture examine failed.", m_Name, index);
            return;
        }
    }

    for(auto& [name, uniformBuffer]: uniformBufferGroup)
    {
        auto result = shader->ExamineUniformBuffer(name, uniformBuffer.Buffer);

        if(!result)
        {
            ADACHI_CORE_ERROR_AT("Material {}, Pass {}'s uniform buffer examine failed.", m_Name, index);
            return;
        }
    }
    // All good, save to cache

    MaterialForPass mat;
    mat.Shader = std::move(shader);
    mat.ShaderUniformGroup = std::move(shaderUniformGroup);
    mat.TexturesGroup = std::move(texturesGroup);
    mat.UniformBufferGroup = std::move(uniformBufferGroup);

    m_MaterialForPass.insert_or_assign(passIndex, std::move(mat));
}

void Material::SetUniformValue(size_t passIndex, const std::string& uniformName, const UniformValue& uniformValue)
{
    auto it = m_MaterialForPass.find(passIndex);
    if(it == m_MaterialForPass.end())
    {
        ADACHI_CORE_ERROR_AT("Pass {} not found in material {}",
            passIndex,
            m_Name
        );
        return;
    }
    auto& pass = it->second;

    auto it2 = pass.ShaderUniformGroup.find(uniformName);
    if(it2 == pass.ShaderUniformGroup.end())
    {
        ADACHI_CORE_ERROR_AT("Shader uniform named {} not found in pass {}",
            uniformName,
            passIndex
        );
    }
    auto& oldElement = it2->second;
    UniformElement newElement{uniformValue};

    if(newElement.ElementCount != oldElement.ElementCount)
    {
        ADACHI_CORE_ERROR_AT("Material {}, pass {}, uniform name {}: Element count expect {}, get {}.",
            m_Name,
            passIndex,
            uniformName,
            oldElement.ElementCount,
            newElement.ElementCount
        );
        return;
    }

    if(newElement.Type != oldElement.Type)
    {
        ADACHI_CORE_ERROR("Material {}, pass {}, uniform name {}: Type expect {}, get {}.",
            m_Name,
            passIndex,
            uniformName,
            ToString(oldElement.Type),
            ToString(newElement.Type)
        );
        return;
    }

    oldElement = newElement;
}

}