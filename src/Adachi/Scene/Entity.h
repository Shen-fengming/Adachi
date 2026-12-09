#pragma once

#include <memory>
#include <string>
#include <utility>
#include <typeindex>
#include <glm/gtc/matrix_transform.hpp>

#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Renderer/Renderable.h"
#include "glm/fwd.hpp"

#include "Components/Component.h"

namespace Adachi {

class Entity {
public:
    Entity(const std::string& name):m_Name(name)
    {
        CalculateTransform();
    }

    void SetRenderable(std::shared_ptr<RenderablePart> Renderable){m_Renderable = std::move(Renderable);}
    void SetTransform(const glm::mat4& transform){m_Transform = transform;}

    const std::string GetName() const noexcept {return m_Name;}
    Adachi::RenderablePart* GetRenderable() const noexcept { return m_Renderable.get(); }
    const glm::vec3& GetPosition() const { return m_Position;}
    const glm::mat4& GetTransform() const noexcept { return m_Transform;}

    void SetPosition(const glm::vec3& position);
    void SetRotation(const glm::vec3& rotation);
    void SetScale(const glm::vec3& scale);

    static std::unique_ptr<Entity> Create(const std::string& name)
    {
        return std::make_unique<Entity>(name);
    }
private:
    void CalculateTransform();
    
    glm::vec3 m_Position = glm::vec3(0.0f);
    glm::vec3 m_Rotation = glm::vec3(0.0f);
    glm::vec3 m_Scale = glm::vec3(1.0f);

    // Transform shapes from entity's space to world space
    glm::mat4 m_Transform;
private:
    std::string m_Name;
    std::shared_ptr<RenderablePart> m_Renderable;

// New
public:
    template<class T, class... Args>
    bool AddComponent(Args&& ...args)
    {
        if(!std::is_base_of_v<Component, T>)
        {
            ADACHI_CORE_ERROR_AT("Unknown component type.")
            return false;
        }

        const std::type_index key(typeid(T));
        if (m_Components.contains(key))
        {
            ADACHI_CORE_ERROR_AT("Component type already exist in this object.")
            return false;
        }

        auto component = std::make_unique<T>(std::forward<Args>(args)...);

        m_Components.emplace(key, std::move(component));

        return true;
    }

    template<class T>
    T* GetComponent()
    {
        const auto it = m_Components.find(std::type_index(typeid(T)));

        if(it == m_Components.end())
        {
            ADACHI_CORE_ERROR_AT("Component not found.")
            return nullptr;
        }

        return static_cast<T*>(it->second.get());
    }

    template<typename T>
    const T* GetComponent() const
    {
        const auto it = m_Components.find(std::type_index(typeid(T)));

        if(it == m_Components.end())
        {
            ADACHI_CORE_ERROR_AT("Component not found.")
            return nullptr;
        }

        return static_cast<T*>(it->second.get());
    }

private:
    std::unordered_map<std::type_index, std::unique_ptr<Component>> m_Components;
};

}