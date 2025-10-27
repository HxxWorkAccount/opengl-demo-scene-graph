#include "DebugUtils.h"
#include <QDebug>

namespace YAGE::Utils::GraphicsUtils {

void PrintGLInfo() {
    int n;
    qDebug() << "OpenGL Version:" << reinterpret_cast<const char*>(glGetString(GL_VERSION));
    qDebug() << "GLSL Version:" << reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION));

    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &n);
    qDebug() << "- max vertex attributes:" << n;
    glGetIntegerv(GL_MAX_VERTEX_UNIFORM_COMPONENTS, &n);  // 顶点着色器 Uniform 分量（float/int/bool）总数
    qDebug() << "- max vertex uniform components:" << n;
    glGetIntegerv(GL_MAX_FRAGMENT_UNIFORM_COMPONENTS, &n);  // 片段着色器 Uniform 分量总数
    qDebug() << "- max fragment uniform components:" << n;
    glGetIntegerv(GL_MAX_GEOMETRY_UNIFORM_COMPONENTS, &n);  // 几何着色器 Uniform 分量总数（OpenGL 3.2+）
    qDebug() << "- max geometry uniform components:" << n;
    glGetIntegerv(GL_MAX_UNIFORM_BLOCK_SIZE, &n);  // 单个 UBO 的最大大小（字节）
    qDebug() << "- max uniform block size:" << n;
    glGetIntegerv(GL_MAX_COMBINED_UNIFORM_BLOCKS, &n);  // 所有着色器阶段共用的 UBO 绑定点数
    qDebug() << "- max combined uniform blocks:" << n;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER, &n);
    qDebug() << "- draw framebuffer:" << n;
    glGetIntegerv(GL_READ_FRAMEBUFFER, &n);
    qDebug() << "- read framebuffer:" << n;
    qDebug() << "";
}

}  // namespace YAGE::Utils::GraphicsUtils
