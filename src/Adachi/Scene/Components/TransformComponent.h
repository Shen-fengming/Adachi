#pragma once

#include "Component.h"
#include "Adachi/Scene/Transform.h"

namespace Adachi {

class TransformComponent: public Component
{
public:
    TransformComponent() = default;
    TransformComponent(const glm::vec3& position, const glm::vec3& radians, const glm::vec3& scale)
    :   transform(position, radians, scale)
    {}

    const glm::mat4& GetTransformMatrix() const {return transform.GetLocalMatrix();}

    Transform transform;
};

}