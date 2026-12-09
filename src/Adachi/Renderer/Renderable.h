#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <glm/gtc/matrix_transform.hpp>

#include "Adachi/Renderer/UniformValue.h"
#include "Adachi/Scene/Transform.h"
#include "Material.h"
#include "Mesh.h"

namespace Adachi {

// Carries all the object-owned info you need to
// Render such thing

struct RenderablePart {
    std::shared_ptr<MeshAsset> meshAsset;
    std::shared_ptr<Material> materialAsset;
 
    Transform transform;

    bool visible = true;
};

// Carries all the object-owned info you need to
//  1.Determine whether to render such object
//  2.Render such thing
class RenderableInstance
{
public:
    // 1.
    // Which pass should this renderable be drawn
    std::vector<bool> m_ShouldDraw;

    // Info for culling
    // Transform, AABB, etc.


    // 2.
    std::shared_ptr<MeshAsset> m_MeshAsset;
    std::shared_ptr<Material> m_Material;

    // personalized std::vector<std::unordered_map<uniform name, uniform value>> (index is passindex)
    std::vector<std::unordered_map<std::string, UniformValue>> m_Values;

};

}