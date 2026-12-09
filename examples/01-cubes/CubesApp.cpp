// Entry Point: src/Adachi/Application/EntryPoint.cpp

#include "Adachi/Core/Application.h"
#include "Adachi/Renderer/RenderEnums.h"
#include "Adachi/Scene/Scene.h"
#include "Adachi/Renderer/Framebuffer.h"
#include "Adachi/Renderer/RenderPipeline.h"
#include "CubesScene.h"
#include <memory>



class CubesApp: public Adachi::Application{
public:
    CubesApp(const Adachi::Application::Config &config):Application(config){

        m_Scene = CreateScene<CubeScene>();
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
    ~CubesApp(){
        m_Scene->OnDetach();
    };
};

Adachi::Application::Config Adachi::CreateApplicationConfig(Adachi::Application::CommandLineArg commandLineArg){
    Adachi::Application::Config config;
    config.Name = "01-Cubes";
    config.WorkingDirectory = "examples/01-cubes";
    config.CommandLineArg = commandLineArg;

    return config;
}

Adachi::Application* Adachi::CreateApplication(Adachi::Application::Config config){
    return new CubesApp(config);
}