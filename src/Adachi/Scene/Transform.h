#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

namespace Adachi {

class Transform {
public:
    Transform() = default;
    Transform(const glm::vec3& position, const glm::vec3& radians, const glm::vec3& scale)
    :   m_Position(position),
        m_Rotation(radians),
        m_Scale(scale),
        m_Dirty(true)
    {}
    Transform(const Transform& transform)
    :   Transform(transform.GetPosition(), transform.GetRotation(), transform.GetScale())
    {}

    const glm::vec3& GetPosition() const { return m_Position; }
    const glm::vec3& GetRotation() const { return m_Rotation; }
    const glm::vec3& GetScale() const { return m_Scale; }

    void SetPosition(const glm::vec3& position)
    {
        m_Position = position;
        m_Dirty = true;
    }

    void SetRotation(const glm::vec3& radians)
    {
        m_Rotation = radians;
        m_Dirty = true;
    }

    void SetScale(const glm::vec3& scale)
    {
        m_Scale = scale;
        m_Dirty = true;
    }

    const glm::mat4& GetLocalMatrix() const
    {
        if (m_Dirty)
        {
            const glm::mat4 translation =
                glm::translate(glm::mat4(1.0f), m_Position);

            const glm::mat4 rotation =
                glm::mat4_cast(glm::quat(m_Rotation));

            const glm::mat4 scale =
                glm::scale(glm::mat4(1.0f), m_Scale);

            m_Transform = translation * rotation * scale;
            m_Dirty = false;
        }

        return m_Transform;
    }

private:
    glm::vec3 m_Position{0.0f};
    glm::vec3 m_Rotation{0.0f};
    glm::vec3 m_Scale{1.0f};

    mutable glm::mat4 m_Transform{1.0f};
    mutable bool m_Dirty = true;
};

}