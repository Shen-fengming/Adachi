#pragma once

#include "Adachi/Core/Window.h"
#include "Adachi/Renderer/Material.h"
#include "Adachi/Scene/Scene.h"

#include "Adachi/Event/Event.h"
#include <memory>

class GrassScene: public Adachi::Scene{
public:
    GrassScene(Adachi::ResourceManager& resourceManager, Adachi::RenderPipeline& pipeline, Adachi::Window& window);

    void OnAttach() override;
    void OnDetach() override;
    void OnEvent(Adachi::Event& event) override {}
    void OnUpdate(float time) override;

private:
    glm::vec3 m_GrassColor{1.0f};
    bool m_ColorChanged = true;

    glm::vec3 m_GrassPosition{0.0f,0.0f,-3.0f};
    glm::vec3 m_GrassRotation{0.0f};
    glm::vec3 m_GrassScale{1.0f};
    bool m_TransformChanged = true;

    glm::vec3 m_LightDirection{1.0f, 0.0f, 0.0f};

    std::shared_ptr<Adachi::Material> m_Material;
};