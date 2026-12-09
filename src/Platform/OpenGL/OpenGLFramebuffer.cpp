#include "OpenGLFramebuffer.h"

namespace Adachi {

#pragma region Default
void OpenGLDefaultFramebuffer::Resize(int32_t width, int32_t height)
{
    if (width < 0 || height < 0)
        return;

    m_Width = width;
    m_Height = height;

    GLCall(glViewport(0, 0, width, height));
}

void OpenGLDefaultFramebuffer::ClearBuffer()
{
    glClearBufferfv(GL_COLOR, 0, m_ColorClearValue);
}
#pragma endregion

#pragma region Custom
OpenGLCustomFramebuffer::OpenGLCustomFramebuffer(
    int32_t width, 
    int32_t height, 
    DepthSetting depthSetting, 
    std::initializer_list<ColorAttachmentDescription> colorDesc)
    :OpenGLFramebuffer(width, height, depthSetting)
{
    // Color Attachments
    GLCall(glGenFramebuffers(1, &m_RendererID));
    GLCall(glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID));

    m_ColorAttachments.resize(colorDesc.size());
    m_ColorFormats.reserve(colorDesc.size());

    glGenTextures(static_cast<GLsizei>(m_ColorAttachments.size()),m_ColorAttachments.data());

    std::vector<GLenum> drawBuffers;
    drawBuffers.reserve(colorDesc.size());

    std::size_t index = 0;

    for(const auto& desc: colorDesc)
    {
        auto info = ToColorFormatInfo(desc.colorFormat);
        const GLuint textureID = m_ColorAttachments[index];
        const GLenum attachment = GL_COLOR_ATTACHMENT0 + static_cast<GLenum>(index);

        GLCall(glBindTexture(GL_TEXTURE_2D, textureID));

        GLCall(glTexImage2D(
            GL_TEXTURE_2D,
            0,
            info.internalFormat,
            width,
            height,
            0,
            info.uploadFormat,
            info.uploadType,
            nullptr
        ));

        GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST));
        GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST));
        GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
        GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));

        GLCall(glFramebufferTexture2D(
        GL_FRAMEBUFFER,
        attachment,
        GL_TEXTURE_2D,
        textureID,
        0));

        if(desc.loadOperation == LoadOperation::Clear)
        {
            std::visit([&](const auto& color) {
                using T = std::decay_t<decltype(color)>;

                if constexpr (std::is_same_v<T, glm::vec4>) {
                    if(info.componentType!=ColorComponentType::Float)
                    {
                        ADACHI_CORE_ERROR_AT("ClearColorValue of index {} should be float4.", index)
                    }                
                }
                else if constexpr (std::is_same_v<T, glm::ivec4>) {
                    if(info.componentType!=ColorComponentType::SignedInteger)
                    {
                        ADACHI_CORE_ERROR_AT("ClearColorValue of index {} should be int4.", index)
                    } 
                }
                else if constexpr (std::is_same_v<T, glm::uvec4>) {
                    if(info.componentType!=ColorComponentType::UnsignedInteger)
                    {
                        ADACHI_CORE_ERROR_AT("ClearColorValue of index {} should be uint4.", index)
                    } 
                }
            }, desc.clearColor);
        }

        drawBuffers.push_back(attachment);
        m_ColorFormats.push_back(std::move(info));
        m_ColorLoadOperations.push_back(desc.loadOperation);
        m_ColorClearValues.push_back(std::move(desc.clearColor));
        index++;
    }

    if (drawBuffers.empty()) 
    {
        GLCall(glDrawBuffer(GL_NONE));
        GLCall(glReadBuffer(GL_NONE));
    } 
    else 
    {
        GLCall(glDrawBuffers(static_cast<GLsizei>(drawBuffers.size()),drawBuffers.data()));
    }

    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

    GLCall(glBindTexture(GL_TEXTURE_2D, 0));
    GLCall(glBindFramebuffer(GL_FRAMEBUFFER, 0));

    if (status != GL_FRAMEBUFFER_COMPLETE) {
        ADACHI_CORE_ERROR_AT("Framebuffer is incomplete");
    }
}

OpenGLCustomFramebuffer::~OpenGLCustomFramebuffer()
{
    glDeleteTextures(static_cast<GLsizei>(m_ColorAttachments.size()),m_ColorAttachments.data());
    glDeleteFramebuffers(1, &m_RendererID);
}

void OpenGLCustomFramebuffer::Resize(int32_t width, int32_t height)
{
    if (width <= 0 || height <= 0)
        return;

    if (width == m_Width && height == m_Height)
        return;

    for (std::size_t i = 0; i < m_ColorAttachments.size(); ++i) {
        const auto& info = m_ColorFormats[i];

        glBindTexture(GL_TEXTURE_2D, m_ColorAttachments[i]);

        glTexImage2D(
            GL_TEXTURE_2D, 0,
            info.internalFormat,
            width, height, 0,
            info.uploadFormat,
            info.uploadType,
            nullptr
        );
    }

    GLCall(glViewport(0, 0, width, height));

    // Resize depth/stencil storage here too, if present.
    m_Width = width;
    m_Height = height;
}

void OpenGLCustomFramebuffer::ClearBuffer()
{
    for(int i=0;i<m_ColorLoadOperations.size();i++)
    {
        if (m_ColorLoadOperations[i] != LoadOperation::Clear)
            continue;

        const auto& value = m_ColorClearValues.at(i);
        const auto componentType = m_ColorFormats.at(i).componentType;
        const GLint drawBufferIndex = static_cast<GLint>(i);

        std::visit([drawBufferIndex](const auto& color) {
            using T = std::decay_t<decltype(color)>;

            if constexpr (std::is_same_v<T, glm::vec4>) {
                GLCall(glClearBufferfv(GL_COLOR, drawBufferIndex, glm::value_ptr(color)));
            }
            else if constexpr (std::is_same_v<T, glm::ivec4>) {
                GLCall(glClearBufferiv(GL_COLOR, drawBufferIndex, glm::value_ptr(color)));
            }
            else if constexpr (std::is_same_v<T, glm::uvec4>) {
                GLCall(glClearBufferuiv(GL_COLOR, drawBufferIndex, glm::value_ptr(color)));
            }
        }, value);
    }

}
#pragma endregion
}