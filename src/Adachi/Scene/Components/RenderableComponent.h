#pragma once

#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Diagnostics/Log.h"
#include "Adachi/Renderer/Renderable.h"
#include "Adachi/Renderer/UniformValue.h"
#include "Component.h"
#include "Adachi/Scene/Entity.h"
#include "Adachi/Scene/Scene.h"
#include "Adachi/Scene/Render/RenderScene.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace Adachi{

class RenderableComponent: public Component
{
public:
    using ParameterResolver = std::function<UniformValue(const Scene&, const Entity&, const RenderablePart&)>;
    static constexpr uint32_t InvalidPartIndex = std::numeric_limits<uint32_t>::max();

    RenderableComponent(uint32_t passNum, RenderScene* renderScene):
        m_PassNum(passNum), m_RenderScene(renderScene)
    {}

    RenderableComponent(const RenderableComponent&) = delete;
    RenderableComponent(RenderableComponent&&) = delete;

    RenderableComponent& operator=(const RenderableComponent&) = delete;
    RenderableComponent& operator=(RenderableComponent&&) = delete;

    uint32_t AddRenderablePart(RenderablePart part, bool& success)
    {
        auto renderablePart = std::make_shared<RenderablePart>(std::move(part));

        if (!renderablePart ||
            !renderablePart->materialAsset ||
            !renderablePart->meshAsset)
        {
            ADACHI_CORE_ERROR_AT(
                "Renderable part requires a material and mesh");

            return InvalidPartIndex;
        }

        if (m_RenderableParts.size() >= InvalidPartIndex)
        {
            ADACHI_CORE_ERROR_AT("Too many renderable parts");
            return InvalidPartIndex;
        }

        const auto& materials = renderablePart->materialAsset->m_MaterialForPass;
        for (const auto& [passIndex, material] : materials)
        {
            if (passIndex >= m_PassNum)
            {
                ADACHI_CORE_ERROR_AT(
                    "Material pass index {} exceeds pass count {}",
                    passIndex,
                    m_PassNum);

                return InvalidPartIndex;
            }
        }

        ParameterBinding newBindings;
        newBindings.bindings.resize(m_PassNum);

        const auto required = m_RenderableParts.size() + 1;
        m_RenderableParts.reserve(required);
        m_ParameterBindings.reserve(required);
        m_InstanceHandles.reserve(required);
        
        const uint32_t index = static_cast<uint32_t>(m_RenderableParts.size());

        m_ParameterBindings.push_back(std::move(newBindings));
        m_RenderableParts.push_back(std::move(renderablePart));
        // An default invalid handle, which wait for the register during the next Sync.
        m_InstanceHandles.emplace_back();

        success = true;
        return index;
    }

    bool RemoveRenderablePart(uint32_t renderableIndex)
    {
        if (renderableIndex >= m_RenderableParts.size())
            return false;

        RemoveRegisteredInstance(renderableIndex);

        m_RenderableParts.erase(m_RenderableParts.begin() + renderableIndex);
        m_ParameterBindings.erase(m_ParameterBindings.begin() + renderableIndex);
        m_InstanceHandles.erase(m_InstanceHandles.begin() + renderableIndex);

        return true;
    }

    bool AddParameterBinding(uint32_t renderableIndex, uint32_t passIndex, const std::string& name, ParameterResolver resolver)
    {
        if (renderableIndex >= m_RenderableParts.size())
        {
            ADACHI_CORE_ERROR_AT(
                "Renderable index {} out of bounds",
                renderableIndex);

            return false;
        }

        if (passIndex >= m_PassNum)
        {
            ADACHI_CORE_ERROR_AT(
                "Pass index {} out of bounds",
                passIndex);

            return false;
        }

        if (!resolver)
        {
            ADACHI_CORE_ERROR_AT(
                "Parameter {} requires a resolver",
                name);

            return false;
        }

        const auto& materials = m_RenderableParts[renderableIndex]->materialAsset->m_MaterialForPass;
        if (materials.find(passIndex) == materials.end())
        {
            ADACHI_CORE_ERROR_AT(
                "Renderable {} has no material for pass {}",
                renderableIndex,
                passIndex);

            return false;
        }

        auto& bindings = m_ParameterBindings[renderableIndex].bindings[passIndex];
        bindings.insert_or_assign(name, std::move(resolver));
        
        return true;
    }

    bool SetRenderablePartVisibility(uint32_t renderableIndex, bool isVisible)
    {
        if (renderableIndex >= m_RenderableParts.size())
        {
            ADACHI_CORE_ERROR_AT(
                "Renderable index {} out of bounds",
                renderableIndex);

            return false;
        }

        m_RenderableParts[renderableIndex]->visible = isVisible;

        return true;
    }

    // set renderable parts visibility
    // change flag that determines whether to take part in the update process

    // The outer loop will call Sync, and all renderableParts will be visible
    void Enable() noexcept
    {
        ADACHI_APP_INFO("To burn: Enabled");
        m_Enabled = true;

        for(auto& rp: m_RenderableParts)
        {
            rp->visible = true;
        }
    }

    // The outer loop won't call Sync, and all renderableParts will be invisible
    void Disable() noexcept
    {
        m_Enabled = false;

        for(auto& rp: m_RenderableParts)
        {
            rp->visible = false;
        }
    }

    bool Sync(const Scene& scene, const Entity& owner, RenderScene& renderScene)
    {
        //ADACHI_APP_INFO("To burn: Syncing.");
        
        if (m_RenderScene && m_RenderScene != &renderScene)
        {
            ADACHI_CORE_ERROR_AT(
                "Detach component before changing RenderScene");

            return false;
        }

        m_RenderScene = &renderScene;

        bool success = true;

        for (std::size_t i = 0; i < m_RenderableParts.size(); ++i)
        {
            const auto& part = m_RenderableParts[i];

            //ADACHI_APP_INFO("To burn: Transform of index {}: {}", i, UniformValueToString(part->transform.GetLocalMatrix()));

            if (!part || !part->materialAsset || !part->meshAsset)
            {
                ADACHI_CORE_ERROR_AT(
                    "Renderable part {} has invalid resources", i);

                RemoveRegisteredInstance(i);
                success = false;
                continue;
            }

            RenderHandle& handle = m_InstanceHandles[i];

            if (!handle.IsValid())
            {
                RenderableInstance initialInstance{};

                initialInstance.m_Material = part->materialAsset;
                initialInstance.m_MeshAsset = part->meshAsset;
                initialInstance.m_ShouldDraw.assign(m_PassNum, false);
                initialInstance.m_Values.resize(m_PassNum);

                handle = renderScene.Register(std::move(initialInstance));

                //ADACHI_CORE_INFO("To burn: New render instance registered.");
            }

            RenderableInstance* instance = renderScene.Find(handle);

            if (!instance)
            {
                // A nonempty but stale handle indicates a lifecycle error.
                ADACHI_CORE_ERROR_AT("Invalid instance handle for part {}", i);
                continue;
            }

            // Update the existing instance.
            instance->m_Material = part->materialAsset;
            instance->m_MeshAsset = part->meshAsset;

            for (uint32_t pass = 0; pass < m_PassNum; ++pass)
            {
                instance->m_ShouldDraw[pass] = false;
            }

            for (const auto& [passIndex, material] :part->materialAsset->m_MaterialForPass)
            {
                // Validate passIndex < m_PassNum before indexing.
                instance->m_ShouldDraw[passIndex] = part->visible;

                auto& values = instance->m_Values[passIndex];
                const auto& bindings = m_ParameterBindings[i].bindings[passIndex];

                for (const auto& [name, resolver] : bindings)
                {
                    //ADACHI_CORE_INFO("To burn: Setting up uniform {} of value {}", name, UniformValueToString(resolver(scene, owner, *part)));
                    
                    values.insert_or_assign(
                        name,
                        resolver(scene, owner, *part));
                }
            }
        }

        return success;
    }

    void DetachFromRenderScene()
    {
        if (!m_RenderScene)
            return;

        for (std::size_t i = 0; i < m_InstanceHandles.size(); ++i)
            RemoveRegisteredInstance(i);

        m_RenderScene = nullptr;
    }
private:
    void RemoveRegisteredInstance(std::size_t index)
    {
        RenderHandle& handle = m_InstanceHandles[index];

        if (m_RenderScene && handle.IsValid())
            m_RenderScene->Remove(handle);

        handle = {};
    }

    uint32_t m_PassNum;
    bool m_Enabled = true;

    std::vector<std::shared_ptr<RenderablePart>> m_RenderableParts;

    struct ParameterBinding
    {
        std::vector<uint32_t> passIndices;
        std::vector<std::unordered_map<std::string, ParameterResolver>> bindings;
    };
    std::vector<ParameterBinding> m_ParameterBindings;

    RenderScene* m_RenderScene = nullptr;
    std::vector<RenderHandle> m_InstanceHandles;
};

}