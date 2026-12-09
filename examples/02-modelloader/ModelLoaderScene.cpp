#include "ModelLoaderScene.h"
#include "Adachi/Diagnostics/Log.h"
#include "Adachi/Renderer/UniformValue.h"
#include "Adachi/Resource/ResourceLoader.h"
#include "Adachi/Resource/ResourceManager.h"
#include "Adachi/Scene/Components/RenderableComponent.h"
#include "Adachi/Scene/Components/TransformComponent.h"
#include "Adachi/Scene/Scene.h"

#include <imgui.h>
#include <GLFW/glfw3.h>

ModelLoaderScene::ModelLoaderScene(Adachi::ResourceManager& resourceManager, Adachi::RenderPipeline& pipeline, Adachi::Window& window)
 	:Adachi::Scene("02-ModelLoader", resourceManager, pipeline, window)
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
	
	auto meshAsset = m_ResourceManager.FetchFromModel("bunny.obj", Adachi::ModelPart::Meshes).meshAsset;

    auto shader = m_ResourceManager.FetchShader("model_simple.vs", "model_simple.fs");

    m_Material = std::make_shared<Adachi::Material>("Bunny Material");
	m_Material->AddMaterialForPass(
		0, 
		std::move(shader), 
		{
			{"u_Color",{m_BunnyColor}}
		}, 
		{}, 
		{
			{"Matrices", ub0},
			{"Light", ub1}
		}
	);

	// Entity
    auto entity = Adachi::Entity::Create("Bunny");

	// Entity renderable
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

	// Entity Transform
	entity->AddComponent<Adachi::TransformComponent>(m_BunnyPosition, m_BunnyPosition, m_BunnyScale);

    m_Entities.emplace("Bunny",std::move(entity));
}

void ModelLoaderScene::OnAttach()
{
    Adachi::Scene::OnAttach();
}

void ModelLoaderScene::OnDetach()
{
	Adachi::Scene::OnDetach();
}

void ModelLoaderScene::OnUpdate(float time)
{
	Adachi::Scene::OnUpdate(time);

	auto bunny = GetEntity("Bunny");

	ImGui::Begin("Settings");

	if(ImGui::DragFloat3("Position", &m_BunnyPosition.x, 0.05f))
	{
		m_BunnyTransform.SetPosition(m_BunnyPosition);
		m_TransformChanged = true;
	}
	if(ImGui::DragFloat3("Rotation", &m_BunnyRotation.x, 0.5f))
	{
		m_BunnyTransform.SetRotation(m_BunnyRotation);
		m_TransformChanged = true;
	}
	if(ImGui::DragFloat3("Scale", &m_BunnyScale.x, 0.01f))
	{
		m_BunnyTransform.SetScale(m_BunnyScale);
		m_TransformChanged = true;
	}
	if (ImGui::ColorEdit3("Color", &m_BunnyColor.x))
	{
		m_Material->SetUniformValue(0, "u_Color", m_BunnyColor);
	}

	ImGui::End();

	if(m_TransformChanged)
	{
		if (auto entity = bunny.lock())
		{
			ADACHI_APP_INFO("To burn: transform changed");
			entity->GetComponent<Adachi::TransformComponent>()->transform.SetPosition(m_BunnyTransform.GetPosition());
			entity->GetComponent<Adachi::TransformComponent>()->transform.SetRotation(m_BunnyTransform.GetRotation());
			entity->GetComponent<Adachi::TransformComponent>()->transform.SetScale(m_BunnyTransform.GetScale());

			auto renderComponent = entity->GetComponent<Adachi::RenderableComponent>();
			renderComponent->Sync(*this, *entity, m_RenderScene);

			m_TransformChanged = false;
		}
	}

    

}
