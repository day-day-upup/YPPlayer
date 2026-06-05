#pragma once

#include <string_view>
class IShader;
namespace Render {  
class IReder
{
public:

    virtual ~IReder() = default;

    void DrawSprite(Texture2D& texture, glm::vec2 position, glm::vec2 size = glm::vec2(10.0f, 10.0f), float rotate = 0.0f, glm::vec3 color = glm::vec3(1.0f));

};
}

