#pragma once

#include "Adachi/Resource/ResourceManager.h"
#include "Adachi/Scene/Scene.h"

#include "Adachi/Event/Event.h"

class CubeScene: public Adachi::Scene{
public:
    CubeScene(Adachi::ResourceManager& resourceManager, Adachi::RenderPipeline& pipeline, Adachi::Window& window);

    void OnAttach() override;
    void OnDetach() override;
    void OnEvent(Adachi::Event& event) override {}
    void OnUpdate(float time) override;

private:
    std::string m_currentTopology = "Triangle List";
    bool m_topologyChanged = false;
    int selectedIndex = 0;

    bool m_R = true;
    bool m_G = true;
    bool m_B = true;
    bool m_A = true;
    bool m_colorWriteChanged = false;
};