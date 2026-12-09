#pragma once

#include <cstring>
#include <glad/gl.h>
#include <unordered_map>
#include <map>

#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Diagnostics/Log.h"
#include "Adachi/Renderer/UniformBuffer.h"
#include "Adachi/Renderer/UniformValue.h"
#include "Platform/OpenGL/OpenGLDebug.h"

namespace Adachi {

constexpr uint32_t UniformBufferDataArrayStride(UniformValueEnum type)
{
    switch (type)
    {
        case UniformValueEnum::Bool:
        case UniformValueEnum::Int:
        case UniformValueEnum::Float:
        case UniformValueEnum::Float2:
        case UniformValueEnum::Float3:
        case UniformValueEnum::Float4:
        case UniformValueEnum::Mat3:
        
        case UniformValueEnum::BoolArray:
        case UniformValueEnum::IntArray:
        case UniformValueEnum::FloatArray:
        case UniformValueEnum::Float2Array:
        case UniformValueEnum::Float3Array:
        case UniformValueEnum::Float4Array:
            return 16;

        case UniformValueEnum::Mat3Array:
            return 48;

        case UniformValueEnum::Mat4Array:
            return 64;

        default:
            return 0;
    }
}

constexpr uint32_t UniformBufferDataMatrixColumnStride(UniformValueEnum type)
{
    switch (type)
    {
        case UniformValueEnum::Bool:
        case UniformValueEnum::Int:
        case UniformValueEnum::Float:
        case UniformValueEnum::Float2:
        case UniformValueEnum::Float3:
        case UniformValueEnum::Float4:

        case UniformValueEnum::BoolArray:
        case UniformValueEnum::IntArray:
        case UniformValueEnum::FloatArray:
        case UniformValueEnum::Float2Array:
        case UniformValueEnum::Float3Array:
        case UniformValueEnum::Float4Array:
            return 0;

        case UniformValueEnum::Mat3:
        case UniformValueEnum::Mat4:
        case UniformValueEnum::Mat3Array:
        case UniformValueEnum::Mat4Array:
            return 16;

        default:
            return 0;
    }
}

// arrayCount is used only for array types.
// It must match the array length declared in the shader.
constexpr uint32_t UniformBufferDataTypeSize(UniformValueEnum type, uint32_t arrayCount = 1)
{
    switch (type)
    {
        case UniformValueEnum::Bool:
        case UniformValueEnum::Int:
        case UniformValueEnum::Float:
            return 4;

        case UniformValueEnum::Float2:
            return 8;

        case UniformValueEnum::Float3:
        case UniformValueEnum::Float4:
            return 16;

        case UniformValueEnum::Mat3:
            return 48;

        case UniformValueEnum::Mat4:
            return 64;

        case UniformValueEnum::BoolArray:
        case UniformValueEnum::IntArray:
        case UniformValueEnum::FloatArray:
        case UniformValueEnum::Float2Array:
        case UniformValueEnum::Float3Array:
        case UniformValueEnum::Float4Array:
        case UniformValueEnum::Mat3Array:
        case UniformValueEnum::Mat4Array:
            return UniformBufferDataArrayStride(type)* arrayCount;

        default:
            return 0;
    }

    return 0;
}

constexpr uint32_t UniformBufferDataTypeAlignment(UniformValueEnum type)
{
    switch (type)
    {
        case UniformValueEnum::Bool:
        case UniformValueEnum::Int:
        case UniformValueEnum::Float:
            return 4;

        case UniformValueEnum::Float2:
            return 8;

        case UniformValueEnum::Float3:
        case UniformValueEnum::Float4:
        case UniformValueEnum::Mat3:
        case UniformValueEnum::Mat4:
        case UniformValueEnum::BoolArray:
        case UniformValueEnum::IntArray:
        case UniformValueEnum::FloatArray:
        case UniformValueEnum::Float2Array:
        case UniformValueEnum::Float3Array:
        case UniformValueEnum::Float4Array:
        case UniformValueEnum::Mat3Array:
        case UniformValueEnum::Mat4Array:
            return 16;

        default:
            return 0;
    }

    return 0;
}

//aligned offset: 
// In   1.the past offset 2.current datatype's alignment
// Out  the new offset that: no less than past offset && can be divided by current alignment
constexpr uint32_t UniformBufferDataAlignTo(uint32_t offset, uint32_t alignment)
{
    if (alignment == 0)
        return offset;

    return ((offset + alignment - 1) / alignment) * alignment;
}

struct OpenGLUniformBufferElement
{
    UniformElement uniform;
    
    uint32_t Offset = 0;
    uint32_t ArrayStride = 0;
    uint32_t MatrixColumnStride = 0;
    bool IsRowMajor = false;

    // Used in calculating new offset
    uint32_t Alignment = 0;
    uint32_t Size = 0;
};

class OpenGLShader;
class OpenGLRenderer;

class OpenGLUniformbuffer: public UniformBuffer{
public:
    OpenGLUniformbuffer(const std::string& name, uint32_t bindingPoint, std::initializer_list<UniformElementWithName> list)
        :UniformBuffer(name, bindingPoint)
    {
        int currentOffset = 0;
        uint32_t index = 0;

        m_Elements.reserve(list.size());
        for(auto& pair: list){
            OpenGLUniformBufferElement newElement(pair.uniform);
            auto& elementName = pair.name;

            newElement.Alignment = UniformBufferDataTypeAlignment(newElement.uniform.Type);
            newElement.Size = UniformBufferDataTypeSize(newElement.uniform.Type, newElement.uniform.ElementCount);
            newElement.Offset = UniformBufferDataAlignTo(currentOffset, newElement.Alignment);
            newElement.ArrayStride = UniformBufferDataArrayStride(newElement.uniform.Type);
            newElement.MatrixColumnStride = UniformBufferDataMatrixColumnStride(newElement.uniform.Type);

            currentOffset = newElement.Offset + newElement.Size;

            m_Indices.emplace(index, elementName);
            ADACHI_CORE_INFO("uniform buffer element [index, name]: {},{}", index, elementName);
            m_Elements.emplace(elementName, std::move(newElement));

            ++index;
        }
        m_Size = currentOffset;

        GLCall(glGenBuffers(1, &m_RendererID));
        GLCall(glBindBuffer(GL_UNIFORM_BUFFER, m_RendererID));
        GLCall(glBufferData(GL_UNIFORM_BUFFER, m_Size, NULL, GL_STATIC_DRAW));
        GLCall(glBindBufferBase(GL_UNIFORM_BUFFER, bindingPoint, m_RendererID));
        GLCall(glBindBuffer(GL_UNIFORM_BUFFER, 0));

        UploadAll();
    }
    ~OpenGLUniformbuffer()
    {
        GLCall(glDeleteBuffers(1, &m_RendererID));
    }

    void Bind() const override
    {
        GLCall(glBindBufferBase(GL_UNIFORM_BUFFER, m_BindingPoint, m_RendererID));
    }

    void UnBind() const override
    {
        GLCall(glBindBufferBase(GL_UNIFORM_BUFFER, 0, m_RendererID));
    }

    const GLuint GetID() const {return m_RendererID;}
    
private:
    void UploadAll()
    {
        std::vector<std::byte> packed(static_cast<std::size_t>(m_Size),std::byte{0});

        const auto writeBytes = [&](std::size_t offset, const auto& value)
        {
            if(sizeof(value) + offset > packed.size())
            {
                ADACHI_CORE_ERROR("Uniform-buffer write exceeds allocated storage. Aborted.");

                return;
            }

            std::memcpy(packed.data()+ offset, &value, sizeof(value));
        };

        for(auto& [index, name]: m_Indices)
        {
            auto& element = m_Elements.at(name);

            const auto writeValue = [&](std::size_t offset, const auto& value)
            {
                using T = std::decay_t<decltype(value)>;

                if constexpr (std::is_same_v<T, bool>)
                {
                    const uint32_t gpuValue = value ? 1u : 0u;
                    writeBytes(offset, gpuValue);
                }
                else if constexpr (std::is_same_v<T, int>)
                {
                    const int32_t gpuValue =static_cast<int32_t>(value);
                    writeBytes(offset, gpuValue);
                }
                else if constexpr (std::is_same_v<T, float>)
                {
                    writeBytes(offset, value);
                }
                else if constexpr (
                    std::is_same_v<T, glm::vec2> ||
                    std::is_same_v<T, glm::vec3> ||
                    std::is_same_v<T, glm::vec4>)
                {
                    // Write components individually to avoid GLM padding.
                    for (glm::length_t i = 0; i < value.length(); ++i)
                    {
                        const float component = value[i];

                        writeBytes(
                            offset + static_cast<std::size_t>(i) * 4,
                            component);
                    }
                }
                else if constexpr (
                    std::is_same_v<T, glm::mat3> ||
                    std::is_same_v<T, glm::mat4>)
                {
                    constexpr glm::length_t dimension = std::is_same_v<T, glm::mat3> ? 3 : 4;

                    if (element.MatrixColumnStride == 0)
                    {
                        ADACHI_CORE_ERROR_AT("Matrix requires a nonzero MatrixStride");
                    }
                    for (glm::length_t column = 0;column < dimension;++column)
                    {
                        for (glm::length_t row = 0;row < dimension;++row)
                        {
                            const std::size_t major = element.IsRowMajor ? row : column;

                            const std::size_t minor = element.IsRowMajor ? column : row;

                            const float component = value[column][row];

                            writeBytes(
                                offset + major * element.MatrixColumnStride + minor * 4, component);
                        }
                    }
                }
            };

            std::visit(
            [&](const auto& value)
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (IsStdVector<T>::value)
                    {
                        for (std::size_t i = 0; i < value.size(); ++i)
                        {
                            using Item = typename T::value_type;
                            const Item item = value[i];

                            writeValue(static_cast<std::size_t>(element.Offset) + i*element.ArrayStride, item);
                        }
                    }
                    else {
                        writeValue(element.Offset, value);
                    }
                },
                element.uniform.Value
            );
        }

        if (!packed.empty())
        {
            GLCall(glBindBuffer(GL_UNIFORM_BUFFER, m_RendererID));

            GLCall(glBufferSubData(
                GL_UNIFORM_BUFFER,
                0,
                static_cast<GLsizeiptr>(packed.size()),
                packed.data()));

            GLCall(glBindBuffer(GL_UNIFORM_BUFFER, 0));
        }
    }

    bool SetAndUploadValue(const std::string name, const UniformElement& uniform, bool& success) override
    {
        // Uniform exists
        if(!m_Elements.contains(name))
        {
            ADACHI_CORE_ERROR(
                "Error OpenGLUniformBuffer::SetAndUploadValue: uniform of name {} not found.",
                name
            );
            success = false;
            return false;
        }
        auto& element = m_Elements.at(name);

        if(element.uniform.Type != uniform.Type)
        {
            ADACHI_CORE_ERROR("Error OpenGLUniformBuffer::SetAndUploadValue: Uniform buffer element type mismatch: expect {}, get {}.",
                ToString(element.uniform.Type),
                ToString(uniform.Type)
            );
            return false;        
        }

        if(element.uniform.ElementCount != uniform.ElementCount)
        {
            ADACHI_CORE_ERROR("Error OpenGLUniformBuffer::SetAndUploadValue: Uniform element count mismatch: expect {}, get {}",
                element.uniform.ElementCount,
                uniform.ElementCount
            );
            success = false;
            return false;
        }
        
        if(element.uniform.Value == uniform.Value)
        {
            success = true;
            return false;   
        }
        
        element.uniform.Value = uniform.Value;
        std::vector<std::byte> packed(static_cast<std::size_t>(element.Size),std::byte{0});

        const auto writeBytes = [&](std::size_t offset, const auto& value)
        {
            std::memcpy(packed.data()+offset, &value, sizeof(value));
        };

        const auto writeValue = [&](std::size_t offset, const auto& value)
        {
            using T = std::decay_t<decltype(value)>;

            if constexpr (std::is_same_v<T, bool>)
            {
                const uint32_t gpuValue = value ? 1u : 0u;
                writeBytes(offset, gpuValue);
            }
            else if constexpr (std::is_same_v<T, int>)
            {
                const int32_t gpuValue =static_cast<int32_t>(value);
                writeBytes(offset, gpuValue);
            }
            else if constexpr (std::is_same_v<T, float>)
            {
                writeBytes(offset, value);
            }
            else if constexpr (
                std::is_same_v<T, glm::vec2> ||
                std::is_same_v<T, glm::vec3> ||
                std::is_same_v<T, glm::vec4>)
            {
                // Write components individually to avoid GLM padding.
                for (glm::length_t i = 0; i < value.length(); ++i)
                {
                    const float component = value[i];

                    writeBytes(
                        offset + static_cast<std::size_t>(i) * 4,
                        component);
                }
            }
            else if constexpr (
                std::is_same_v<T, glm::mat3> ||
                std::is_same_v<T, glm::mat4>)
            {
                constexpr glm::length_t dimension = std::is_same_v<T, glm::mat3> ? 3 : 4;

                if (element.MatrixColumnStride == 0)
                {
                    ADACHI_CORE_ERROR_AT("Matrix requires a nonzero MatrixStride");
                }
                for (glm::length_t column = 0;column < dimension;++column)
                {
                    for (glm::length_t row = 0;row < dimension;++row)
                    {
                        const std::size_t major = element.IsRowMajor ? row : column;

                        const std::size_t minor = element.IsRowMajor ? column : row;

                        const float component = value[column][row];

                        writeBytes(
                            offset + major * element.MatrixColumnStride + minor * 4, component);
                    }
                }
            }
        };

        std::visit(
        [&](const auto& value)
            {
                using T = std::decay_t<decltype(value)>;

                if constexpr (IsStdVector<T>::value)
                {
                    for (std::size_t i = 0; i < value.size(); ++i)
                    {
                        using Item = typename T::value_type;
                        const Item item = value[i];

                        writeValue(static_cast<std::size_t>(i*element.ArrayStride), item);
                    }
                }
                else {
                    writeValue(0, value);
                }
            },
            element.uniform.Value
        );

        if (!packed.empty())
        {
            GLCall(glBindBuffer(GL_UNIFORM_BUFFER, m_RendererID));

            GLCall(glBufferSubData(
                GL_UNIFORM_BUFFER,
                element.Offset,
                static_cast<GLsizeiptr>(packed.size()),
                packed.data()));

            GLCall(glBindBuffer(GL_UNIFORM_BUFFER, 0));

            success = true;
            return true;
        }

        success = false;
        return false;
    }

    std::pair<std::string_view, const OpenGLUniformBufferElement*> GetNameAndElement(uint32_t index) const
    {
        auto it = m_Indices.find(index);
        if (it == m_Indices.end())
            return {"", nullptr};

        return {it->second, &m_Elements.at(it->second)};
    }

    friend OpenGLRenderer;
    friend OpenGLShader;

    GLuint m_RendererID;
    std::map<uint32_t, std::string> m_Indices;
    std::unordered_map<std::string, OpenGLUniformBufferElement> m_Elements;
};

}