#include "RenderScene.h"
#include "Adachi/Diagnostics/Debug.h"

namespace Adachi {

bool RenderScene::Contains(RenderHandle handle) const noexcept
{
    if (handle.slot >= m_Slots.size())
        return false;

    const RenderSlot& slot = m_Slots[handle.slot];

    return slot.occupied &&
           slot.generation == handle.generation;
}

RenderHandle RenderScene::Register(RenderableInstance instance)
{
    bool success = true;
    if (m_Instances.size() >= InvalidRenderIndex)
    {
        ADACHI_CORE_ERROR_AT("Too many render instances.")
        success = false;
    }

    const bool hasReuseSlot = !m_FreeSlots.empty();

    if (!hasReuseSlot && m_Slots.size() >= InvalidRenderIndex)
    {
        ADACHI_CORE_ERROR_AT("Too many render slots.")
        success = false;
    }

    // the new instance:
    // added to the end of both vectors
    success &= EnsureCapacity(m_Instances, m_Instances.size() + 1);
    success &= EnsureCapacity(m_DenseToSlot, m_DenseToSlot.size() + 1);
    const uint32_t denseIndex = static_cast<uint32_t>(m_Instances.size());

    // the new slot: 
    // replaced the first free slot
    // or added to the end of slot vector
    uint32_t slotIndex;
    if(hasReuseSlot)
    {
        slotIndex = m_FreeSlots.back();
        m_FreeSlots.pop_back();
    }
    else {
        success &= EnsureCapacity(m_FreeSlots, m_Slots.size() + 1);
        slotIndex = static_cast<uint32_t>(m_Slots.size());
        m_Slots.emplace_back();
    }
    RenderSlot& slot = m_Slots[slotIndex];
    if(slot.occupied)
    {
        ADACHI_CORE_ERROR_AT("Slot is occupied.")
        success = false;
    }

    if(!success)
    {
        return RenderHandle{};
    }

    m_Instances.push_back(std::move(instance));
    m_DenseToSlot.push_back(slotIndex);
    slot.denseIndex = denseIndex;
    slot.occupied = true;
    return RenderHandle{
        slotIndex,
        slot.generation
    };
}

bool RenderScene::Update(RenderHandle handle, RenderableInstance instance)
{
    if (!Contains(handle))
        return false;

    const uint32_t denseIndex = m_Slots[handle.slot].denseIndex;

    m_Instances[denseIndex] = std::move(instance);

    return true;
}

bool RenderScene::Remove(RenderHandle handle)
{
    if (!Contains(handle))
        return false;

    RenderSlot& removedSlot = m_Slots[handle.slot];

    const uint32_t removedIndex = removedSlot.denseIndex;

    const uint32_t lastIndex = static_cast<uint32_t>(m_Instances.size() - 1);

    if (removedIndex != lastIndex)
    {
        // Move the last instance into the hole.
        m_Instances[removedIndex] = std::move(m_Instances[lastIndex]);

        const uint32_t movedSlotIndex = m_DenseToSlot[lastIndex];

        // Repair both directions of the mapping.
        m_DenseToSlot[removedIndex] = movedSlotIndex;
        m_Slots[movedSlotIndex].denseIndex = removedIndex;
    }

    m_Instances.pop_back();
    m_DenseToSlot.pop_back();

    removedSlot.denseIndex = InvalidRenderIndex;
    removedSlot.occupied = false;

    // Never wrap the generation: retire an exhausted slot instead.
    if (removedSlot.generation != std::numeric_limits<uint64_t>::max())
    {
        ++removedSlot.generation;
        m_FreeSlots.push_back(handle.slot);
    }

    return true;
}

RenderableInstance* RenderScene::Find(RenderHandle handle) noexcept
{
    if (!Contains(handle))
        return nullptr;

    return &m_Instances[m_Slots[handle.slot].denseIndex];
}

std::span<const RenderableInstance> RenderScene::GetInstances() const noexcept
{
    return std::span<const RenderableInstance>{
        m_Instances.data(),
        m_Instances.size()
    };
}
}