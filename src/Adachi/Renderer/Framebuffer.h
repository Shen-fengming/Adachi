#pragma once

#include <memory>
#include <glm/glm.hpp>

#include "RenderEnums.h"

namespace Adachi{



struct ColorAttachmentDescription
{
    ColorFormat colorFormat;

    LoadOperation loadOperation;
    ColorClearValue clearColor;
};

class Framebuffer{
public:
    Framebuffer(int32_t width, int32_t height, DepthSetting depthSetting): m_Width(width), m_Height(height), m_DepthSetting(depthSetting){}
    virtual ~Framebuffer() = default;

    virtual void Bind() const = 0;
	virtual void Unbind() const = 0;

    // IsCompatible
    virtual void Resize(int32_t width, int32_t height) = 0;
    virtual void ClearBuffer() = 0;

    static std::shared_ptr<Framebuffer> CreateDefault(int32_t width, int32_t height, DepthSetting depthSetting);
    static std::shared_ptr<Framebuffer> CreateCustom(
        int32_t width, int32_t height, 
        DepthSetting depthSetting, 
        std::initializer_list<ColorAttachmentDescription> colorDesc);

protected:
    int32_t m_Width = 0;
    int32_t m_Height = 0;

    DepthSetting m_DepthSetting;
};
}