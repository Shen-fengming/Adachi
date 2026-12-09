#pragma once

#include "Adachi/Renderer/Texture.h"
#include <cstdint>
#include <glm/glm.hpp>
#include <glad/gl.h>

namespace Adachi {

class OpenGLTexture : public Texture
{
public:
    OpenGLTexture(const ImageData& data, TextureSemantic semantic, TextureDesc desc);
    ~OpenGLTexture() override;

    GLuint GetID() const{ return m_RendererID;}
    int32_t GetTextureUnit() const override {return m_TextureUnit;};
    GLenum GetTextureTarget() const{ return GL_TEXTURE_2D;}
    void Bind() const override;
    void UnBind() const override;

    static void ActiveTexture(uint32_t textureunit);
private:
    uint32_t m_RendererID;
    uint32_t m_TextureUnit;
};

}