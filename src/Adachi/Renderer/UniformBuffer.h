#pragma once

#include <cstdint>
#include <initializer_list>
#include <memory>
#include <string>

#include "UniformValue.h"

namespace Adachi{


class UniformBuffer
{
public:
    UniformBuffer(const std::string& name, uint32_t bindingPoint)
        : m_Name(name),
          m_BindingPoint(bindingPoint)
    {
    }
    virtual ~UniformBuffer() = default;

    virtual void Bind() const = 0;
    virtual void UnBind() const = 0;

    uint32_t GetSize() const {return m_Size;}
    int32_t GetBindingPoint() const {return m_BindingPoint;}

    // Parameter-accepted:
    //  represents whether the provided name & uniformElement is legal
    // Return: bool
    //  represents whether the target storage is modified
    virtual bool SetAndUploadValue(const std::string name, const UniformElement& uniform, bool& accepted) = 0;

    static std::shared_ptr<UniformBuffer> Create(const std::string& name, uint32_t bindingPoint, std::initializer_list<UniformElementWithName> elements);
protected:
    std::string m_Name;

    uint32_t m_BindingPoint;
    uint32_t m_Size;
};
}