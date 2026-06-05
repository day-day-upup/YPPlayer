#pragma once
#include <string_view>
namespace Render
{

class IShader
{
public:
    virtual ~IShader() = default;

    virtual IShader &Use() = 0; // 接口必须纯虚函数

    virtual void Compile(const std::string_view& vertexSource,
                         const std::string_view& fragmentSource,
                         const std::string_view& geometrySource = "") = 0;
    // utility functions
    //GPT 全部改为虚函数然后用string——View
    virtual void SetFloat(const std::string_view& name, float value, bool useShader = false) = 0;
    virtual void SetInteger(const std::string_view& name, int value, bool useShader = false) = 0;
    virtual void SetVector2f(const std::string_view& name, float x, float y, bool useShader = false) = 0;
    virtual void SetVector2f(const std::string_view& name, const glm::vec2 &value, bool useShader = false) = 0;
    virtual void SetVector3f(const std::string_view& name, float x, float y, float z, bool useShader = false) = 0;
    virtual void SetVector3f(const std::string_view& name, const glm::vec3 &value, bool useShader = false) = 0;
    virtual void SetVector4f(const std::string_view& name, float x, float y, float z, float w, bool useShader = false) = 0;
    virtual void SetVector4f(const std::string_view& name, const glm::vec4 &value, bool useShader = false) = 0;
    virtual void SetMatrix4(const std::string_view& name, const glm::mat4 &matrix, bool useShader = false) = 0;

protected:
    std::uint32_t id_ = 0;
};
}