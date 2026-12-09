#include "MeshBuilders.h"

namespace Adachi
{
std::shared_ptr<MeshAsset> MeshBuilders::BuildTerrain(const TerrainMeshDesc& desc)
{
    std::vector<float> vertices;
    auto width = desc.width;
    auto height = desc.depth;
    auto patchesX = desc.patchesX;
    auto patchesZ = desc.patchesZ;
    auto ustart = desc.ustart;
    auto vstart = desc.vstart;
    auto uincrement = desc.uincrement;
    auto vincrement = desc.vincrement;
    
    for(unsigned i = 0; i <= patchesX-1; i++)
    {
        for(unsigned j = 0; j <= patchesZ-1; j++)
        {
            vertices.push_back(-width/2.0f + width*i/(float)patchesX); // v.x
            vertices.push_back(0.0f); // v.y
            vertices.push_back(-height/2.0f + height*j/(float)patchesZ); // v.z
            vertices.push_back(ustart + i / (float)patchesX * uincrement); // u
            vertices.push_back(vstart + j / (float)patchesZ * vincrement); // v

            vertices.push_back(-desc.width/2.0f + width*(i+1)/(float)patchesX); // v.x
            vertices.push_back(0.0f); // v.y
            vertices.push_back(-height/2.0f + height*j/(float)patchesZ); // v.z
            vertices.push_back(ustart + (i+1) / (float)patchesX * uincrement); // u
            vertices.push_back(vstart + j / (float)patchesZ * vincrement); // v

            vertices.push_back(-width/2.0f + width*i/(float)patchesX); // v.x
            vertices.push_back(0.0f); // v.y
            vertices.push_back(-height/2.0f + height*(j+1)/(float)patchesZ); // v.z
            vertices.push_back(ustart + i / (float)patchesX * uincrement); // u
            vertices.push_back(vstart + (j+1) / (float)patchesZ * vincrement); // v

            vertices.push_back(-width/2.0f + width*(i+1)/(float)patchesX); // v.x
            vertices.push_back(0.0f); // v.y
            vertices.push_back(-height/2.0f + height*(j+1)/(float)patchesZ); // v.z
            vertices.push_back(ustart + (i+1) / (float)patchesX * uincrement); // u
            vertices.push_back(vstart + (j+1) / (float)patchesZ * vincrement); // v
        }
    }

    std::vector<BufferElement> elements;
    elements.emplace_back("a_Position",ShaderUniformType::Float3);
    elements.emplace_back("a_TexCoord",ShaderUniformType::Float2);
    BufferLayout bufferLayout{std::move(elements)};

    auto tempVB = VertexBuffer::Create(vertices.data(), vertices.size()*4, std::move(bufferLayout), PrimitiveTopology::TriangleList);

    auto tempVA = VertexArray::Create();
    tempVA->AddVertexBuffer(std::move(tempVB));

    auto result = std::make_shared<MeshAsset>();
    result->Meshes.emplace_back(Mesh::Create("terrain", std::move(tempVA)));

    return result;
}
}