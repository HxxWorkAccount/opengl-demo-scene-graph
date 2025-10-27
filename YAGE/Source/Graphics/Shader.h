#pragma once
#include "glad/glad.h"
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <type_traits>
#include "Utils/EventEmitter.h"

namespace YAGE::Graphics {

using std::string;

class Shader
{
private:
    string m_name = ""; // 调试用途，通常是 shader 文件名
    bool   m_result = false;
    GLuint m_shaderId;
    GLenum m_shaderType; /* 可以考虑转为模板，但暂时懒得弄了 */

public:
    Shader(string name, const string& source, GLenum shaderType);
    Shader(const string& path, GLenum shaderType, bool qrc);
    Shader(const Shader&)            = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;
    ~Shader();

    GLuint id() const {
        return m_shaderId;
    }
    GLenum type() const {
        return m_shaderType;
    }
    bool result() const {
        return m_result;
    }

private:
    void   compile(const string& source);
    string loadFromFile(const string& filePath);
    void   release();
};

class ShaderProgram
{
    using AfterUsedEmitter = Utils::EventEmitter<const ShaderProgram&>;

public:
    using AfterUsedCallback = AfterUsedEmitter::CallbackType;

private:
    bool   m_result = false;
    GLuint m_programId;
    // 缓存 uniform 位置以避免重复查询
    mutable std::unordered_map<string, GLint> m_uniformLocationCache;
    AfterUsedEmitter m_afterUsedEmitter;

public:
    ShaderProgram();  // 可以创建空程序

    ShaderProgram(string name, const string& vertexSource, const string& fragmentSource);
    ShaderProgram(const string& vertexPath, const string& fragmentPath, bool qrc);
    ShaderProgram(const Shader& vertexShader, const Shader& fragmentShader);
    ShaderProgram(const ShaderProgram&)            = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;
    ShaderProgram(ShaderProgram&& other) noexcept;
    ShaderProgram& operator=(ShaderProgram&& other) noexcept;
    ~ShaderProgram();

    GLuint id() const {
        return m_programId;
    }
    bool result() const {
        return m_result;
    }

    void onAfterUsed(AfterUsedCallback callback) {
        m_afterUsedEmitter.on(std::move(callback));
    }

    void attachShader(GLuint shaderId);
    bool link();
    void use();

    /* 设置各种类型的 Uniform 变量 */

    template<typename T>
    void setUniform(const string& name, const T& value) const {
        if constexpr (std::is_same_v<T, bool>) {
            glUniform1i(getUniformLocation(name), static_cast<int>(value));
        } else if constexpr (std::is_same_v<T, int>) {
            glUniform1i(getUniformLocation(name), value);
        } else if constexpr (std::is_same_v<T, unsigned int>) {
            glUniform1ui(getUniformLocation(name), value);
        } else if constexpr (std::is_same_v<T, float>) {
            glUniform1f(getUniformLocation(name), value);
        } else if constexpr (std::is_same_v<T, glm::ivec2>) {
            glUniform2iv(getUniformLocation(name), 1, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::uvec2>) {
            glUniform2uiv(getUniformLocation(name), 1, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::vec2>) {
            glUniform2fv(getUniformLocation(name), 1, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::ivec3>) {
            glUniform3iv(getUniformLocation(name), 1, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::uvec3>) {
            glUniform3uiv(getUniformLocation(name), 1, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::vec3>) {
            glUniform3fv(getUniformLocation(name), 1, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::ivec4>) {
            glUniform4iv(getUniformLocation(name), 1, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::uvec4>) {
            glUniform4uiv(getUniformLocation(name), 1, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::vec4>) {
            glUniform4fv(getUniformLocation(name), 1, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::mat2>) {
            glUniformMatrix2fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::mat2x3>) {
            glUniformMatrix2x3fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::mat2x4>) {
            glUniformMatrix2x4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::mat3>) {
            glUniformMatrix3fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::mat3x2>) {
            glUniformMatrix3x2fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::mat3x4>) {
            glUniformMatrix3x4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::mat4>) {
            glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::mat4x2>) {
            glUniformMatrix4x2fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
        } else if constexpr (std::is_same_v<T, glm::mat4x3>) {
            glUniformMatrix4x3fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
        } else {
            static_assert(false, "Unsupported uniform type");
        }
    }

    template<typename T>
    void setUniformArray(const string& name, const T* values, GLsizei count) const {
        if constexpr (std::is_same_v<T, int>) {
            glUniform1iv(getUniformLocation(name), count, values);
        } else if constexpr (std::is_same_v<T, unsigned int>) {
            glUniform1uiv(getUniformLocation(name), count, values);
        } else if constexpr (std::is_same_v<T, float>) {
            glUniform1fv(getUniformLocation(name), count, values);
        } else if constexpr (std::is_same_v<T, glm::ivec2>) {
            glUniform2iv(getUniformLocation(name), count, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::uvec2>) {
            glUniform2uiv(getUniformLocation(name), count, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::vec2>) {
            glUniform2fv(getUniformLocation(name), count, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::ivec3>) {
            glUniform3iv(getUniformLocation(name), count, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::uvec3>) {
            glUniform3uiv(getUniformLocation(name), count, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::vec3>) {
            glUniform3fv(getUniformLocation(name), count, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::ivec4>) {
            glUniform4iv(getUniformLocation(name), count, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::uvec4>) {
            glUniform4uiv(getUniformLocation(name), count, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::vec4>) {
            glUniform4fv(getUniformLocation(name), count, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::mat2>) {
            glUniformMatrix2fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::mat2x3>) {
            glUniformMatrix2x3fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::mat2x4>) {
            glUniformMatrix2x4fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::mat3>) {
            glUniformMatrix3fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::mat3x2>) {
            glUniformMatrix3x2fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::mat3x4>) {
            glUniformMatrix3x4fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::mat4>) {
            glUniformMatrix4fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::mat4x2>) {
            glUniformMatrix4x2fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(values[0]));
        } else if constexpr (std::is_same_v<T, glm::mat4x3>) {
            glUniformMatrix4x3fv(getUniformLocation(name), count, GL_FALSE, glm::value_ptr(values[0]));
        } else {
            static_assert([] { return false; }(), "Unsupported uniform array type");
        }
    }

    GLint getUniformLocation(const string& name) const;

private:

    void release();
};

}  // namespace YAGE::Graphics
