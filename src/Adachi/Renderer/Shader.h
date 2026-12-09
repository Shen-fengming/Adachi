#pragma once

#include <glm/glm.hpp>

#include <memory>
#include <cstddef>

#include "UniformValue.h"
#include "Texture.h"
#include "UniformBuffer.h"
#include "RenderEnums.h"

namespace Adachi{

struct ShaderProgramSource
{
    const char* vertex = nullptr;
    const char* fragment = nullptr;
    const char* tessControl = nullptr;
    const char* tessEvaluation = nullptr;
};

// For Examination & Set
enum class UniformProcessResult {
	None,	// examination passed or set unchanged
	Set,
	NotFound,
	ArrayMismatch,
	CountMismatch,
	TypeMismatch
};

// For Examination & Set
struct UniformProcessOutcome {
	UniformProcessResult state = UniformProcessResult::None;
	std::string message;

	[[nodiscard]]
	explicit operator bool() const noexcept {
		return state == UniformProcessResult::None || state == UniformProcessResult::Set;
	}
};

enum class TextureProcessState
{
	Accept,
	UnSet,
	NotFound,
	CountMismatch,
	NullTexture,
	TargetMismatch
};
struct TextureProcessResult {
	TextureProcessState state;
	std::string message;

    [[nodiscard]]
	explicit operator bool() const noexcept {
		return state == TextureProcessState::Accept || state == TextureProcessState::UnSet;
	}
};

class Shader
{
public:
    virtual ~Shader() = default;

    virtual void Bind() const = 0;
    virtual void Unbind() const = 0;

    virtual bool ExamineUniformValue(const std::string& uniformName, const UniformValue& uniformValue) = 0;
    virtual bool ExamineTexture(const std::string& samplerName, const std::vector<std::shared_ptr<Texture>>& textures) = 0;
    virtual bool ExamineUniformBuffer(const std::string& uniformBlockName, const std::shared_ptr<UniformBuffer>& uniformBuffer) = 0;

    virtual bool SetTextureUnit(const std::string& samplerName, const std::vector<int32_t>& textureUnits) = 0;
    virtual bool SetUniformBufferBinding(const std::string& uniformBufferName, uint32_t bindingPoint) = 0;
    virtual bool SetUniformValue(const std::string& uniformName, const UniformValue& uniformValue) = 0;

    void ManuallySet(ColorComponentType type) {m_ColorComponentType = type;}
    void ManuallySet(DepthSetting setting) {m_DepthSetting = setting;}
	ColorComponentType GetColorComponentType() {return m_ColorComponentType;}
	DepthSetting GetDepthSetting() {return m_DepthSetting;}

    static std::shared_ptr<Shader> Create(const ShaderProgramSource& src);
protected:
    ColorComponentType m_ColorComponentType;
	DepthSetting m_DepthSetting;
};

}