#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <span>
#include <unordered_map>
#include <vector>

#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Renderer/RenderEnums.h"
#include "Adachi/Renderer/Renderable.h"

namespace Adachi{

inline constexpr uint32_t InvalidRenderIndex = std::numeric_limits<uint32_t>::max();

struct RenderHandle {
    uint32_t slot = InvalidRenderIndex;
    uint64_t generation = 0;

    // Checks whether the handle is nonempty.
    // RenderScene::Find() checks whether it still identifies a live instance.
    bool IsValid() const noexcept
    {
        return slot != InvalidRenderIndex;
    }

    bool operator==(const RenderHandle&) const = default;
};

struct RenderSlot {
    uint32_t denseIndex = InvalidRenderIndex;
    uint64_t generation = 1;
    bool occupied = false;
};

class RenderScene {
public:
    RenderScene() = default;

    // Avoid accidentally duplicating a scene and its handle identities.
    RenderScene(const RenderScene&) = delete;
    RenderScene& operator=(const RenderScene&) = delete;

    RenderHandle Register(RenderableInstance instance);

    bool Update(RenderHandle handle,RenderableInstance instance);

    bool Remove(RenderHandle handle);

    RenderableInstance* Find(RenderHandle handle) noexcept;

    std::span<const RenderableInstance> GetInstances() const noexcept;

    void SetColorSetting(uint32_t passIndex, const ColorSetting& colorSetting)
    {
        m_ColorSettings.insert_or_assign(passIndex,colorSetting);
    }
    
    const ColorSetting* GetColorSetting(uint32_t passIndex)
    {
        auto it = m_ColorSettings.find(passIndex);
        if(it == m_ColorSettings.end())
        {
            return nullptr;
        }
        else {
            return &it->second;
        }
    }

private:
    bool Contains(RenderHandle handle) const noexcept;

    // Reserve geometrically so repeated registration does not cause
    // an allocation on every insertion.
    template<class T>
    static bool EnsureCapacity(
        std::vector<T>& values,
        std::size_t required)
    {
        const std::size_t current = values.capacity();
        if (required <= current)
            return true;

        const std::size_t maximum = values.max_size();

        if (required > maximum)
        {
            ADACHI_CORE_ERROR_AT("RenderScene capacity exceeded");
            return false;
        }

        const std::size_t grown =
            current == 0 ? 
                (maximum < 8 ? maximum : 8) // current == 0 -> Manually choose min{8, maximum}
                : (current > maximum / 2 ? maximum : current * 2);

        values.reserve(grown < required ? required : grown);

        return true;
    }

    std::vector<RenderableInstance> m_Instances;
    std::vector<RenderSlot> m_Slots;
    std::vector<uint32_t> m_DenseToSlot;
    std::vector<uint32_t> m_FreeSlots;

    std::unordered_map<uint32_t, ColorSetting> m_ColorSettings;
};

}