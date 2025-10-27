#include <QDebug>
#include <QFile>
#include "OpenGLRenderer.h"
#include "Utils/GraphicsUtils/ShaderUtils.h"
#include "Utils/GraphicsUtils/DebugUtils.h"
#include "Utils/ResourceUtils.h"
#include "stb_image.h"
#include <glad/glad.h>

namespace YAGE::Graphics {
using namespace std;

void OpenGLRenderer::init(GLADloadproc getProcAddressFunc) {
    if (!gladLoadGLLoader(getProcAddressFunc)) {
        qCritical("Failed to initialize GLAD!");
        return;
    }
    Utils::GraphicsUtils::PrintGLInfo();

    /* 做一些全局设置 */
    stbi_set_flip_vertically_on_load(true);  // 加载图片颠倒（默认 y 轴向下）
    glEnable(GL_MULTISAMPLE); // 启用 MSAA
    glDisable(GL_FRAMEBUFFER_SRGB); // 关闭 Gamma 校正（改在后处理里了）
}

void OpenGLRenderer::resize(int width, int height) {
    qDebug() << "Renderer resize" << width << height;
    glViewport(0, 0, width, height);
}

void OpenGLRenderer::release() { }

}  // namespace YAGE::Graphics
