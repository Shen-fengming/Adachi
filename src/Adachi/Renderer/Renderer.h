#pragma once

#include <cstdint>
#include <memory>

#include "Adachi/Renderer/Buffer.h"
#include "Adachi/Renderer/Mesh.h"
#include "UniformValue.h"
#include "Adachi/Core/Window.h"
#include "Adachi/Diagnostics/Profiler.h"

#include "VertexArray.h"
#include "RenderEnums.h"
#include "UniformBuffer.h"
#include "Shader.h"
#include "Material.h"

#include "Framebuffer.h"


namespace Adachi{

class RenderEncoder;
class Texture;

// The current buffer's relative position& size in the entire window
// turn 0.0-1.0 to 0-10000
class Rect
{
public:
    Rect(float x, float y, float width, float height)
    {
        SetX(x);
        SetY(y);
        SetWidth(width);
        SetHeight(height);
    }

    void SetX(float x){m_X = std::clamp(x, 0.0f,1.0f);}
    void SetY(float y){m_Y = std::clamp(y, 0.0f,1.0f);}
    void SetWidth(float width){m_Width = std::clamp(width , 0.0f,1.0f);}
    void SetHeight(float height){m_Height = std::clamp(height, 0.0f,1.0f);}

    float GetX() const {return m_X;}
    float GetY() const {return m_Y;}
    float GetWidth() const {return m_Width;}
    float GetHeight() const {return m_Height;}

    bool operator==(const Rect&) const = default;
private:
    float m_X;
    float m_Y;
    float m_Width;
    float m_Height;
};

// The material setup for current pass
struct MaterialForCurrentPass
{
    std::shared_ptr<Shader> program;
    PrimitiveTopology topology = PrimitiveTopology::TriangleList;
};

class Renderer{
// To abandon
public: 
    //virtual void Render(Scene& scene) = 0;
    
    virtual void BeginFrame() = 0;
    virtual void EndFrame() = 0;    // reset pipeline description at the end of every pass, 

    virtual void SetupForImGUI() = 0;
protected:
    const Window& m_Window;
    // Upon OnWindowResize(), Changed set to true, Height & Width updated.
    // In the upcoming render loop, the buffers are resized
    // In EndFrame, Changed set to false again
    struct WindowStateCache{
        int Height;
        int Width;
        bool Changed = false;
    };
    WindowStateCache m_WindowStateCache;    // For openGL: the size of default opengl framebuffer
    
// To keep
public:
    explicit Renderer(const Window& window): m_Window(window){};
    virtual ~Renderer() = default;

    virtual void Init() = 0;

    // Binding
    virtual void BindShader(const Shader& shader) = 0;
    virtual void BindTexture(const Texture& textures) = 0;
    virtual void BindUniformBuffer(const UniformBuffer& uniformBuffer) = 0;

    // Renderer inner setting (Renderer-wise)
    virtual void SetDepthBuffer(const DepthSetting& depthSetup) = 0;
    virtual void SetColorMask(const ColorSetting& setting) = 0;

    // Draw
    virtual void Draw(VertexArray& vertexArray, IndexBuffer& indexBuffer) = 0;
    virtual void DrawPatch(VertexArray& vertexArray) = 0;

    static std::unique_ptr<Renderer> Create(const Window& window);

private:// The private api that get exposed to RenderEncoder
    friend class RenderEncoder;
};
}