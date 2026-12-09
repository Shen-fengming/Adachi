#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <glm/glm.hpp>
#include <unordered_map>
#include <utility>
#include <vector>
#include <glm/gtc/type_ptr.hpp>

#include "Adachi/Renderer/Shader.h"
#include "Adachi/Renderer/UniformValue.h"
#include "OpenGLTexture.h"
#include "Platform/OpenGL/OpenGLUniformbuffer.h"

namespace Adachi{

class OpenGLRenderer;

class OpenGLShader: public Shader{
public:
	OpenGLShader(const ShaderProgramSource& source);
    ~OpenGLShader();

    void Bind() const override;
	void Unbind() const override;

	const GLuint GetID() const{return m_RendererID;}

	bool ExamineUniformValue(const std::string& uniformName, const UniformValue& uniformValue) override;
	bool ExamineTexture(const std::string& samplerName, const std::vector<std::shared_ptr<Texture>>& textures) override;
	bool ExamineUniformBuffer(const std::string& uniformBlockName, const std::shared_ptr<UniformBuffer>& uniformBuffer) override;

	// Setting expect the input is good
	bool SetUniformValue(const std::string& uniformName, const UniformValue& uniformValue) override;
	bool SetTextureUnit(const std::string& samplerName, const std::vector<int32_t>& textureUnits) override;
	bool SetUniformBufferBinding(const std::string& uniformBufferName, uint32_t bindingPoint) override;

	static void PrintCurrentShader();
	static void PrintUniformBlocks(GLint program);
	static void PrintShaderUniform(GLuint program, const char* name);

	static std::string UniformTypeName(GLenum type);
	static std::optional<GLenum> GetSamplerTextureTarget(GLenum type)
	{
		switch (type)
		{
			case GL_SAMPLER_1D:
			case GL_SAMPLER_1D_SHADOW:
			case GL_INT_SAMPLER_1D:
			case GL_UNSIGNED_INT_SAMPLER_1D:
				return GL_TEXTURE_1D;

			case GL_SAMPLER_2D:
			case GL_SAMPLER_2D_SHADOW:
			case GL_INT_SAMPLER_2D:
			case GL_UNSIGNED_INT_SAMPLER_2D:
				return GL_TEXTURE_2D;

			case GL_SAMPLER_3D:
			case GL_INT_SAMPLER_3D:
			case GL_UNSIGNED_INT_SAMPLER_3D:
				return GL_TEXTURE_3D;

			case GL_SAMPLER_CUBE:
			case GL_SAMPLER_CUBE_SHADOW:
			case GL_INT_SAMPLER_CUBE:
			case GL_UNSIGNED_INT_SAMPLER_CUBE:
				return GL_TEXTURE_CUBE_MAP;

			case GL_SAMPLER_1D_ARRAY:
			case GL_SAMPLER_1D_ARRAY_SHADOW:
			case GL_INT_SAMPLER_1D_ARRAY:
			case GL_UNSIGNED_INT_SAMPLER_1D_ARRAY:
				return GL_TEXTURE_1D_ARRAY;

			case GL_SAMPLER_2D_ARRAY:
			case GL_SAMPLER_2D_ARRAY_SHADOW:
			case GL_INT_SAMPLER_2D_ARRAY:
			case GL_UNSIGNED_INT_SAMPLER_2D_ARRAY:
				return GL_TEXTURE_2D_ARRAY;

			case GL_SAMPLER_CUBE_MAP_ARRAY:
			case GL_SAMPLER_CUBE_MAP_ARRAY_SHADOW:
			case GL_INT_SAMPLER_CUBE_MAP_ARRAY:
			case GL_UNSIGNED_INT_SAMPLER_CUBE_MAP_ARRAY:
				return GL_TEXTURE_CUBE_MAP_ARRAY;

			case GL_SAMPLER_2D_MULTISAMPLE:
			case GL_INT_SAMPLER_2D_MULTISAMPLE:
			case GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE:
				return GL_TEXTURE_2D_MULTISAMPLE;

			case GL_SAMPLER_2D_MULTISAMPLE_ARRAY:
			case GL_INT_SAMPLER_2D_MULTISAMPLE_ARRAY:
			case GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE_ARRAY:
				return GL_TEXTURE_2D_MULTISAMPLE_ARRAY;

			case GL_SAMPLER_2D_RECT:
			case GL_SAMPLER_2D_RECT_SHADOW:
			case GL_INT_SAMPLER_2D_RECT:
			case GL_UNSIGNED_INT_SAMPLER_2D_RECT:
				return GL_TEXTURE_RECTANGLE;

			case GL_SAMPLER_BUFFER:
			case GL_INT_SAMPLER_BUFFER:
			case GL_UNSIGNED_INT_SAMPLER_BUFFER:
				return GL_TEXTURE_BUFFER;

			default:
				return std::nullopt;
		}
	}
	static std::string GLenumToString(GLenum type)
	{
		switch (type) {
			case GL_FLOAT:      return "float";
			case GL_FLOAT_VEC2: return "vec2";
			case GL_FLOAT_VEC3: return "vec3";
			case GL_FLOAT_VEC4: return "vec4";

			case GL_DOUBLE:      return "double";
			case GL_DOUBLE_VEC2: return "dvec2";
			case GL_DOUBLE_VEC3: return "dvec3";
			case GL_DOUBLE_VEC4: return "dvec4";

			case GL_INT:      return "int";
			case GL_INT_VEC2: return "ivec2";
			case GL_INT_VEC3: return "ivec3";
			case GL_INT_VEC4: return "ivec4";

			case GL_UNSIGNED_INT:      return "uint";
			case GL_UNSIGNED_INT_VEC2: return "uvec2";
			case GL_UNSIGNED_INT_VEC3: return "uvec3";
			case GL_UNSIGNED_INT_VEC4: return "uvec4";

			case GL_BOOL:      return "bool";
			case GL_BOOL_VEC2: return "bvec2";
			case GL_BOOL_VEC3: return "bvec3";
			case GL_BOOL_VEC4: return "bvec4";

			case GL_FLOAT_MAT2:   return "mat2";
			case GL_FLOAT_MAT3:   return "mat3";
			case GL_FLOAT_MAT4:   return "mat4";
			case GL_FLOAT_MAT2x3: return "mat2x3";
			case GL_FLOAT_MAT2x4: return "mat2x4";
			case GL_FLOAT_MAT3x2: return "mat3x2";
			case GL_FLOAT_MAT3x4: return "mat3x4";
			case GL_FLOAT_MAT4x2: return "mat4x2";
			case GL_FLOAT_MAT4x3: return "mat4x3";

			case GL_DOUBLE_MAT2:   return "dmat2";
			case GL_DOUBLE_MAT3:   return "dmat3";
			case GL_DOUBLE_MAT4:   return "dmat4";
			case GL_DOUBLE_MAT2x3: return "dmat2x3";
			case GL_DOUBLE_MAT2x4: return "dmat2x4";
			case GL_DOUBLE_MAT3x2: return "dmat3x2";
			case GL_DOUBLE_MAT3x4: return "dmat3x4";
			case GL_DOUBLE_MAT4x2: return "dmat4x2";
			case GL_DOUBLE_MAT4x3: return "dmat4x3";

			case GL_SAMPLER_1D:                   return "sampler1D";
			case GL_SAMPLER_2D:                   return "sampler2D";
			case GL_SAMPLER_3D:                   return "sampler3D";
			case GL_SAMPLER_CUBE:                 return "samplerCube";
			case GL_SAMPLER_1D_SHADOW:            return "sampler1DShadow";
			case GL_SAMPLER_2D_SHADOW:            return "sampler2DShadow";
			case GL_SAMPLER_CUBE_SHADOW:          return "samplerCubeShadow";
			case GL_SAMPLER_1D_ARRAY:             return "sampler1DArray";
			case GL_SAMPLER_2D_ARRAY:             return "sampler2DArray";
			case GL_SAMPLER_1D_ARRAY_SHADOW:      return "sampler1DArrayShadow";
			case GL_SAMPLER_2D_ARRAY_SHADOW:      return "sampler2DArrayShadow";
			case GL_SAMPLER_2D_MULTISAMPLE:       return "sampler2DMS";
			case GL_SAMPLER_2D_MULTISAMPLE_ARRAY: return "sampler2DMSArray";
			case GL_SAMPLER_BUFFER:              return "samplerBuffer";
			case GL_SAMPLER_2D_RECT:             return "sampler2DRect";
			case GL_SAMPLER_2D_RECT_SHADOW:      return "sampler2DRectShadow";
			case GL_SAMPLER_CUBE_MAP_ARRAY:        return "samplerCubeArray";
			case GL_SAMPLER_CUBE_MAP_ARRAY_SHADOW: return "samplerCubeArrayShadow";

			case GL_INT_SAMPLER_1D:                   return "isampler1D";
			case GL_INT_SAMPLER_2D:                   return "isampler2D";
			case GL_INT_SAMPLER_3D:                   return "isampler3D";
			case GL_INT_SAMPLER_CUBE:                 return "isamplerCube";
			case GL_INT_SAMPLER_1D_ARRAY:             return "isampler1DArray";
			case GL_INT_SAMPLER_2D_ARRAY:             return "isampler2DArray";
			case GL_INT_SAMPLER_2D_MULTISAMPLE:       return "isampler2DMS";
			case GL_INT_SAMPLER_2D_MULTISAMPLE_ARRAY: return "isampler2DMSArray";
			case GL_INT_SAMPLER_BUFFER:              return "isamplerBuffer";
			case GL_INT_SAMPLER_2D_RECT:             return "isampler2DRect";
			case GL_INT_SAMPLER_CUBE_MAP_ARRAY:      return "isamplerCubeArray";

			case GL_UNSIGNED_INT_SAMPLER_1D:                   return "usampler1D";
			case GL_UNSIGNED_INT_SAMPLER_2D:                   return "usampler2D";
			case GL_UNSIGNED_INT_SAMPLER_3D:                   return "usampler3D";
			case GL_UNSIGNED_INT_SAMPLER_CUBE:                 return "usamplerCube";
			case GL_UNSIGNED_INT_SAMPLER_1D_ARRAY:             return "usampler1DArray";
			case GL_UNSIGNED_INT_SAMPLER_2D_ARRAY:             return "usampler2DArray";
			case GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE:       return "usampler2DMS";
			case GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE_ARRAY: return "usampler2DMSArray";
			case GL_UNSIGNED_INT_SAMPLER_BUFFER:              return "usamplerBuffer";
			case GL_UNSIGNED_INT_SAMPLER_2D_RECT:             return "usampler2DRect";
			case GL_UNSIGNED_INT_SAMPLER_CUBE_MAP_ARRAY:      return "usamplerCubeArray";

			default:
				return "Unknown GLenum (" +
					std::to_string(static_cast<unsigned int>(type)) + ")";
		}
	}

	static UniformValueEnum ToUniformValueEnum(GLenum type, GLint arrayStride)
	{
		const bool isArray = arrayStride != 0;

		switch (type)
		{
			case GL_BOOL:
				return isArray ? UniformValueEnum::BoolArray : UniformValueEnum::Bool;

			case GL_INT:
				return isArray ? UniformValueEnum::IntArray : UniformValueEnum::Int;

			case GL_FLOAT:
				return isArray ? UniformValueEnum::FloatArray : UniformValueEnum::Float;

			case GL_FLOAT_VEC2:
				return isArray ? UniformValueEnum::Float2Array : UniformValueEnum::Float2;

			case GL_FLOAT_VEC3:
				return isArray ? UniformValueEnum::Float3Array : UniformValueEnum::Float3;

			case GL_FLOAT_VEC4:
				return isArray ? UniformValueEnum::Float4Array : UniformValueEnum::Float4;

			case GL_FLOAT_MAT3:
				return isArray ? UniformValueEnum::Mat3Array : UniformValueEnum::Mat3;

			case GL_FLOAT_MAT4:
				return isArray ? UniformValueEnum::Mat4Array : UniformValueEnum::Mat4;

			default:
				ADACHI_CORE_ERROR("type {} is not in UniformValueEnum", GLenumToString(type));
				return UniformValueEnum::Unknown;
		}
	}
	// Compatibility
	
private:
	// Construction
    void CompileShader(const char* vertexShaderCode, const char* fragmentShaderCode);
	void CompileShader(const char* vertexShaderCode, const char* fragmentShaderCode, const char* tesControlShaderCode, const char* tesEvaluationShaderCode);
	void Reflect();

	friend OpenGLRenderer;

	#pragma region Shader Uniform Setup Method
	template<class T>
	struct UniformTraits
	{
		using Element = T;
		static constexpr bool isArray = false;
		static size_t count(const T&){return 1;}
	};

	template<class T, class Allocator>
	struct UniformTraits<std::vector<T, Allocator>>
	{
		using Element = T;
		static constexpr bool isArray = true;
		static size_t count(const std::vector<T, Allocator>& v){return v.size();}
	};

	// Maps a supported C++ element type to its GLSL type and upload function.
	//
	// count is the number of uniform elements:
	//   1 for a single value; N for an array of N values.
	//
	// data must point to tightly packed scalar components.
	// For a single GLM value, use glm::value_ptr(value).
	// For arrays of GLM values, ensure there is no padding between elements.
	//
	// The target shader program must be current when upload() is called.
	// Unsupported C++ types have no specialization and fail to compile.
	template<class T>
	struct UniformValueTraits;

	template<>
	struct UniformValueTraits<int>
	{
		static constexpr GLenum type = GL_INT;

		static void upload(GLint location, GLsizei count, const GLint* data)
		{
			glUniform1iv(location, count, data);
		}
	};

	template<>
	struct UniformValueTraits<bool>
	{
		static constexpr GLenum type = GL_BOOL;

		static void upload(GLint location, GLsizei count, const bool* data)
		{
			std::vector<GLint> converted(static_cast<std::size_t>(count));

			for (GLsizei i = 0; i < count; ++i)
				converted[i] = data[i] ? 1 : 0;

			glUniform1iv(location, count, converted.data());
		}

		static void upload(GLint location, const std::vector<bool>& values)
		{
			std::vector<GLint> converted(values.size());

			for (std::size_t i = 0; i < values.size(); ++i)
				converted[i] = values[i] ? 1 : 0;

			glUniform1iv(
				location,
				static_cast<GLsizei>(converted.size()),
				converted.data());
		}
	};

	template<>
	struct UniformValueTraits<float>
	{
		static constexpr GLenum type = GL_FLOAT;

		static void upload(GLint location, GLsizei count, const GLfloat* data)
		{
			glUniform1fv(location, count, data);
		}
	};

	template<>
	struct UniformValueTraits<glm::vec2>
	{
		static constexpr GLenum type = GL_FLOAT_VEC2;

		static void upload(GLint location, GLsizei count, const GLfloat* data)
		{
			glUniform2fv(location, count, data);
		}
	};

	template<>
	struct UniformValueTraits<glm::vec3>
	{
		static constexpr GLenum type = GL_FLOAT_VEC3;

		static void upload(GLint location, GLsizei count, const GLfloat* data)
		{
			glUniform3fv(location, count, data);
		}
	};

	template<>
	struct UniformValueTraits<glm::vec4>
	{
		static constexpr GLenum type = GL_FLOAT_VEC4;

		static void upload(GLint location, GLsizei count, const GLfloat* data)
		{
			glUniform4fv(location, count, data);
		}
	};

	template<>
	struct UniformValueTraits<glm::mat3>
	{
		static constexpr GLenum type = GL_FLOAT_MAT3;

		static void upload(GLint location, GLsizei count, const GLfloat* data)
		{
			// GL_FALSE: supplied matrix components are in column-major order.
			glUniformMatrix3fv(location, count, GL_FALSE, data);
		}
	};

	template<>
	struct UniformValueTraits<glm::mat4>
	{
		static constexpr GLenum type = GL_FLOAT_MAT4;

		static void upload(GLint location, GLsizei count, const GLfloat* data)
		{
			glUniformMatrix4fv(location, count, GL_FALSE, data);
		}
	};
	#pragma endregion
private:
    uint32_t m_RendererID;

	#pragma region shader uniform storage
	struct UniformInfo 
	{
		GLint location;

		UniformElement requirement;

		std::optional<UniformValue> storage;
	};
	std::unordered_map<std::string, UniformInfo> m_ShaderUniforms;
	#pragma endregion

	#pragma region Shader Texture Unit storage
	struct SamplerInfo 
	{
		GLint location; 	// location of the sampler unifom

		// Storage
		GLenum type;		// original sampler type
		GLint activeArraySize;
		GLenum textureTarget;// compatiable  type
		
		std::optional<std::vector<GLint>> storage;	// texture units
	};
	std::unordered_map<std::string, SamplerInfo> m_ShaderSamplers;
	#pragma endregion

	#pragma  region uniform buffer storage
	struct UniformBufferInfo
	{
		// location
		GLuint blockIndex = 0;	

		// requirements
		GLint byteSize = 0;
		GLint memberCount = 0;
		std::map<uint32_t, std::string> indices;
    	std::unordered_map<std::string, OpenGLUniformBufferElement> elements;

		// storage
		GLuint bindingPoint = 0;

		void GenerateIndices()
		{
			std::vector<std::pair<uint32_t, std::string>> sorted;
			sorted.reserve(elements.size());

			for (const auto& [name, element] : elements)
				sorted.emplace_back(element.Offset, name);

			// Sort by offset, then name for deterministic ordering.
			std::sort(sorted.begin(), sorted.end());

			indices.clear();

			uint32_t index = 0;
			for (auto& [offset, name] : sorted)
				indices.emplace(index++, std::move(name));
		}
	};
	std::unordered_map<std::string, UniformBufferInfo> m_UniformBuffers;
	#pragma endregion
};
}