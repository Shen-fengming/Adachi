#pragma once

#include <glm/glm.hpp>
#include <string>
#include <cstddef>
#include <filesystem>
#include <functional>

#include "Adachi/Renderer/Texture.h"

namespace Adachi{

struct ShaderKey {
    std::string VertexPath;
    std::string FragmentPath;
    std::string TesCPath;
    std::string TesEPath;

    static ShaderKey FromPaths(
        const std::filesystem::path& vertexPath,
        const std::filesystem::path& fragmentPath,
        const std::filesystem::path& tescPath,
        const std::filesystem::path& tesePath)
    {
        return {
            vertexPath.lexically_normal().generic_string(),
            fragmentPath.lexically_normal().generic_string(),
            tescPath.empty()? "":tesePath.lexically_normal().generic_string(),
            tesePath.empty()? "":tesePath.lexically_normal().generic_string(),
        };
    }

    bool operator==(const ShaderKey& other) const noexcept
    {
        return VertexPath == other.VertexPath &&
               FragmentPath == other.FragmentPath &&
               TesCPath == other.TesCPath &&
               TesEPath == other.TesEPath;
    }
};

struct ShaderKeyHash {
    std::size_t operator()(const ShaderKey& key) const noexcept
    {
        std::size_t result =
            std::hash<std::string>{}(key.VertexPath);

        const std::size_t fragmentHash =
            std::hash<std::string>{}(key.FragmentPath);

        result ^= fragmentHash +
                  static_cast<std::size_t>(0x9e3779b9U) +
                  (result << 6U) +
                  (result >> 2U);

        return result;
    }
};

struct TextureKey
{
    std::string texturePath;
    TextureSemantic semantic;
    TextureDesc desc;

    TextureKey(
        const std::string& path,
        TextureSemantic semantic,
        const TextureDesc& desc)
        : texturePath(path),
          semantic(semantic),
          desc(desc)
    {
    }

    bool operator==(const TextureKey& other) const
    {
        return texturePath == other.texturePath
            && semantic == other.semantic
            && desc.format == other.desc.format
            && desc.wrapS == other.desc.wrapS
            && desc.wrapT == other.desc.wrapT
            && desc.minFilter == other.desc.minFilter
            && desc.magFilter == other.desc.magFilter
            && desc.options == other.desc.options;
    }
};

struct TextureKeyHash
{
    std::size_t operator()(const TextureKey& key) const
    {
        std::size_t seed = 0;

        const auto combine = [&seed](const auto& value)
        {
            using ValueType = std::decay_t<decltype(value)>;

            seed ^= std::hash<ValueType>{}(value)
                + static_cast<std::size_t>(0x9e3779b9)
                + (seed << 6)
                + (seed >> 2);
        };

        combine(key.texturePath);
        combine(key.semantic);
        combine(key.desc.format);
        combine(key.desc.wrapS);
        combine(key.desc.wrapT);
        combine(key.desc.minFilter);
        combine(key.desc.magFilter);
        combine(key.desc.options);

        return seed;
    }
};

}