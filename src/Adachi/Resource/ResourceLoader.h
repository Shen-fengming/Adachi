#pragma once

#include "Adachi/Renderer/Buffer.h"
#include "Adachi/Renderer/Texture.h"
#include <string>
#include <filesystem>

#include <assimp/matrix4x4.h>

class aiScene;
class aiNode;
class aiMesh;

namespace Adachi {

#pragma region Model
class BufferLayout;
class ImageData;

enum class ModelPart : std::uint32_t {
    None       = 0,
    Meshes     = 1 << 0,
    Materials  = 1 << 1,
    Textures   = 1 << 2,
    Skeleton   = 1 << 3,
    Animations = 1 << 4
};

constexpr ModelPart operator|(ModelPart lhs, ModelPart rhs)
{
    return static_cast<ModelPart>(
        static_cast<std::uint32_t>(lhs) |
        static_cast<std::uint32_t>(rhs)
    );
}

constexpr bool HasPart(ModelPart value, ModelPart part)
{
    return (static_cast<std::uint32_t>(value) &
            static_cast<std::uint32_t>(part)) != 0;
}

constexpr ModelPart RemoveParts(
    ModelPart value,
    ModelPart partsToRemove) noexcept
{
    using Value = std::underlying_type_t<ModelPart>;

    return static_cast<ModelPart>(
        static_cast<Value>(value) &
        static_cast<Value>(~static_cast<Value>(partsToRemove))
    );
}

struct ModelOutputForMesh{
    BufferLayout Bufferlayout;
    std::vector<float> VertexData;
    std::vector<std::uint16_t> Indices;

    ModelOutputForMesh(BufferLayout bufferlayout, std::vector<float> vertexdata,std::vector<std::uint16_t> indices):
    Bufferlayout(std::move(bufferlayout)),VertexData(std::move(vertexdata)), Indices(std::move(indices))
    {}
};

struct ModelLoadOutput{
    ModelPart RequestedParts = ModelPart::None;
    ModelPart LoadedParts = ModelPart::None;

    std::vector<ModelOutputForMesh> ForMeshes;
};
#pragma endregion

class ResourceLoader
{
public:
    std::string LoadString(const std::filesystem::path& path);
    ModelLoadOutput LoadModel(const std::filesystem::path& path, const ModelPart& modelPart);
    ImageData LoadTexture(const std::filesystem::path& path, TextureFormat format);

private:
    void DumpNode(const aiScene& scene, const aiNode& node, std::ostream& output, std::size_t depth);
    void DumpScene(const aiScene& scene, std::ostream& output);
    ModelOutputForMesh ProcessMesh(const aiMesh& mesh, const aiMatrix4x4& transform);
};

}