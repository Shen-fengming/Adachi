#pragma once

#include "Adachi/Core/Window.h"
#include "Adachi/Renderer/Material.h"
#include "Adachi/Scene/Scene.h"

#include "Adachi/Event/Event.h"
#include "Adachi/Scene/Transform.h"
#include <memory>

class ModelLoaderScene: public Adachi::Scene{
public:
    ModelLoaderScene(Adachi::ResourceManager& resourceManager, Adachi::RenderPipeline& pipeline, Adachi::Window& window);

    void OnAttach() override;
    void OnDetach() override;
    void OnEvent(Adachi::Event& event) override {}
    void OnUpdate(float time) override;

private:
    glm::vec3 m_BunnyPosition{0.0f,0.0f,-3.0f};
    glm::vec3 m_BunnyRotation{0.0f};
    glm::vec3 m_BunnyScale{1.0f};

    glm::vec3 m_BunnyColor{1.0f};

    glm::vec3 m_LightDirection{1.0f, 0.0f, 0.0f};

    Adachi::Transform m_BunnyTransform{
        m_BunnyPosition, 
        m_BunnyRotation, 
        m_BunnyScale
    };
    bool m_TransformChanged = true;
    std::shared_ptr<Adachi::Material> m_Material;
};