#include "RenderPipeline.h"

#include "Adachi/Diagnostics/Log.h"
#include "Adachi/Renderer/Material.h"
#include "Adachi/Renderer/RenderEnums.h"
#include "Adachi/Renderer/Renderer.h"
#include "Adachi/Renderer/UniformValue.h"
#include "Adachi/Scene/Render/RenderScene.h"
#include "imgui.h"
#include <cstdint>
#include <imgui_impl_glfw.h>
#include "imgui_impl_opengl3.h"

namespace Adachi {

#pragma region RenderPipeline Old
// void RenderPipeline::Execute(Renderer& renderer, Scene& scene)
// {
//     renderer.BeginFrame();

//     renderer.SetupForImGUI();

//     ImGui::Render();
//     ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

//     renderer.EndFrame();
// }

#pragma endregion

#pragma region New

void RenderPipeline::Execute(Renderer& renderer, RenderScene& scene)
{
    // Sort(Drawable and Cull)
    const auto& instances = scene.GetInstances();
    //ADACHI_CORE_INFO("To burn: Instance Size: {}", instances.size());

    m_Drawables.clear();
    for(int i = 0; i < m_PassCount; i ++)
    {
        std::vector<size_t> drawables;
        for(size_t j=0; j< instances.size();j++)
        {
            if(instances[j].m_ShouldDraw[i])    // Cull to complete
                drawables.push_back(j);
        }
        m_Drawables.push_back(std::move(drawables));
    }

    // Frame begin
    renderer.BeginFrame();

    // Loop for every Pass
    for(int i = 0; i < m_PassCount; i++)
    {
        BeginPass(renderer, i, scene);

        auto& drawables = m_Drawables[i];
        auto size = drawables.size();

        //ADACHI_CORE_INFO("Drawable Size: {}", size);
        for(int j=0; j<size;j++)
        {
            auto& instance = instances[drawables[j]];

            auto& material = instance.m_Material->m_MaterialForPass[i];
            BindMaterial(renderer, material, i);

            auto& shader = *material.Shader;
            auto& uniformValues = instance.m_Values[i];
            for(auto& [name, value] : uniformValues)
            {
                shader.SetUniformValue(name, value);
            }

            auto& meshes = instance.m_MeshAsset->Meshes;
            for(auto& mesh: meshes)
            {
                renderer.Draw(*mesh->GetVertexArray(), *mesh->GetIndexBuffer());
            }
        }
    }
    // ImGUI pass

    renderer.SetColorMask({true, true, true, true});

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    renderer.EndFrame();
}

void RenderPipeline::BeginPass(Renderer& renderer, uint32_t passIndex, RenderScene& scene)
{
    auto& passInfo = m_PassDescs[passIndex];

    auto sceneSetting = scene.GetColorSetting(passIndex);
    if(sceneSetting)
    {
        renderer.SetColorMask(*sceneSetting);
    }
    else {
        renderer.SetColorMask(passInfo.colorSetting);

    }
    renderer.SetDepthBuffer(passInfo.depthSetting);
    
    auto& framebuffer = passInfo.framebuffer;
    framebuffer->Bind();
    framebuffer->ClearBuffer();
}

void RenderPipeline::BindMaterial(Renderer& renderer, MaterialForPass& material, uint32_t passIndex)
{
    auto& shader = *material.Shader;
    renderer.BindShader(shader);

    for(auto& [name, samplerInfo]: material.TexturesGroup)
    {
        for(auto& texture: samplerInfo.Textures)
        {
            renderer.BindTexture(*texture);
        }
        shader.SetTextureUnit(name, samplerInfo.TextureUnits);
    }

    for(auto& [name, uniformBufferInfo]: material.UniformBufferGroup)
    {
        renderer.BindUniformBuffer(*uniformBufferInfo.Buffer);

        shader.SetUniformBufferBinding(name, uniformBufferInfo.BindingPoint);
    }

    for(auto& [name, element] : material.ShaderUniformGroup)
    {
        shader.SetUniformValue(name, element.Value);
    }
}
#pragma endregion
}