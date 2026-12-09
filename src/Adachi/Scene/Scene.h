#pragma once

#include <array>
#include <glm/glm.hpp>
#include <string>
#include <ranges>

#include "Adachi/Diagnostics/Log.h"
#include "Adachi/Event/Event.h"
#include "Adachi/Renderer/Renderable.h"
#include "Adachi/Renderer/RenderPipeline.h"
#include "Adachi/Scene/Camera.h"
#include "Adachi/Scene/Entity.h"
#include "Adachi/Core/Window.h"
#include "Adachi/Resource/ResourceManager.h"

namespace Adachi {

struct ViewData {
  glm::mat4 view{1.0f};
  glm::mat4 projection{1.0f};
};

struct RenderItem {
  const Adachi::RenderablePart &Renderable;
  glm::mat4 Transform;
};

class Scene {
public:
  Scene(const std::string &name, ResourceManager& manager, RenderPipeline& pipeline, Window& window) : m_Name(name), m_ResourceManager(manager), m_RenderPipeline(pipeline), m_window(window){}
  virtual ~Scene() = default;

  virtual void OnAttach();
  virtual void OnDetach();
  virtual void OnEvent(Event &event) = 0;
  virtual void OnUpdate(float time);

public:
  const std::string &GetName() const { return m_Name; }

  const glm::mat4 GetViewMat() const{return m_Camera.GetViewMatrix();}
  const glm::mat4 GetProjectionMat() const{return m_Camera.GetProjectionMatrix();}

  auto GetRenderables() const;

  std::weak_ptr<Entity> GetEntity(const std::string& name) const;

  // UpdateRenderableInstances
  std::vector<RenderableInstance>& GetRenderableInstances() noexcept{return m_RenderableInstances;}

  RenderScene m_RenderScene;
protected:
  Camera& GetCamera(){return m_Camera;}

  std::string m_Name;
  //std::vector<std::unique_ptr<Entity>> m_Entities;
  std::unordered_map<std::string, std::shared_ptr<Entity>> m_Entities;
  Camera m_Camera;

  // Lights           container? <unique_ptr>
  // std::list<Light>

  ResourceManager& m_ResourceManager;
  RenderPipeline& m_RenderPipeline;

  // Resources for drawing
  std::vector<RenderableInstance> m_RenderableInstances;
  // Window info

private:
  Window& m_window;

  void DrawFpsPanel(float deltaTime);
};

} // namespace Adachi