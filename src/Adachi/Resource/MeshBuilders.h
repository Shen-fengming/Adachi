#pragma once

#include "Adachi/Renderer/Mesh.h"
#include "Adachi/Renderer/RenderEnums.h"
#include <memory>

namespace Adachi::MeshBuilders
{
    /// Builds a terrain control-point grid for quad tessellation.
    /// @param desc Grid dimensions, spacing, and generation settings.
    /// @return A newly allocated mesh asset.
    std::shared_ptr<MeshAsset> BuildTerrain(const TerrainMeshDesc& desc);
}