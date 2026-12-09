#pragma once

#include <cstdint>
#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>

#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Renderer/Framebuffer.h"

#include "Adachi/Renderer/RenderEnums.h"
#include "OpenGLDebug.h"
namespace Adachi
{
class OpenGLFramebuffer: public Framebuffer{
public:
    OpenGLFramebuffer(int32_t width, int32_t height, DepthSetting depthSetting): Framebuffer(width, height, depthSetting){}

    void Bind() const override
    {
        GLCall(glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID));
    }
    void Unbind() const override
    {
        GLCall(glBindFramebuffer(GL_FRAMEBUFFER, 0));
    }

    GLuint ID() const{return m_RendererID;}
protected:
    GLuint m_RendererID = 0;
};

class OpenGLDefaultFramebuffer final : public OpenGLFramebuffer {
public:
    OpenGLDefaultFramebuffer(int32_t width, int32_t height, DepthSetting depthSetting)
        : OpenGLFramebuffer(width, height, depthSetting)
    {}

    void Resize(int32_t width, int32_t height) override;
    void ClearBuffer() override;
private:
    LoadOperation m_LoadOperation;
    float m_ColorClearValue[4];
};

class OpenGLCustomFramebuffer final: public OpenGLFramebuffer{
public:
    // Non-default
    OpenGLCustomFramebuffer(
        int32_t width, int32_t height, 
        DepthSetting depthSetting, 
        std::initializer_list<ColorAttachmentDescription> colorDescs);
    ~OpenGLCustomFramebuffer();

    OpenGLCustomFramebuffer(const OpenGLCustomFramebuffer&) = delete;
    OpenGLCustomFramebuffer& operator=(const OpenGLCustomFramebuffer&) = delete;

    void Resize(int32_t width, int32_t height) override;
    void ClearBuffer() override;
private:
    // OpenGL specific info extracted from enum ColorFormat
    struct OpenGLColorFormatInfo {
        GLenum internalFormat;
        GLenum uploadFormat;
        GLenum uploadType;

        ColorComponentType componentType;
    };

    std::vector<OpenGLColorFormatInfo> m_ColorFormats;
    std::vector<GLuint> m_ColorAttachments;
    std::vector<LoadOperation> m_ColorLoadOperations;
    std::vector<ColorClearValue> m_ColorClearValues;

    static constexpr OpenGLColorFormatInfo ToColorFormatInfo(ColorFormat colorFormat)
    {
        switch (colorFormat) {
        case ColorFormat::R8:
            return {GL_R8, GL_RED, GL_UNSIGNED_BYTE, ToColorComponentType(colorFormat)};

        case ColorFormat::RGBA8:
            return {GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, ToColorComponentType(colorFormat)};

        case ColorFormat::R16F:
            return {GL_R16F, GL_RED, GL_FLOAT, ToColorComponentType(colorFormat)};

        case ColorFormat::RG16F:
            return {GL_RG16F, GL_RG, GL_FLOAT, ToColorComponentType(colorFormat)};

        case ColorFormat::RGBA16F:
            return {GL_RGBA16F, GL_RGBA, GL_FLOAT, ToColorComponentType(colorFormat)};

        case ColorFormat::R32F:
            return {GL_R32F, GL_RED, GL_FLOAT, ToColorComponentType(colorFormat)};

        case ColorFormat::R32I:
            return {GL_R32I, GL_RED_INTEGER, GL_INT, ToColorComponentType(colorFormat)};

        case ColorFormat::R32UI:
            return {GL_R32UI, GL_RED_INTEGER, GL_UNSIGNED_INT, ToColorComponentType(colorFormat)};
        }

        ADACHI_CORE_ERROR_AT("Unknown ColorFormat. Return default like RGBA8.")
        return {GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, ColorComponentType::Float};
    }
};




}