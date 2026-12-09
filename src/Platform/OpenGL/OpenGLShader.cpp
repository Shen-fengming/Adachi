#include <cstdint>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <vector>

#include "OpenGLShader.h"
#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Diagnostics/Log.h"
#include "Adachi/Diagnostics/Profiler.h"
#include "Adachi/Renderer/Shader.h"
#include "Adachi/Renderer/UniformValue.h"
#include "Platform/OpenGL/OpenGLDebug.h"
#include "Platform/OpenGL/OpenGLUniformbuffer.h"

namespace Adachi{

OpenGLShader::OpenGLShader(const ShaderProgramSource& source)
{
    if(source.tessEvaluation == nullptr)
        CompileShader(source.vertex, source.fragment);
    else
        CompileShader(source.vertex, source.fragment, source.tessControl, source.tessEvaluation);

    Reflect();
}

OpenGLShader::~OpenGLShader(){
    ADACHI_PROFILE_FUNCTION();

    GLCall(glDeleteProgram(m_RendererID));
}

void OpenGLShader::Bind() const
{
    ADACHI_PROFILE_FUNCTION();

    glUseProgram(m_RendererID);
}

void OpenGLShader::Unbind() const
{
    ADACHI_PROFILE_FUNCTION();

    glUseProgram(0);
}

void OpenGLShader::CompileShader(const char* vertexShaderCode, const char* fragmentShaderCode)
{
    //ADACHI_CORE_INFO("Shader code: {}", "Hi");
    unsigned int vertexShader{}, fragmentShader{};

    int success{};
    char infoLog[512]{};

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    GLCall(glShaderSource(vertexShader, 1, &vertexShaderCode, NULL));
    GLCall(glCompileShader(vertexShader));
    GLCall(glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success));
    if (!success) {
      glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
    }
    ADACHI_CORE_ASSERT(success, "Vertex shader creation failed: {}", infoLog);

    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    GLCall(glShaderSource(fragmentShader, 1, &fragmentShaderCode, NULL));
    GLCall(glCompileShader(fragmentShader));
    GLCall(glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success));
    if (!success) {
      glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
      //throw std::runtime_error(infoLog);
    }
    ADACHI_CORE_ASSERT(success, "Fragment shader of creation failed: {}", infoLog);

    m_RendererID = glCreateProgram();
    GLCall(glAttachShader(m_RendererID, vertexShader));
    GLCall(glAttachShader(m_RendererID, fragmentShader));
    GLCall(glLinkProgram(m_RendererID));
    GLCall(glGetProgramiv(m_RendererID, GL_LINK_STATUS, &success));
    if (!success) {
      glGetProgramInfoLog(m_RendererID, 512, NULL, infoLog);
    }
    ADACHI_CORE_ASSERT(success, "Shader linking failed: {}", infoLog);

    GLCall(glDeleteShader(vertexShader));
    GLCall(glDeleteShader(fragmentShader));
}

void OpenGLShader::CompileShader(const char* vertexShaderCode, const char* fragmentShaderCode, const char* tesControlShaderCode, const char* tesEvaluationShaderCode)
{
    unsigned int vertexShader{}, fragmentShader{}, tesControlShader{}, tesEvaluationShader{};

    int success{};
    char infoLog[512]{};

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    GLCall(glShaderSource(vertexShader, 1, &vertexShaderCode, NULL));
    GLCall(glCompileShader(vertexShader));
    GLCall(glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success));
    if (!success) {
      glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
    }
    ADACHI_CORE_ASSERT(success, "Vertex shader creation failed: {}", infoLog);

    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    GLCall(glShaderSource(fragmentShader, 1, &fragmentShaderCode, NULL));
    GLCall(glCompileShader(fragmentShader));
    GLCall(glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success));
    if (!success) {
      glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
    }
    ADACHI_CORE_ASSERT(success, "Fragment shader creation failed: {}", infoLog);

    tesControlShader = glCreateShader(GL_TESS_CONTROL_SHADER);
    GLCall(glShaderSource(tesControlShader, 1, &tesControlShaderCode, NULL));
    GLCall(glCompileShader(tesControlShader));
    GLCall(glGetShaderiv(tesControlShader, GL_COMPILE_STATUS, &success));
    if (!success) {
      glGetShaderInfoLog(tesControlShader, 512, NULL, infoLog);
    }
    ADACHI_CORE_ASSERT(success, "Tesselation control shader creation failed: {}", infoLog);

    tesEvaluationShader = glCreateShader(GL_TESS_EVALUATION_SHADER);
    GLCall(glShaderSource(tesEvaluationShader, 1, &tesEvaluationShaderCode, NULL));
    GLCall(glCompileShader(tesEvaluationShader));
    GLCall(glGetShaderiv(tesEvaluationShader, GL_COMPILE_STATUS, &success));
    if (!success) {
      glGetShaderInfoLog(tesEvaluationShader, 512, NULL, infoLog);
    }
    ADACHI_CORE_ASSERT(success, "Tesselation evaluation shader creation failed: {}", infoLog);

    m_RendererID = glCreateProgram();
    GLCall(glAttachShader(m_RendererID, vertexShader));
    GLCall(glAttachShader(m_RendererID, fragmentShader));
    GLCall(glAttachShader(m_RendererID, tesControlShader));
    GLCall(glAttachShader(m_RendererID, tesEvaluationShader));
    GLCall(glGetProgramiv(m_RendererID, GL_LINK_STATUS, &success));
    if (!success) {
      glGetProgramInfoLog(m_RendererID, 512, NULL, infoLog);
    }
    ADACHI_CORE_ASSERT(success, "Shader linking failed: {}", infoLog);

    GLCall(glDeleteShader(vertexShader));
    GLCall(glDeleteShader(fragmentShader));
    GLCall(glDeleteShader(tesControlShader));
    GLCall(glDeleteShader(tesEvaluationShader));
}

void OpenGLShader::Reflect()
{
    decltype(m_ShaderUniforms) reflectedShaderUniforms;
    decltype(m_ShaderSamplers) reflectedShaderSamplers;
    decltype(m_UniformBuffers) reflectedUniformBuffers;

    // Uniform Buffer
    GLint blockCount = 0;
    glGetProgramiv(m_RendererID,GL_ACTIVE_UNIFORM_BLOCKS,&blockCount);
    std::vector<std::string> blockNames(static_cast<std::size_t>(blockCount));

    for (GLint i = 0; i < blockCount; ++i)
    {
        const GLuint blockIndex = static_cast<GLuint>(i);

        GLint nameCapacity = 0;
        glGetActiveUniformBlockiv(
            m_RendererID,
            blockIndex,
            GL_UNIFORM_BLOCK_NAME_LENGTH,
            &nameCapacity);

        std::vector<GLchar> nameBuffer(static_cast<std::size_t>(nameCapacity));

        GLsizei nameLength = 0;
        glGetActiveUniformBlockName(
            m_RendererID,
            blockIndex,
            nameCapacity,
            &nameLength,
            nameBuffer.data());
        std::string name(nameBuffer.data(),static_cast<std::size_t>(nameLength));

        UniformBufferInfo info{};
        info.blockIndex = blockIndex;

        GLint bindingPoint = 0;
        glGetActiveUniformBlockiv(
            m_RendererID,
            blockIndex,
            GL_UNIFORM_BLOCK_BINDING,
            &bindingPoint);
        info.bindingPoint = static_cast<GLuint>(bindingPoint);

        glGetActiveUniformBlockiv(
            m_RendererID,
            blockIndex,
            GL_UNIFORM_BLOCK_DATA_SIZE,
            &info.byteSize);

        glGetActiveUniformBlockiv(
            m_RendererID,
            blockIndex,
            GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS,
            &info.memberCount);

        blockNames[static_cast<std::size_t>(i)] = name;
        reflectedUniformBuffers.emplace(std::move(name), std::move(info));
    }

    //Reflect all active uniforms: 1.shader uniforms 2.texture samplers 3.members of uniform-block.
    GLint uniformCount = 0;
    GLint maxNameLength = 0;

    glGetProgramiv(m_RendererID, GL_ACTIVE_UNIFORMS, &uniformCount);
    glGetProgramiv(m_RendererID, GL_ACTIVE_UNIFORM_MAX_LENGTH, &maxNameLength);

    if (uniformCount > 0)
    {
        std::vector<GLchar> nameBuffer(static_cast<std::size_t>(maxNameLength));

        for (GLint i = 0; i < uniformCount; ++i)
        {
            const GLuint uniformIndex = static_cast<GLuint>(i);

            GLsizei nameLength = 0;
            GLint activeArraySize = 0;
            GLenum type = 0;

            glGetActiveUniform(
                m_RendererID,
                static_cast<GLuint>(i),
                maxNameLength,
                &nameLength,
                &activeArraySize,
                &type,
                nameBuffer.data());

            
            std::string name(nameBuffer.data(),static_cast<std::size_t>(nameLength));

            const auto queryUniformProperty =
                [&](GLenum property) -> GLint
                {
                    GLint value = 0;
                    glGetActiveUniformsiv(
                        m_RendererID,
                        1,
                        &uniformIndex,
                        property,
                        &value);
                    return value;
                };

            const GLint blockIndex = queryUniformProperty(GL_UNIFORM_BLOCK_INDEX);
            if (blockIndex != -1)
            {
                // Current active uniform is a member of uniform block
                auto arrayStride = queryUniformProperty(GL_UNIFORM_ARRAY_STRIDE);
                auto enumType = ToUniformValueEnum(type, arrayStride);

                OpenGLUniformBufferElement member{UniformElement{enumType, static_cast<std::uint32_t>(activeArraySize)}};
                member.Offset = queryUniformProperty(GL_UNIFORM_OFFSET);
                member.ArrayStride = arrayStride;
                member.MatrixColumnStride = queryUniformProperty(GL_UNIFORM_MATRIX_STRIDE);
                member.IsRowMajor = queryUniformProperty(GL_UNIFORM_IS_ROW_MAJOR) != 0;

                const auto& blockName = blockNames.at(static_cast<std::size_t>(blockIndex));
                reflectedUniformBuffers.at(blockName).elements.emplace(std::move(name),std::move(member));

                continue;
            }


            const GLint location = glGetUniformLocation(m_RendererID, name.c_str());
            // Some active uniforms, such as atomic counters,
            // have no ordinary uniform location.
            if (location == -1)
                continue;

            const auto target = GetSamplerTextureTarget(type);

            if (target)
            {
                SamplerInfo info{};
                info.type = type;
                info.location = location;
                info.activeArraySize = activeArraySize;
                info.textureTarget = *target;
                info.storage = std::nullopt;

                reflectedShaderSamplers.emplace(std::move(name), std::move(info));
            }
            else 
            {
                // noraml uniform
                // A one-element array still has an array name.
                // Self-defined struct in OpenGL like 
                // struct Light{vec4 color; float intensity;};
                // uniform Light lights[4]
                // You get names like 
                // lights[0].color        GL_FLOAT_VEC3  1
                // lights[0].intensity    GL_FLOAT       1
                // lights[1].color        GL_FLOAT_VEC3  1
                // lights[1].intensity    GL_FLOAT       1
                // lights[0].color is a struct member, but treated as single uniform, not an array uniform.
                const bool hasArraySuffix = name.size() >= 3 && name.compare(name.size() - 3, 3, "[0]") == 0;

                UniformInfo info{location,UniformElement{ToUniformValueEnum(type, activeArraySize > 1 || hasArraySuffix), static_cast<std::uint32_t>(activeArraySize)}};

                reflectedShaderUniforms.emplace(std::move(name), std::move(info));
            }
        }
    }

    m_ShaderSamplers.swap(reflectedShaderSamplers);
    m_ShaderUniforms.swap(reflectedShaderUniforms);

    for(auto& [name, uniformBuffer]: reflectedUniformBuffers)
    {
        uniformBuffer.GenerateIndices();
    }
    m_UniformBuffers.swap(reflectedUniformBuffers);
}

bool OpenGLShader::ExamineUniformValue(const std::string& uniformName, const UniformValue& uniformValue)
{
    auto it = m_ShaderUniforms.find(uniformName);
    if(it == m_ShaderUniforms.end())
    {
        ADACHI_CORE_ERROR_AT("Uniform name {} not found in shader", uniformName);
        return false;
    }
    auto& storedInfo = it->second;

    auto result = std::visit([&](const auto& value)->bool
        {
            using T = std::decay_t<decltype(value)>;
            using Traits = UniformTraits<T>;
            using Element = typename Traits::Element;

            auto newValueType = GetType(value);
            auto newValueCount = UniformElement::Count(value);

            if(storedInfo.requirement.Type != newValueType)
            {
                ADACHI_CORE_ERROR_AT("Uniform {} expect type {}, get type {}",
                    uniformName,
                    ToString(storedInfo.requirement.Type),
                    ToString(newValueType)
                );
                return false;
            }
            if(storedInfo.requirement.ElementCount != newValueCount)
            {
                ADACHI_CORE_ERROR_AT("Uniform {} expect element count {}, get count {}",
                    uniformName,
                    storedInfo.requirement.ElementCount,
                    newValueCount
                );
                return false;
            }

            return true;
        },
        uniformValue
    );

    return result;
}

bool OpenGLShader::SetUniformValue(const std::string& uniformName, const UniformValue& uniformValue)
{
    auto& storedInfo = m_ShaderUniforms.at(uniformName);
    if (storedInfo.storage && storedInfo.storage.value() == uniformValue)
    {
        return false;
    }

    std::visit([&](const auto& value)->void
        {
            using T = std::decay_t<decltype(value)>;
            using Traits = UniformTraits<T>;
            using Element = typename Traits::Element;

            if constexpr (Traits::isArray) {
                const auto count = static_cast<GLsizei>(value.size());
                
                if constexpr (std::is_same_v<Element, bool>)
                {
                    UniformValueTraits<bool>::upload(storedInfo.location, value);
                }
                else if constexpr (std::is_arithmetic_v<Element>)
                {
                    UniformValueTraits<Element>::upload(storedInfo.location, count, value.data());
                }
                else
                {
                    UniformValueTraits<Element>::upload(storedInfo.location, count, glm::value_ptr(value.front()));
                }
            }
            else {
                if constexpr (std::is_same_v<T, int> ||std::is_same_v<T, float> || std::is_same_v<T, bool>)
                {
                    UniformValueTraits<Element>::upload(storedInfo.location, 1, &value);
                }
                else {
                    // GLM vector or matrix.
                    UniformValueTraits<Element>::upload(storedInfo.location, 1, glm::value_ptr(value));
                }
            }
            storedInfo.storage = value;
        },
        uniformValue
    );

    return true;
}

bool OpenGLShader::ExamineTexture(const std::string& samplerName, const std::vector<std::shared_ptr<Texture>>& textures)
{
    auto it = m_ShaderSamplers.find(samplerName);
    if(it == m_ShaderSamplers.end())
    {
        ADACHI_CORE_ERROR_AT("Shader sampler name {} not found", samplerName);
        return false;
    }
    auto& info = it->second;
        
    if(textures.size()!=info.activeArraySize)
    {
        ADACHI_CORE_ERROR("Sampler {} expects array of size {}, get {}.",
            samplerName,
            info.activeArraySize,
            textures.size()
        );
        return false;
    }

    for (const auto& texture : textures)
    {
        auto openGLTexture = std::static_pointer_cast<OpenGLTexture>(texture);
        if (openGLTexture->GetTextureTarget() != info.textureTarget)
        {
            ADACHI_CORE_ERROR("Sampler {} expects array of size {}, get {}.",
                samplerName,
                GLenumToString(info.textureTarget),
                GLenumToString(openGLTexture->GetTextureTarget())
            );
            return false;
        }
    }

    return true;
}

bool OpenGLShader::SetTextureUnit(const std::string& samplerName, const std::vector<int32_t>& textureUnits)
{
    auto& info = m_ShaderSamplers.at(samplerName);
    if (info.storage && *info.storage == textureUnits)
        return false;

    GLCall(glProgramUniform1iv(
        m_RendererID,
        info.location,
        static_cast<GLsizei>(textureUnits.size()),
        textureUnits.data()));

    info.storage = textureUnits;

    return true;
}

bool OpenGLShader::ExamineUniformBuffer(const std::string& uniformBlockName, const std::shared_ptr<UniformBuffer>& uniformBuffer)
{
    if(!m_UniformBuffers.contains(uniformBlockName))
    {
        ADACHI_CORE_ERROR_AT("Uniform block named {} not found in shader.", uniformBlockName);
        return false;
    }

    auto& info = m_UniformBuffers.at(uniformBlockName);
    auto& openGLUniformBuffer = static_cast<OpenGLUniformbuffer&>(*uniformBuffer.get());

    if(static_cast<uint32_t>(info.byteSize) != uniformBuffer->GetSize())
    {
        ADACHI_CORE_ERROR(
            "Uniform block {} has size {}, got buffer of size {}.",
                uniformBlockName,
                std::to_string(static_cast<uint32_t>(info.byteSize)),
                std::to_string(openGLUniformBuffer.GetSize())
        );
        return false;
    }

    for(auto& [index, requiredName]: info.indices)
    {
        auto& required = info.elements.at(requiredName);
        auto [newName, newElementptr] = openGLUniformBuffer.GetNameAndElement(index);

        if(newName != requiredName)
        {
            ADACHI_CORE_ERROR_AT(
                "Error OpenGLShader::ExamineUniformBuffer: Expect uniform block element[{}] of name {}, get name {}.", 
                index, 
                requiredName,
                newName
            );
            return false;
        }
        
        if(newElementptr->uniform.Type != required.uniform.Type)
        {
            ADACHI_CORE_ERROR_AT(
                "Expect uniform block element[{}] of name {}, type {}; get type {}",
                index, 
                requiredName,
                ToString(required.uniform.Type),
                ToString(newElementptr->uniform.Type)
            );
            return false;
        }

        if(newElementptr->uniform.ElementCount != required.uniform.ElementCount)
        {
            ADACHI_CORE_ERROR(
                "Expect uniform block element[{}] of name {}, element count {}; get count {}.",
                index,
                requiredName,
                required.uniform.ElementCount,
                newElementptr->uniform.ElementCount
            );

            return false;
        }
    }

    return true;
}

bool OpenGLShader::SetUniformBufferBinding(const std::string& uniformBufferName, const GLuint bindingPoint)
{
    auto& info = m_UniformBuffers.at(uniformBufferName);

    if(info.bindingPoint == bindingPoint)   // no empty because it is defaulted to 0
    {
        return false;
    }

    GLCall(glUniformBlockBinding(m_RendererID, info.blockIndex, bindingPoint));

    info.bindingPoint = bindingPoint;
    return true;
}

void OpenGLShader::PrintUniformBlocks(GLint program)
{
    // Uniform blocks used by the current program.
    if (program != 0) {
        GLint blockCount = 0;
        GLint maximumNameLength = 0;

        glGetProgramiv(
            program,
            GL_ACTIVE_UNIFORM_BLOCKS,
            &blockCount
        );
        glGetProgramiv(
            program,
            GL_ACTIVE_UNIFORM_BLOCK_MAX_NAME_LENGTH,
            &maximumNameLength
        );

        std::vector<GLchar> name(
            static_cast<size_t>(std::max(maximumNameLength, 1))
        );

        for (GLint block = 0; block < blockCount; ++block) {
            GLsizei nameLength = 0;
            GLint bindingPoint = 0;
            GLint requiredSize = 0;
            GLint uniformBuffer = 0;
            GLint64 boundOffset = 0;
            GLint64 boundSize = 0;

            glGetActiveUniformBlockName(
                program,
                static_cast<GLuint>(block),
                maximumNameLength,
                &nameLength,
                name.data()
            );

            glGetActiveUniformBlockiv(
                program,
                static_cast<GLuint>(block),
                GL_UNIFORM_BLOCK_BINDING,
                &bindingPoint
            );

            glGetActiveUniformBlockiv(
                program,
                static_cast<GLuint>(block),
                GL_UNIFORM_BLOCK_DATA_SIZE,
                &requiredSize
            );

            glGetIntegeri_v(
                GL_UNIFORM_BUFFER_BINDING,
                static_cast<GLuint>(bindingPoint),
                &uniformBuffer
            );

            glGetInteger64i_v(
                GL_UNIFORM_BUFFER_START,
                static_cast<GLuint>(bindingPoint),
                &boundOffset
            );

            glGetInteger64i_v(
                GL_UNIFORM_BUFFER_SIZE,
                static_cast<GLuint>(bindingPoint),
                &boundSize
            );

            ADACHI_CORE_INFO(
            "Uniform block \"{}\": binding={}, UBO={}, requiredSize={}, "
            "boundOffset={}, boundSize={}",
            name.data(),
            bindingPoint,
            uniformBuffer,
            requiredSize,
            boundOffset,
            boundSize);
        }
    }
}

void OpenGLShader::PrintShaderUniform(GLuint program, const char* name)
{
    const GLint location = glGetUniformLocation(program, name);

    ADACHI_CORE_INFO(
        "Uniform '{}' location: {}",
        name,
        location);

    // The uniform may not exist or may have been optimized out.
    if (location == -1)
        return;

    const GLchar* uniformNames[] = { name };
    GLuint uniformIndex = GL_INVALID_INDEX;

    glGetUniformIndices(
        program,
        1,
        uniformNames,
        &uniformIndex);

    if (uniformIndex == GL_INVALID_INDEX)
    {
        ADACHI_CORE_WARN(
            "Could not find active uniform information for '{}'",
            name);
        return;
    }

    GLint uniformType = 0;
    GLint uniformArraySize = 0;

    glGetActiveUniformsiv(
        program,
        1,
        &uniformIndex,
        GL_UNIFORM_TYPE,
        &uniformType);

    glGetActiveUniformsiv(
        program,
        1,
        &uniformIndex,
        GL_UNIFORM_SIZE,
        &uniformArraySize);

    UniformValue value;

    switch (uniformType)
    {
        case GL_INT:
        case GL_BOOL:
        case GL_SAMPLER_2D:
        case GL_SAMPLER_CUBE:
        {
            if (uniformArraySize == 1)
            {
                GLint result = 0;
                glGetUniformiv(program, location, &result);
                value = static_cast<int>(result);
            }
            else
            {
                std::vector<GLint> results(
                    static_cast<std::size_t>(uniformArraySize));

                glGetUniformiv(
                    program,
                    location,
                    results.data());

                value = std::vector<int>(
                    results.begin(),
                    results.end());
            }

            break;
        }

        case GL_INT_VEC2:
        case GL_BOOL_VEC2:
        {
            std::vector<GLint> results(
                static_cast<std::size_t>(uniformArraySize) * 2);

            glGetUniformiv(program, location, results.data());

            value = std::vector<int>(
                results.begin(),
                results.end());

            break;
        }

        case GL_INT_VEC3:
        case GL_BOOL_VEC3:
        {
            std::vector<GLint> results(
                static_cast<std::size_t>(uniformArraySize) * 3);

            glGetUniformiv(program, location, results.data());

            value = std::vector<int>(
                results.begin(),
                results.end());

            break;
        }

        case GL_INT_VEC4:
        case GL_BOOL_VEC4:
        {
            std::vector<GLint> results(
                static_cast<std::size_t>(uniformArraySize) * 4);

            glGetUniformiv(program, location, results.data());

            value = std::vector<int>(
                results.begin(),
                results.end());

            break;
        }

        case GL_FLOAT:
        {
            if (uniformArraySize != 1)
            {
                ADACHI_CORE_WARN(
                    "Float-array uniform '{}' is not supported by UniformValue",
                    name);
                return;
            }

            GLfloat result = 0.0f;
            glGetUniformfv(program, location, &result);
            value = result;
            break;
        }

        case GL_FLOAT_VEC2:
        {
            if (uniformArraySize != 1)
            {
                ADACHI_CORE_WARN(
                    "vec2-array uniform '{}' is not supported by UniformValue",
                    name);
                return;
            }

            glm::vec2 result{0.0f};
            glGetUniformfv(
                program,
                location,
                glm::value_ptr(result));

            value = result;
            break;
        }

        case GL_FLOAT_VEC3:
        {
            if (uniformArraySize != 1)
            {
                ADACHI_CORE_WARN(
                    "vec3-array uniform '{}' is not supported by UniformValue",
                    name);
                return;
            }

            glm::vec3 result{0.0f};
            glGetUniformfv(
                program,
                location,
                glm::value_ptr(result));

            value = result;
            break;
        }

        case GL_FLOAT_VEC4:
        {
            if (uniformArraySize != 1)
            {
                ADACHI_CORE_WARN(
                    "vec4-array uniform '{}' is not supported by UniformValue",
                    name);
                return;
            }

            glm::vec4 result{0.0f};
            glGetUniformfv(
                program,
                location,
                glm::value_ptr(result));

            value = result;
            break;
        }

        case GL_FLOAT_MAT3:
        {
            if (uniformArraySize != 1)
            {
                ADACHI_CORE_WARN(
                    "mat3-array uniform '{}' is not supported by UniformValue",
                    name);
                return;
            }

            glm::mat3 result{0.0f};
            glGetUniformfv(
                program,
                location,
                glm::value_ptr(result));

            value = result;
            break;
        }

        case GL_FLOAT_MAT4:
        {
            if (uniformArraySize != 1)
            {
                ADACHI_CORE_WARN(
                    "mat4-array uniform '{}' is not supported by UniformValue",
                    name);
                return;
            }

            glm::mat4 result{0.0f};
            glGetUniformfv(
                program,
                location,
                glm::value_ptr(result));

            value = result;
            break;
        }

        default:
        {
            ADACHI_CORE_WARN(
                "Uniform '{}' has unsupported OpenGL type 0x{:X}",
                name,
                static_cast<unsigned int>(uniformType));
            return;
        }
    }

    PrintUniform("GPU", name, value);
}
}