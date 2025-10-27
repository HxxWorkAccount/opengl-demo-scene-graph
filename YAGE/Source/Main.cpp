#include "glm/glm.hpp"
#include <QColorSpace>
#include <QApplication>
#include <QOpenGLWidget>
#include <QSurfaceFormat>
#include <QDebug>

#include "UI/MainDialog.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    /* 设置 OpenGL 版本 */
    QSurfaceFormat fmt;
    fmt.setVersion(4, 1);  // 设置 OpenGL 版本为 4.1，但实际是模拟 OpenGL ES 3.1 使用
    fmt.setSamples(4);     // 4x MSAA
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    fmt.setStencilBufferSize(8); // 8 位模板缓冲
    fmt.setColorSpace(QColorSpace::SRgb); // 启用 sRGB 色彩空间
    QSurfaceFormat::setDefaultFormat(fmt);

    YAGE::UI::MainDialog widget;
    widget.setWindowTitle("YAGE");
    widget.show();
    return app.exec();
}
