#pragma once
#include <cstdint>
#include <string_view>
#include <glm/glm.hpp>

namespace Adachi {

// The render technique of current pass, to let material provide the write info
enum class PassName { Geometry, Shadow, DepthOnly, Picking };
constexpr std::string_view ToString(PassName value) noexcept
{
    switch (value)
    {
        case PassName::Geometry:  return "Geometry";
        case PassName::Shadow:    return "Shadow";
        case PassName::DepthOnly: return "DepthOnly";
        case PassName::Picking:   return "Picking";
    }

    return "Unknown";
}

enum class PrimitiveTopology { TriangleList, TriangleStrip, LineList, LineStrip, PointList };

enum class CompareOperation { Never, Less, LessEqual, Equal, GreaterEqual, Greater, NotEqual, Always };

struct DepthSetting
{
    bool enabled = true;
    bool writeEnabled = true;
    CompareOperation comparison = CompareOperation::Less;

    bool operator==(const DepthSetting& other) const = default;
};

struct ColorSetting
{
    bool red;
    bool green;
    bool blue;
    bool alpha;
};

struct AlphaSetting
{
    bool alphaClipping = false;
    float alphaCutoff = 0.5f;
};

/// Settings for a terrain grid on the XZ plane.
/// Width, depth, and patch counts must be positive.
struct TerrainMeshDesc
{
    float width = 1.0f;   ///< Total extent along X, in world units.
    float depth = 1.0f;   ///< Total extent along Z, in world units.

    uint32_t patchesX = 1; ///< Number of patches along X.
    uint32_t patchesZ = 1; ///< Number of patches along Z.

    uint32_t controlPointsPerPatch = 4; ///< Four for quad patches.

    // the start texture uv of the point with (xmin, 0, zmin) and the increment along the 2 axis
    float ustart = 0.0f;
    float vstart = 0.0f;
    float uincrement = 1.0f;
    float vincrement = 1.0f;

    /// Number of vertices when each patch stores its own control points.
    [[nodiscard]] uint64_t VertexCount() const
    {
        return uint64_t{controlPointsPerPatch} * patchesX * patchesZ;
    }
};

// Of framebuffer color attachment & shader program output
enum class ColorFormat {
    R8,
    RGBA8,
    R16F,
    RG16F,
    RGBA16F,
    R32F,
    R32I,
    R32UI,
};

enum class ColorComponentType {
    Float,         // Floating-point or normalized storage
    SignedInteger,
    UnsignedInteger,
};

static constexpr ColorComponentType ToColorComponentType(ColorFormat format)
{
    switch (format) {
    case ColorFormat::R8:
    case ColorFormat::RGBA8:
    case ColorFormat::R16F:
    case ColorFormat::RG16F:
    case ColorFormat::RGBA16F:
    case ColorFormat::R32F:
        return ColorComponentType::Float;

    case ColorFormat::R32I:
        return ColorComponentType::SignedInteger;

    case ColorFormat::R32UI:
        return ColorComponentType::UnsignedInteger;
    }

    throw std::invalid_argument("Unknown ColorFormat");
}

using ColorClearValue = std::variant<
    glm::vec4,
    glm::ivec4,
    glm::uvec4
>;

enum class LoadOperation { Load, Clear, DontCare };

}