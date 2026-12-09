// Entry Point: src/Adachi/Application/EntryPoint.cpp

#include "Adachi/Core/Application.h"
#include "Adachi/Scene/Scene.h"
#include "ModelLoaderScene.h"
#include <memory>

class ModelLoaderApp: public Adachi::Application{
public:
    ModelLoaderApp(const Adachi::Application::Config &config):Application(config){
        m_Scene = CreateScene<ModelLoaderScene>();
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
    ~ModelLoaderApp(){
        m_Scene->OnDetach();
    };
};

Adachi::Application::Config Adachi::CreateApplicationConfig(Adachi::Application::CommandLineArg commandLineArg){
    Adachi::Application::Config config;
    config.Name = "02-ModelLoader";
    config.WorkingDirectory = "examples/02-modelloader";
    config.CommandLineArg = commandLineArg;

    return config;
}

Adachi::Application* Adachi::CreateApplication(Adachi::Application::Config config){
    return new ModelLoaderApp(config);
}