#include "GrassScene.h"

#include "Adachi/Renderer/Texture.h"
#include "Adachi/Renderer/UniformValue.h"
#include "Adachi/Resource/ResourceLoader.h"
#include "Adachi/Resource/ResourceManager.h"

#include "Adachi/Scene/Scene.h"
#include "Adachi/Scene/Components/RenderableComponent.h"
#include "Adachi/Scene/Components/TransformComponent.h"

#include <imgui.h>
#include <GLFW/glfw3.h>

GrassScene::GrassScene(Adachi::ResourceManager& resourceManager, Adachi::RenderPipeline& pipeline, Adachi::Window& window)
 	:Adachi::Scene("03-Grass", resourceManager, pipeline, window)
{
	// Uniform Buffer
	bool success;
	auto ub0 = Adachi::UniformBuffer::Create(
		"Matrices", 
		0, 
		{
			{"projection",{Adachi::UniformValueEnum::Mat4, 1}},
			{"view",{Adachi::UniformValueEnum::Mat4, 1}}
		}
	);
	ub0->SetAndUploadValue("projection", {GetProjectionMat()}, success);
	ub0->SetAndUploadValue("view", {GetViewMat()}, success);

	auto ub1 = Adachi::UniformBuffer::Create(
		"Light", 
		1, 
		{
			{"u_LightDirection",{Adachi::UniformValueEnum::Float3, 1}},
		}
	);
	ub1->SetAndUploadValue("u_LightDirection", {m_LightDirection}, success);

    auto shader = m_ResourceManager.FetchShader("grass.vs", "grass.fs");

    auto texture = m_ResourceManager.FetchTexture("grass.psd", Adachi::TextureSemantic::BaseColor, Adachi::TextureDesc{});

    m_Material = std::make_shared<Adachi::Material>("Grass Material");
	m_Material->AddMaterialForPass(
		0, 
		std::move(shader), 
		{
			{"u_Color",{m_GrassColor}},
			{"u_AlphaClipping", {true}},
            {"u_AlphaCutoff", {0.5f}}
		}, 
		{
			{"texture1", {texture}}
		}, 
		{
			{"Matrices", ub0},
			{"Light", ub1}
		}
	);

    auto meshAsset = m_ResourceManager.FetchFromModel("grass.fbx", Adachi::ModelPart::Meshes).meshAsset;
    
	auto entity = Adachi::Entity::Create("Grass");

	entity->AddComponent<Adachi::RenderableComponent>(1, &m_RenderScene);
	auto renderComponent = entity->GetComponent<Adachi::RenderableComponent>();
	auto index = renderComponent->AddRenderablePart(
		{
			
			meshAsset,
			m_Material,
			{},
			true
			
		}, 
		success
	);
	renderComponent->AddParameterBinding(
		index, 
		0, 
		"u_Model", 
		[](const Scene&, const Adachi::Entity& entity, const Adachi::RenderablePart renderablePart) -> Adachi::UniformValue
		{
			const auto* transform = entity.GetComponent<Adachi::TransformComponent>();

			return transform->GetTransformMatrix()
				* renderablePart.transform.GetLocalMatrix();
		}
	);
	renderComponent->Enable();

	entity->AddComponent<Adachi::TransformComponent>(m_GrassPosition, m_GrassRotation, m_GrassScale);

    m_Entities.emplace("Grass",std::move(entity));
}

void GrassScene::OnAttach()
{
    Adachi::Scene::OnAttach();
}

void GrassScene::OnDetach()
{
	Adachi::Scene::OnDetach();
}

void GrassScene::OnUpdate(float time)
{
	Adachi::Scene::OnUpdate(time);

	ImGui::Begin("Settings");

		if(ImGui::DragFloat3("Position", &m_GrassPosition.x, 0.05f))
		{
			m_TransformChanged = true;
		}

		if(ImGui::DragFloat3("Rotation", &m_GrassRotation.x, 0.5f))
		{
			m_TransformChanged = true;
		}

		if(ImGui::DragFloat3("Scale", &m_GrassScale.x, 0.01f))
		{
			m_TransformChanged = true;
		}

		if (ImGui::ColorEdit3("Color", &m_GrassColor.x))
        {
			m_ColorChanged = true;        
		}

    ImGui::End();

	auto grass = GetEntity("Grass");
	if (auto entity = grass.lock())
	{
		if(m_TransformChanged)
		{
			entity->GetComponent<Adachi::TransformComponent>()->transform = {m_GrassPosition, m_GrassRotation, m_GrassScale};
			m_TransformChanged = false;
		}

		if(m_ColorChanged)
		{
			m_Material->SetUniformValue(0, "u_Color", m_GrassColor);
			m_TransformChanged = false;
		}

		entity->GetComponent<Adachi::RenderableComponent>()->Sync(*this, *entity, m_RenderScene);
	}

}
