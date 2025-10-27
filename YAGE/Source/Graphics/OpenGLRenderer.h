#pragma once
#include <vector>
#include <memory>
#include "glad/glad.h"
#include "Game/GameObject.h"
#include "Graphics/Shader.h"
#include "Graphics/Texture.h"

namespace YAGE::Graphics {
using std::shared_ptr;
using std::chrono::milliseconds;

class OpenGLRenderer
{
public:
    void init(GLADloadproc getProcAddressFunc);
    void resize(int width, int height);
    void release();  // 清理 OpenGL 资源
};

}  // namespace YAGE::Graphics
