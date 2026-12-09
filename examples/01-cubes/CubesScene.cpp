#include <cstdint>
#include <memory>
#include<string>
#include <glm/glm.hpp>
#include <utility>

#include "CubesScene.h"
#include "Adachi/Diagnostics/Log.h"
#include "Adachi/Renderer/Material.h"
#include "Adachi/Renderer/Mesh.h"
#include "Adachi/Renderer/UniformBuffer.h"
#include "Adachi/Renderer/UniformValue.h"
#include "Adachi/Renderer/Buffer.h"
#include "Adachi/Renderer/RenderEnums.h"
#include "Adachi/Renderer/Renderable.h"
#include "Adachi/Renderer/VertexArray.h"

#include "Adachi/Resource/ResourceManager.h"

#include "Adachi/Scene/Scene.h"
#include "Adachi/Scene/Components/RenderableComponent.h"
#include "Adachi/Scene/Components/TransformComponent.h"
#include "glm/ext/vector_float3.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <imgui.h>
#include <imgui_impl_glfw.h>

#include <GLFW/glfw3.h>

float s_cubeVertices[8 * 7] = {
	-1.0f,  1.0f,  1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
	 1.0f,  1.0f,  1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
	-1.0f, -1.0f,  1.0f, 0.0f, 1.0f, 0.0f, 1.0f,
	 1.0f, -1.0f,  1.0f, 1.0f, 1.0f, 0.0f, 1.0f,
	-1.0f,  1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
	 1.0f,  1.0f, -1.0f, 1.0f, 0.0f, 1.0f, 1.0f,
	-1.0f, -1.0f, -1.0f, 0.0f, 1.0f, 1.0f, 1.0f,
	 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};

static const uint16_t s_cubeTriList[] =
{
	0, 1, 2, // 0
	1, 3, 2,
	4, 6, 5, // 2
	5, 6, 7,
	0, 2, 4, // 4
	4, 2, 6,
	1, 5, 3, // 6
	5, 7, 3,
	0, 4, 1, // 8
	4, 5, 1,
	2, 3, 6, // 10
	6, 3, 7,
};

static const uint16_t s_cubeTriStrip[] =
{
	0, 1, 2,
	3,
	7,
	1,
	5,
	0,
	4,
	2,
	6,
	7,
	4,
	5,
};

static const uint16_t s_cubeLineList[] = {
    0, 1,  1, 3,  3, 2,  2, 0, // z = +1 face
    4, 5,  5, 7,  7, 6,  6, 4, // z = -1 face
    0, 4,  1, 5,  2, 6,  3, 7  // connect the faces
};

static const uint16_t s_cubeLineStrip[] =
{
	0, 2, 3, 1, 5, 7, 6, 4,
	0, 2, 6, 4, 5, 7, 3, 1,
	0,
};

static const uint16_t s_cubePoints[] =
{
	0, 1, 2, 3, 4, 5, 6, 7
};

static const char* topologyNames[] = {
	"Triangle List",
	"Triangle Strip",
	"Line List",
	"Line Strip",
	"Points"
};

CubeScene::CubeScene(Adachi::ResourceManager& resourceManager, Adachi::RenderPipeline& pipeline, Adachi::Window& window):Adachi::Scene("01-Cubes", resourceManager, pipeline, window){
    
    // Uniform Buffer
	auto ub = Adachi::UniformBuffer::Create(
		"Matrices", 
		0, 
		{
			{"projection",{Adachi::UniformValueEnum::Mat4, 1}},
			{"view",{Adachi::UniformValueEnum::Mat4, 1}}
		}
	);
	bool isLegal;
	ub->SetAndUploadValue("projection", {GetProjectionMat()}, isLegal);
	ub->SetAndUploadValue("view", {GetViewMat()}, isLegal);

	auto shader = m_ResourceManager.FetchShader("cubes.vs", "cubes.fs");

	auto mat = std::make_shared<Adachi::Material>("Cube Material");
	mat->AddMaterialForPass(
		0, 
		std::move(shader), 
		{}, 
		{}, 
		{
			{"Matrices", ub}
		}
	);
	
	auto bufferLayout_cube = Adachi::BufferLayout
	(
		{
        {"a_Position",  Adachi::ShaderUniformType::Float3},
        {"a_Color",     Adachi::ShaderUniformType::Float4}
    	}
	);
	auto m_VB = Adachi::VertexBuffer::Create(
		s_cubeVertices, 
		sizeof(s_cubeVertices),
		std::move(bufferLayout_cube), 
		Adachi::PrimitiveTopology::TriangleList
	);
    
#pragma region Triangle List
	// Mesh Asset
	auto m_IB_TL = Adachi::IndexBuffer::Create(s_cubeTriList, std::size(s_cubeTriList), Adachi::IndexType::UInt16, Adachi::PrimitiveTopology::TriangleList);

	auto m_VA_TL = Adachi::VertexArray::Create();
	m_VA_TL->AddVertexBuffer(m_VB);

	auto m_Mesh_TL = Adachi::Mesh::Create("Cube_Mesh_TL", m_VA_TL, m_IB_TL);

	auto meshAsset_TL = std::make_shared<Adachi::MeshAsset>();
	meshAsset_TL->Meshes.emplace_back(std::move(m_Mesh_TL));

	// Entity with a renderable component
	auto entity_TL = Adachi::Entity::Create("Triangle List");
	entity_TL->AddComponent<Adachi::RenderableComponent>(1, &m_RenderScene);
	entity_TL->AddComponent<Adachi::TransformComponent>(
		glm::vec3(0.0f, 0.0f, -50.0f), 
		glm::vec3{}, 
		glm::vec3{1.0f}
	);

	for(uint32_t yy=0;yy<11;yy++)
	{
		for(uint32_t xx=0;xx<11;xx++)
		{
			auto index =entity_TL->GetComponent<Adachi::RenderableComponent>()->AddRenderablePart(
				{
					meshAsset_TL,
					mat,
					{
						glm::vec3(-15.0f+float(xx)*3.0f, -15.0f+float(yy)*3.0f, 0.0f),
						glm::vec3{},
						glm::vec3{1.0f}
					},
					true,
				}, 
				isLegal
			);

			entity_TL->GetComponent<Adachi::RenderableComponent>()->AddParameterBinding(
				index, 
				0, 
				"u_model", 
				[](const Scene&, const Adachi::Entity& entity, const Adachi::RenderablePart renderablePart) -> Adachi::UniformValue
				{
					const auto* transform = entity.GetComponent<Adachi::TransformComponent>();

					return transform->GetTransformMatrix()
						* renderablePart.transform.GetLocalMatrix();
				}
			);
		}
	}

	m_Entities.emplace(entity_TL->GetName(),std::move(entity_TL));

#pragma endregion

#pragma region Triangle Strip
	// Mesh Asset
	auto m_IB_TS = Adachi::IndexBuffer::Create(s_cubeTriStrip, std::size(s_cubeTriStrip), Adachi::IndexType::UInt16, Adachi::PrimitiveTopology::TriangleStrip);

	auto m_VA_TS = Adachi::VertexArray::Create();
	m_VA_TS->AddVertexBuffer(m_VB);

	auto m_Mesh_TS = Adachi::Mesh::Create("Cube_Mesh_TS", m_VA_TS, m_IB_TS);
	
	auto meshAsset_TS = std::make_shared<Adachi::MeshAsset>();
	meshAsset_TS->Meshes.emplace_back(std::move(m_Mesh_TS));

	// Entity with component
	auto entity_TS = Adachi::Entity::Create("Triangle Strip");
	entity_TS->AddComponent<Adachi::RenderableComponent>(1, &m_RenderScene);
	entity_TS->AddComponent<Adachi::TransformComponent>(
		glm::vec3(0.0f, 0.0f, -50.0f), 
		glm::vec3{}, 
		glm::vec3{1.0f}
	);

	for(uint32_t yy=0;yy<11;yy++)
	{
		for(uint32_t xx=0;xx<11;xx++)
		{
			auto index = entity_TS->GetComponent<Adachi::RenderableComponent>()->AddRenderablePart(
				{
					meshAsset_TS,
					mat,
					{
						glm::vec3(-15.0f+float(xx)*3.0f, -15.0f+float(yy)*3.0f, 0.0f),
						glm::vec3{},
						glm::vec3{1.0f}
					},
					true
				}, 
				isLegal
			);

			entity_TS->GetComponent<Adachi::RenderableComponent>()->AddParameterBinding(
				index, 
				0, 
				"u_model", 
				[](const Scene&, const Adachi::Entity& entity, const Adachi::RenderablePart renderablePart) -> Adachi::UniformValue
				{
					const auto* transform = entity.GetComponent<Adachi::TransformComponent>();

					return transform->GetTransformMatrix()
						* renderablePart.transform.GetLocalMatrix();
				}
			);

		}
	}

	m_Entities.emplace(entity_TS->GetName(),std::move(entity_TS));
#pragma endregion

#pragma region Line List
	// Mesh Asset
	auto m_IB_LL = Adachi::IndexBuffer::Create(s_cubeLineList, std::size(s_cubeLineList), Adachi::IndexType::UInt16, Adachi::PrimitiveTopology::LineList);

	auto m_VA_LL = Adachi::VertexArray::Create();
	m_VA_LL->AddVertexBuffer(m_VB);

	auto m_Mesh_LL = Adachi::Mesh::Create("Cube_Mesh_LL", m_VA_LL, m_IB_LL);
	
	auto meshAsset_LL = std::make_shared<Adachi::MeshAsset>();
	meshAsset_LL->Meshes.emplace_back(std::move(m_Mesh_LL));

	// Entity with component
	auto entity_LL = Adachi::Entity::Create("Line List");
	entity_LL->AddComponent<Adachi::RenderableComponent>(1, &m_RenderScene);
	entity_LL->AddComponent<Adachi::TransformComponent>(
		glm::vec3(0.0f, 0.0f, -50.0f), 
		glm::vec3{}, 
		glm::vec3{1.0f}
	);

	for(uint32_t yy=0;yy<11;yy++)
	{
		for(uint32_t xx=0;xx<11;xx++)
		{
			auto index = entity_LL->GetComponent<Adachi::RenderableComponent>()->AddRenderablePart(
				{
					meshAsset_LL,
					mat,
					{
						glm::vec3(-15.0f+float(xx)*3.0f, -15.0f+float(yy)*3.0f, 0.0f),
						glm::vec3{},
						glm::vec3{1.0f}
					},
					true
				}, 
				isLegal
			);

			entity_LL->GetComponent<Adachi::RenderableComponent>()->AddParameterBinding(
				index, 
				0, 
				"u_model", 
				[](const Scene&, const Adachi::Entity& entity, const Adachi::RenderablePart renderablePart) -> Adachi::UniformValue
				{
					const auto* transform = entity.GetComponent<Adachi::TransformComponent>();

					return transform->GetTransformMatrix()
						* renderablePart.transform.GetLocalMatrix();
				}
			);

		}
	}

	m_Entities.emplace(entity_LL->GetName(),std::move(entity_LL));
#pragma endregion

#pragma region Line Strip
	// Mesh Asset
	auto m_IB_LS = Adachi::IndexBuffer::Create(s_cubeLineStrip, std::size(s_cubeLineStrip), Adachi::IndexType::UInt16, Adachi::PrimitiveTopology::LineStrip);

	auto m_VA_LS = Adachi::VertexArray::Create();
	m_VA_LS->AddVertexBuffer(m_VB);

	auto m_Mesh_LS = Adachi::Mesh::Create("Cube_Mesh_LS", m_VA_LS, m_IB_LS);
	
	auto meshAsset_LS = std::make_shared<Adachi::MeshAsset>();
	meshAsset_LS->Meshes.emplace_back(std::move(m_Mesh_LS));

	// Entity with component
	auto entity_LS = Adachi::Entity::Create("Line Strip");
	entity_LS->AddComponent<Adachi::RenderableComponent>(1, &m_RenderScene);
	entity_LS->AddComponent<Adachi::TransformComponent>(
		glm::vec3(0.0f, 0.0f, -50.0f), 
		glm::vec3{}, 
		glm::vec3{1.0f}
	);

	for(uint32_t yy=0;yy<11;yy++)
	{
		for(uint32_t xx=0;xx<11;xx++)
		{
			auto index = entity_LS->GetComponent<Adachi::RenderableComponent>()->AddRenderablePart(
				{
					meshAsset_LS,
					mat,
					{
						glm::vec3(-15.0f+float(xx)*3.0f, -15.0f+float(yy)*3.0f, 0.0f),
						glm::vec3{},
						glm::vec3{1.0f}
					},
					true
				}, 
				isLegal
			);

			entity_LS->GetComponent<Adachi::RenderableComponent>()->AddParameterBinding(
				index, 
				0, 
				"u_model", 
				[](const Scene&, const Adachi::Entity& entity, const Adachi::RenderablePart renderablePart) -> Adachi::UniformValue
				{
					const auto* transform = entity.GetComponent<Adachi::TransformComponent>();

					return transform->GetTransformMatrix()
						* renderablePart.transform.GetLocalMatrix();
				}
			);

		}
	}

	m_Entities.emplace(entity_LS->GetName(),std::move(entity_LS));
#pragma endregion

#pragma region Points
	// Mesh Asset
	auto m_IB_PL = Adachi::IndexBuffer::Create(s_cubePoints, std::size(s_cubePoints), Adachi::IndexType::UInt16, Adachi::PrimitiveTopology::PointList);

	auto m_VA_PL = Adachi::VertexArray::Create();
	m_VA_PL->AddVertexBuffer(m_VB);

	auto m_Mesh_PL = Adachi::Mesh::Create("Cube_Mesh_PL", m_VA_PL, m_IB_PL);
	
	auto meshAsset_PL = std::make_shared<Adachi::MeshAsset>();
	meshAsset_PL->Meshes.emplace_back(std::move(m_Mesh_PL));

	// Entity with component
	auto entity_PL = Adachi::Entity::Create("Points");
	entity_PL->AddComponent<Adachi::RenderableComponent>(1, &m_RenderScene);
	entity_PL->AddComponent<Adachi::TransformComponent>(
		glm::vec3(0.0f, 0.0f, -50.0f), 
		glm::vec3{}, 
		glm::vec3{1.0f}
	);

	for(uint32_t yy=0;yy<11;yy++)
	{
		for(uint32_t xx=0;xx<11;xx++)
		{
			auto index = entity_PL->GetComponent<Adachi::RenderableComponent>()->AddRenderablePart(
				{
					meshAsset_PL,
					mat,
					{
						glm::vec3(-15.0f+float(xx)*3.0f, -15.0f+float(yy)*3.0f, 0.0f),
						glm::vec3{},
						glm::vec3{1.0f}
					},
					true
				}, 
				isLegal
			);

			entity_PL->GetComponent<Adachi::RenderableComponent>()->AddParameterBinding(
				index, 
				0, 
				"u_model", 
				[](const Scene&, const Adachi::Entity& entity, const Adachi::RenderablePart renderablePart) -> Adachi::UniformValue
				{
					const auto* transform = entity.GetComponent<Adachi::TransformComponent>();

					return transform->GetTransformMatrix()
						* renderablePart.transform.GetLocalMatrix();
				}
			);

		}
	}

	m_Entities.emplace(entity_PL->GetName(),std::move(entity_PL));
#pragma endregion

	for(auto& [name, entity]: m_Entities)
	{
		auto renderComponent = entity->GetComponent<Adachi::RenderableComponent>();
		if(name == m_currentTopology)
		{
			renderComponent->Enable();
		}
		else 
		{
			renderComponent->Disable();
		}

		renderComponent->Sync(*this, *entity, m_RenderScene);
	}
}

void CubeScene::OnAttach()
{
	Adachi::Scene::OnAttach();
}

void CubeScene::OnDetach()
{
	Adachi::Scene::OnDetach();
}

void CubeScene::OnUpdate(float time)
{
	Adachi::Scene::OnUpdate(time);

	ImGui::Begin("Settings");
	// setup about color passes
	m_colorWriteChanged |= ImGui::Checkbox("Red",   &m_R);
	m_colorWriteChanged |= ImGui::Checkbox("Green", &m_G);
	m_colorWriteChanged |= ImGui::Checkbox("Blue",  &m_B);
	m_colorWriteChanged |= ImGui::Checkbox("Alpha", &m_A);

	ImGui::Text("Primitive topology:");
	if (ImGui::Combo(
            "##PrimitiveTopology",
            &selectedIndex,
            topologyNames,
            static_cast<int>(std::size(topologyNames))))
    {
        m_currentTopology = topologyNames[selectedIndex];
        m_topologyChanged = true;
    }
	ImGui::End();

	for(auto& [name, entity]: m_Entities)
	{
		auto renderComponent = entity->GetComponent<Adachi::RenderableComponent>();
		
		if(m_topologyChanged)
		{
			ADACHI_APP_INFO("Topology Changed to: {}", m_currentTopology);
			if(name == m_currentTopology)
			{
				ADACHI_APP_INFO("Entity {} enabled", name);
				renderComponent->Enable();
			}
			else 
			{
				renderComponent->Disable();
			}
		}

		renderComponent->Sync(*this, *entity, m_RenderScene);
	}

	if(m_colorWriteChanged)
	{
		m_RenderScene.SetColorSetting(0, {m_R, m_G, m_B, m_A});
	}

	m_topologyChanged = false;
	m_colorWriteChanged = false;
}