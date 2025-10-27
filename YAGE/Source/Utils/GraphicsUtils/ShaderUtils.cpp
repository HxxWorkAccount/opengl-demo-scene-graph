#include <string>
#include <QDebug>
#include "ShaderUtils.h"
#include "glad/glad.h"

namespace YAGE::Utils::GraphicsUtils {
using std::string;

bool CheckShaderCompileStatus(const string& name, GLuint shader, bool warn) {
    QString status = GetShaderCompileStatus(shader);
    if (!status.isEmpty() && warn) {
        qDebug() << "Shader" << name << "compile failed:\n  " << status;
    }
    return status.isEmpty();
}
QString GetShaderCompileStatus(GLuint shader) {
    int  success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        return QString(infoLog);
    } else {
        return "";
    }
}

bool CheckProgramLinkStatus(GLuint program, bool warn) {
    QString status = GetProgramLinkStatus(program);
    if (!status.isEmpty() && warn) {
        qDebug() << "Shader program compile failed:\n  " << status;
    }
    return status.isEmpty();
}
QString GetProgramLinkStatus(GLuint program) {
    int  success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        return QString(infoLog);
    } else {
        return "";
    }
}

}  // namespace YAGE::Utils::GraphicsUtils
