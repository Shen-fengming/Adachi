#include "TerrainScene.h"
#include "Adachi/Renderer/Buffer.h"
#include "Adachi/Renderer/RenderEnums.h"
#include "Adachi/Renderer/Texture.h"
#include "Adachi/Resource/ResourceManager.h"
#include "Adachi/Resource/MeshBuilders.h"
#include "Adachi/Scene/Scene.h"

#include <imgui.h>
#include <GLFW/glfw3.h>

TerrainScene::TerrainScene(Adachi::ResourceManager& resourceManager, Adachi::Window& window):Adachi::Scene("02-ModelLoader", resourceManager, window)
{
    auto m_Shader_Terrain = m_ResourceManager.FetchShader("terrain.vs","terrain.fs","terrain.tesc", "terrain.tese");

    Adachi::TextureDesc tempDesc;
    tempDesc.format = Adachi::TextureFormat::R8;
    tempDesc.wrapS = Adachi::TextureWrap::ClampToEdge;
    tempDesc.wrapT = Adachi::TextureWrap::ClampToEdge;
    tempDesc.minFilter = Adachi::TextureMinFilter::Linear;
    tempDesc.magFilter = Adachi::TextureMagFilter::Linear;
    tempDesc.options = Adachi::TextureOption::None;
    auto m_Texture_Terrain = m_ResourceManager.FetchTexture("terrain.png", Adachi::TextureSemantic::Height, tempDesc);

    auto m_Material_Terrain = std::make_shared<Adachi::Material>("Terrain Material");
    m_Material_Terrain->AddShader(
		Adachi::PassName::Geometry,
		Adachi::PrimitiveTopology::TriangleList,
		{
			true,
			true,
			Adachi::CompareOperation::Less
		},
		{
			true,
			true,
			true,
			true
		},
        {
            true,
            0.5
        },
		m_Shader_Terrain, 
		{
			{"u_Model", Adachi::ShaderUniformType::Mat4},
			{"u_Color", Adachi::ShaderUniformType::Float3},

		},
		{

		},
        {
            {"texture1", std::move(m_Texture_Terrain)}
        }
	);

    auto m_MeshAsset_Terrain = Adachi::MeshBuilders::BuildTerrain({});

    auto m_Renderable_Terrain = Adachi::Renderable::CreateRenderable("Terrain Renderable", std::move(m_MeshAsset_Terrain), std::move(m_Material_Terrain));

    auto m_Entity_Terrain = Adachi::Entity::Create("Terrain");
    m_Entity_Terrain->SetRenderable(std::move(m_Renderable_Terrain));
    m_Entities.emplace("Terrain",std::move(m_Entity_Terrain));
}

void TerrainScene::OnAttach()
{
    Adachi::Scene::OnAttach();
}

void TerrainScene::OnDetach()
{
	Adachi::Scene::OnDetach();
}

void TerrainScene::OnUpdate(float time)
{
	Adachi::Scene::OnUpdate(time);

	auto bunny = GetEntity("Grass");

	ImGui::Begin("Settings");

	

    ImGui::End();
}