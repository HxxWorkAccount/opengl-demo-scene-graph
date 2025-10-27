#pragma once
#include <QString>
#include "glad/glad.h"

namespace YAGE::Utils::GraphicsUtils {
using std::string;

bool CheckShaderCompileStatus(const string& name,GLuint shader, bool warn = true);
QString GetShaderCompileStatus(GLuint shader);

bool CheckProgramLinkStatus(GLuint program, bool warn = true);
QString GetProgramLinkStatus(GLuint program);

}  // namespace YAGE::Utils::GraphicsUtils
