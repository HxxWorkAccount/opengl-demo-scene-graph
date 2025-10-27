#include "Shader.h"
#include <algorithm>
#include <iostream>
#include "Utils/GraphicsUtils/ShaderUtils.h"
#include "Utils/ResourceUtils.h"
#include <QDebug>

namespace YAGE::Graphics {

using namespace std;

/*====-------------- Shader --------------====*/

Shader::Shader(string name, const string& source, GLenum shaderType): m_name(std::move(name)), m_shaderId(0), m_shaderType(shaderType) {
    compile(source);
}

Shader::Shader(const string& path, GLenum shaderType, bool qrc):m_name(path), m_shaderId(0), m_shaderType(shaderType) {
    if (qrc) {
        QString qstr    = Utils::loadQrcText(QString::fromStdString(path));
        auto    content = qstr.toUtf8();
        compile(content.constData());
    } else {
        string source = loadFromFile(path);
        compile(source);
    }
}

Shader::Shader(Shader&& other) noexcept: m_shaderId(other.m_shaderId), m_shaderType(other.m_shaderType) {
    other.m_shaderId = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        release();
        m_shaderId       = other.m_shaderId;
        m_shaderType     = other.m_shaderType;
        other.m_shaderId = 0;
    }
    return *this;
}

Shader::~Shader() {
    release();
}

void Shader::compile(const string& source) {
    m_shaderId         = glCreateShader(m_shaderType);
    const char* srcPtr = source.c_str();
    glShaderSource(m_shaderId, 1, &srcPtr, nullptr);
    glCompileShader(m_shaderId);
    m_result = Utils::GraphicsUtils::CheckShaderCompileStatus(
        m_name, m_shaderId, true
    ); /* 因为该函数构造时会执行，所以就不令其抛出错误了 */
}

string Shader::loadFromFile(const string& filePath) {
    string   shaderCode;
    ifstream shaderFile;

    // 确保ifstream对象可以抛出异常
    shaderFile.exceptions(ifstream::failbit | ifstream::badbit);

    try {
        // 打开文件
        shaderFile.open(filePath);
        stringstream shaderStream;
        shaderStream << shaderFile.rdbuf();
        shaderFile.close();
        shaderCode = shaderStream.str();
    } catch (ifstream::failure& e) {
        throw runtime_error("Failed to read shader file: " + filePath + "\n" + e.what());
    }

    return shaderCode;
}

void Shader::release() {
    if (m_shaderId != 0) {
        glDeleteShader(m_shaderId); /* 即使删除 shader，已链接的 program 仍能使用 */
        m_shaderId = 0;
    }
}

/*====-------------- ShaderProgram --------------====*/

ShaderProgram::ShaderProgram(): m_programId(glCreateProgram()) { }

ShaderProgram::ShaderProgram(string name, const string& vertexSource, const string& fragmentSource): m_programId(glCreateProgram()) {
    Shader vertexShader(std::move(name), vertexSource, GL_VERTEX_SHADER);
    Shader fragmentShader(std::move(name), fragmentSource, GL_FRAGMENT_SHADER);
    attachShader(vertexShader.id());
    attachShader(fragmentShader.id());
    link();
}

ShaderProgram::ShaderProgram(const string& vertexPath, const string& fragmentPath, bool qrc)
    : m_programId(glCreateProgram()) {
    Shader vertexShader(vertexPath, GL_VERTEX_SHADER, qrc);
    Shader fragmentShader(fragmentPath, GL_FRAGMENT_SHADER, qrc);
    attachShader(vertexShader.id());
    attachShader(fragmentShader.id());
    link();
}
ShaderProgram::ShaderProgram(const Shader& vertexShader, const Shader& fragmentShader): m_programId(glCreateProgram()) {
    attachShader(vertexShader.id());
    attachShader(fragmentShader.id());
    link();
}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept
    : m_programId(other.m_programId), m_uniformLocationCache(std::move(other.m_uniformLocationCache)) {
    other.m_programId = 0;
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept {
    if (this != &other) {
        release();
        m_programId            = other.m_programId;
        m_uniformLocationCache = std::move(other.m_uniformLocationCache);
        other.m_programId      = 0;
    }
    return *this;
}

ShaderProgram::~ShaderProgram() {
    release();
}

void ShaderProgram::attachShader(GLuint shaderId) {
    glAttachShader(m_programId, shaderId);
}

bool ShaderProgram::link() {
    glLinkProgram(m_programId);
    m_result = Utils::GraphicsUtils::CheckProgramLinkStatus(m_programId, true);
    return m_result;
}

void ShaderProgram::use() {
    glUseProgram(m_programId);
    m_afterUsedEmitter.emit(*this);
}

GLint ShaderProgram::getUniformLocation(const string& name) const {
    // 先查找缓存
    auto it = m_uniformLocationCache.find(name);
    if (it != m_uniformLocationCache.end()) {
        return it->second;
    }

    // 缓存没有则查询 OpenGL
    GLint location = glGetUniformLocation(m_programId, name.c_str());

    // 存入缓存
    m_uniformLocationCache[name] = location;

    return location;
}

void ShaderProgram::release() {
    if (m_programId != 0) {
        glDeleteProgram(m_programId);
        m_programId = 0;
    }
    m_uniformLocationCache.clear();
}

}  // namespace YAGE::Graphics
