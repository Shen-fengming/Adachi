#pragma once

#include "Adachi/Core/Window.h"
#include "Adachi/Scene/Scene.h"

#include "Adachi/Event/Event.h"

class TerrainScene: public Adachi::Scene{
public:
    TerrainScene(Adachi::ResourceManager& resourceManager, Adachi::Window& window);

    void OnAttach() override;
    void OnDetach() override;
    void OnEvent(Adachi::Event& event) override {}
    void OnUpdate(float time) override;

private:
    
};