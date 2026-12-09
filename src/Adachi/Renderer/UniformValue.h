#pragma once

#include <cstdint>
#include <glm/glm.hpp>

#include <concepts>
#include <iomanip>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <variant>
#include <vector>

#include "Adachi/Diagnostics/Debug.h"
#include "Adachi/Diagnostics/Log.h"
#include "glm/ext/matrix_float3x3.hpp"
#include "glm/ext/matrix_float4x4.hpp"

namespace Adachi {

using UniformValue = std::variant<
    bool,
    std::vector<bool>,
    int,
    std::vector<int>,
    float,
    std::vector<float>,
    glm::vec2,
    std::vector<glm::vec2>,
    glm::vec3,
    std::vector<glm::vec3>,
    glm::vec4,
    std::vector<glm::vec4>,
    glm::mat3,
    std::vector<glm::mat3>,
    glm::mat4,
    std::vector<glm::mat4>
>;

enum class UniformValueEnum
{
    Unknown,
    Bool,   BoolArray,
    Int,    IntArray,
    Float,  FloatArray, Float2, Float2Array, Float3, Float3Array, Float4, Float4Array,
    Mat3,   Mat3Array,  Mat4,   Mat4Array
};

constexpr std::string_view ToString(UniformValueEnum value) noexcept
{
    switch (value)
    {
        case UniformValueEnum::Bool:        return "Bool";
        case UniformValueEnum::BoolArray:   return "BoolArray";
        case UniformValueEnum::Int:         return "Int";
        case UniformValueEnum::IntArray:    return "IntArray";
        case UniformValueEnum::Float:       return "Float";
        case UniformValueEnum::FloatArray:  return "FloatArray";
        case UniformValueEnum::Float2:      return "Float2";
        case UniformValueEnum::Float2Array: return "Float2Array";
        case UniformValueEnum::Float3:      return "Float3";
        case UniformValueEnum::Float3Array: return "Float3Array";
        case UniformValueEnum::Float4:      return "Float4";
        case UniformValueEnum::Float4Array: return "Float4Array";
        case UniformValueEnum::Mat3:        return "Mat3";
        case UniformValueEnum::Mat3Array:   return "Mat3Array";
        case UniformValueEnum::Mat4:        return "Mat4";
        case UniformValueEnum::Mat4Array:   return "Mat4Array";

        default:
            return "Unknown";
    }
}

inline UniformValue CreateDefault(UniformValueEnum type, uint32_t size)
{
    switch (type)
    {
        case UniformValueEnum::Bool:
            return UniformValue(std::in_place_type<bool>, false);

        case UniformValueEnum::BoolArray:
            return UniformValue(std::in_place_type<std::vector<bool>>, size, false);

        case UniformValueEnum::Int:
            return UniformValue(std::in_place_type<int>, 0);

        case UniformValueEnum::IntArray:
            return UniformValue(std::in_place_type<std::vector<int>>, size, 0);

        case UniformValueEnum::Float:
            return UniformValue(std::in_place_type<float>, 0.0f);

        case UniformValueEnum::FloatArray:
            return UniformValue(std::in_place_type<std::vector<float>>, size, 0.0f);

        case UniformValueEnum::Float2:
            return UniformValue(std::in_place_type<glm::vec2>, 0.0f);

        case UniformValueEnum::Float2Array:
            return UniformValue(std::in_place_type<std::vector<glm::vec2>>, size, glm::vec2(0.0f));

        case UniformValueEnum::Float3:
            return UniformValue(std::in_place_type<glm::vec3>, 0.0f);

        case UniformValueEnum::Float3Array:
            return UniformValue(std::in_place_type<std::vector<glm::vec3>>, size, glm::vec3(0.0f));

        case UniformValueEnum::Float4:
            return UniformValue(std::in_place_type<glm::vec4>, 0.0f);

        case UniformValueEnum::Float4Array:
            return UniformValue(std::in_place_type<std::vector<glm::vec4>>, size, glm::vec4(0.0f));

        case UniformValueEnum::Mat3:
            return UniformValue(std::in_place_type<glm::mat3>, 1.0f);

        case UniformValueEnum::Mat3Array:
            return UniformValue(std::in_place_type<std::vector<glm::mat3>>, size, glm::mat3(0.0f));

        case UniformValueEnum::Mat4:
            return UniformValue(std::in_place_type<glm::mat4>, 1.0f);

        case UniformValueEnum::Mat4Array:
            return UniformValue(std::in_place_type<std::vector<glm::mat4>>, size, glm::mat4(0.0f));

        default:
            ADACHI_CORE_ERROR_AT("Unknown type, make int 0 instead.")
            return UniformValue(std::in_place_type<int>, 0);
    }
}

constexpr UniformValueEnum GetType(const UniformValue& value)
{
    return std::visit([](const auto& value) -> UniformValueEnum
    {
        using T = std::decay_t<decltype(value)>;

        if constexpr (std::is_same_v<T, bool>)
            return UniformValueEnum::Bool;
        else if constexpr (std::is_same_v<T, std::vector<bool>>)
            return UniformValueEnum::BoolArray;
        else if constexpr (std::is_same_v<T, int>)
            return UniformValueEnum::Int;
        else if constexpr (std::is_same_v<T, std::vector<int>>)
            return UniformValueEnum::IntArray;
        else if constexpr (std::is_same_v<T, float>)
            return UniformValueEnum::Float;
        else if constexpr (std::is_same_v<T, std::vector<float>>)
            return UniformValueEnum::FloatArray;
        else if constexpr (std::is_same_v<T, glm::vec2>)
            return UniformValueEnum::Float2;
        else if constexpr (std::is_same_v<T, std::vector<glm::vec2>>)
            return UniformValueEnum::Float2Array;
        else if constexpr (std::is_same_v<T, glm::vec3>)
            return UniformValueEnum::Float3;
        else if constexpr (std::is_same_v<T, std::vector<glm::vec3>>)
            return UniformValueEnum::Float3Array;
        else if constexpr (std::is_same_v<T, glm::vec4>)
            return UniformValueEnum::Float4;
        else if constexpr (std::is_same_v<T, std::vector<glm::vec4>>)
            return UniformValueEnum::Float4Array;
        else if constexpr (std::is_same_v<T, glm::mat3>)
            return UniformValueEnum::Mat3;
        else if constexpr (std::is_same_v<T, std::vector<glm::mat3>>)
            return UniformValueEnum::Mat3Array;
        else if constexpr (std::is_same_v<T, glm::mat4>)
            return UniformValueEnum::Mat4;
        else if constexpr (std::is_same_v<T, std::vector<glm::mat4>>)
            return UniformValueEnum::Mat4Array;
        else
            return UniformValueEnum::Unknown;
    }, value);
}

// Check whether T is an exact alternative of a variant.
template<typename T, typename Variant>
struct IsVariantAlternative;

template<typename T, typename... Alternatives>
struct IsVariantAlternative<T, std::variant<Alternatives...>>
    : std::bool_constant<(std::is_same_v<T, Alternatives> || ...)>
{
};

template<typename T>
concept UniformValueType = IsVariantAlternative<std::remove_cvref_t<T>,UniformValue>::value;

// Scalar formatting.
inline std::string FormatUniformValue(int value)
{
    return std::to_string(value);
}

inline std::string FormatUniformValue(float value)
{
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(4) << value;
    return stream.str();
}

// GLM vector formatting.
template<glm::length_t Length, typename T, glm::qualifier Q>
std::string FormatUniformValue(
    const glm::vec<Length, T, Q>& value)
{
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(4);
    stream << "[ ";

    for (glm::length_t i = 0; i < Length; ++i)
    {
        if (i != 0)
            stream << ", ";

        stream << value[i];
    }

    stream << " ]";
    return stream.str();
}

// GLM matrix formatting, displayed row by row.
template<
    glm::length_t Columns,
    glm::length_t Rows,
    typename T,
    glm::qualifier Q>
std::string FormatMatrix(
    const glm::mat<Columns, Rows, T, Q>& matrix)
{
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(4);
    stream << "[\n";

    for (glm::length_t row = 0; row < Rows; ++row)
    {
        stream << "  [ ";

        for (glm::length_t column = 0; column < Columns; ++column)
        {
            if (column != 0)
                stream << ", ";

            stream << std::setw(10) << matrix[column][row];
        }

        stream << " ]";

        if (row + 1 < Rows)
            stream << ',';

        stream << '\n';
    }

    stream << ']';
    return stream.str();
}

template<
    glm::length_t Columns,
    glm::length_t Rows,
    typename T,
    glm::qualifier Q>
std::string FormatUniformValue(
    const glm::mat<Columns, Rows, T, Q>& matrix)
{
    return FormatMatrix(matrix);
}

// Array formatting, including arrays of matrices.
template<typename T, typename Allocator>
std::string FormatUniformValue(
    const std::vector<T, Allocator>& values)
{
    if (values.empty())
        return "[]";

    std::ostringstream stream;
    stream << "[\n";

    for (std::size_t i = 0; i < values.size(); ++i)
    {
        const std::string formatted = FormatUniformValue(values[i]);

        // Indent every line, including multiline matrix values.
        std::istringstream lines(formatted);
        std::string line;
        bool firstLine = true;

        while (std::getline(lines, line))
        {
            if (!firstLine)
                stream << '\n';

            stream << "  " << line;
            firstLine = false;
        }

        if (i + 1 < values.size())
            stream << ',';

        stream << '\n';
    }

    stream << ']';
    return stream.str();
}

inline std::string UniformValueToString(const UniformValue& uniformValue)
{
    return std::visit(
        [](const auto& value) -> std::string
        {
            return FormatUniformValue(value);
        },
        uniformValue);
}

inline void PrintUniform(
    std::string_view label,
    std::string_view name,
    const UniformValue& uniformValue)
{
    const std::string formattedValue = std::visit(
        [](const auto& value) -> std::string
        {
            return FormatUniformValue(value);
        },
        uniformValue);

    ADACHI_CORE_INFO(
        "{} Uniform '{}' [variant index={}]:\n{}",
        label,
        name,
        uniformValue.index(),
        formattedValue);
}

template<typename T>
struct IsStdVector : std::false_type {};

template<typename T, typename Allocator>
struct IsStdVector<std::vector<T, Allocator>> : std::true_type {};

struct UniformElement
{
    UniformValueEnum Type;
    UniformValue Value;
    uint32_t ElementCount;
    
    UniformElement(const UniformValue& value):
        Type(GetType(value)),
        Value(value),
        ElementCount(Count(Value))
    {}
    UniformElement(UniformValueEnum type, uint32_t size):
        Type(type),
        Value(CreateDefault(type, size)),
        ElementCount(Count(Value))
    {}
    UniformElement(UniformValueEnum type, const UniformValue& value):
        Type(type),
        Value(value),
        ElementCount(Count(Value))
    {
        if(GetType(value)!=type)
        {
            ADACHI_CORE_ERROR("Error creating uniformelement: uniform type {}, uniform value {}",
                ToString(type),
                UniformValueToString(value)
            );
        }
    }

    static uint32_t Count(const UniformValue& value)
    {
        auto count = std::visit([](const auto& value) -> uint32_t
            {
                using T = std::decay_t<decltype(value)>;

                if constexpr (IsStdVector<T>::value)
                    return static_cast<uint32_t>(value.size());
                else
                    return 1;
            },
            value
        );

        return count;
    }

    

    // IsSameType
};

struct UniformElementWithName
{
    std::string name;
    UniformElement uniform;
};
} // namespace Adachi