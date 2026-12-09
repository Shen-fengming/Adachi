// Entry Point: src/Adachi/Application/EntryPoint.cpp

#include "Adachi/Core/Application.h"
#include "Adachi/Scene/Scene.h"
#include "GrassScene.h"
#include <memory>

class GrassApp: public Adachi::Application{
public:
    GrassApp(const Adachi::Application::Config &config):Application(config){
        m_Scene = CreateScene<GrassScene>();
        m_Scene->OnAttach();

        auto fb = Adachi::Framebuffer::CreateDefault(m_Window->GetFramebufferSize().first, m_Window->GetFramebufferSize().second,Adachi::DepthSetting{});

        Adachi::RenderPassDesc rpd {
            .name = "Geometry",
            .framebuffer = std::move(fb),
            .depthSetting = 
            {
                true,
                true,
                Adachi::CompareOperation::Less
            },
            .colorSetting = 
            {
                true,
                true,
                true,
                true
            }
        };
        m_Pipeline->AddPass(std::move(rpd));
    };
    ~GrassApp(){
        m_Scene->OnDetach();
    };
};

Adachi::Application::Config Adachi::CreateApplicationConfig(Adachi::Application::CommandLineArg commandLineArg){
    Adachi::Application::Config config;
    config.Name = "03-Grass";
    config.WorkingDirectory = "examples/03-grass";
    config.CommandLineArg = commandLineArg;

    return config;
}

Adachi::Application* Adachi::CreateApplication(Adachi::Application::Config config){
    return new GrassApp(config);
}