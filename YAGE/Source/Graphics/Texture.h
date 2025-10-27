#pragma once
#include "glad/glad.h"
#include <memory>
#include <string>
#include <type_traits>

namespace YAGE::Graphics {

using std::string;

enum class TextureType {
    Texture1D = GL_TEXTURE_1D,
    Texture2D = GL_TEXTURE_2D,
    Texture3D = GL_TEXTURE_3D,
    CubeMap   = GL_TEXTURE_CUBE_MAP
};

enum class TextureFormat {
    RGB           = GL_RGB,              // 普通颜色贴图
    RGBA          = GL_RGBA,             // 普通颜色贴图（带透明度）
    RED           = GL_RED,              // 灰度图
    RGB16F        = GL_RGB16F,           // HDR
    RGBA16F       = GL_RGBA16F,          // HDR（带透明度）
    RGB32F        = GL_RGB32F,           // 科学计算 / 物理模拟
    RGBA32F       = GL_RGBA32F,          // 科学计算 / 物理模拟（带透明度）
    DEPTH         = GL_DEPTH_COMPONENT,  // 深度缓冲
    DEPTH_STENCIL = GL_DEPTH_STENCIL,    // 深度 + 模板缓冲
};

enum class TextureWrapMode {
    Repeat         = GL_REPEAT,
    MirroredRepeat = GL_MIRRORED_REPEAT,
    ClampToEdge    = GL_CLAMP_TO_EDGE,
    ClampToBorder  = GL_CLAMP_TO_BORDER
};

enum class TextureFilterMode {
    Nearest              = GL_NEAREST,
    Linear               = GL_LINEAR,
    NearestMipmapNearest = GL_NEAREST_MIPMAP_NEAREST,
    LinearMipmapNearest  = GL_LINEAR_MIPMAP_NEAREST,
    NearestMipmapLinear  = GL_NEAREST_MIPMAP_LINEAR,
    LinearMipmapLinear   = GL_LINEAR_MIPMAP_LINEAR
};

struct Texture1DData
{
    GLsizei width = 0;
};

struct Texture2DData
{
    GLsizei width  = 0;
    GLsizei height = 0;
};

struct Texture3DData
{
    GLsizei width  = 0;
    GLsizei height = 0;
    GLsizei depth  = 0;
};

struct TextureCubeData
{
    GLsizei width  = 0;
    GLsizei height = 0;
};

template<TextureType Type>
class Texture
{
public:
    using TextureData = std::conditional_t<
        Type == TextureType::Texture1D,
        Texture1DData,
        std::conditional_t<
            Type == TextureType::Texture2D,
            Texture2DData,
            std::conditional_t<Type == TextureType::Texture3D, Texture3DData, TextureCubeData>>>;

private:
    GLuint      m_textureId = 0;
    TextureData m_data;
    GLint       m_format;
    bool        m_enableMipmaps = false;

    /*====-------------- Copy Control --------------====*/
public:
    Texture(GLint format, const TextureData& data): m_format(format), m_data(data) {
        glGenTextures(1, &m_textureId);
    }
    Texture(GLint format, TextureData&& data): m_format(format), m_data(std::move(data)) {
        glGenTextures(1, &m_textureId);
    }
    ~Texture() {
        release();
    }
    Texture(Texture&& other) noexcept {
        m_textureId       = other.m_textureId;
        m_data            = std::move(other.m_data);
        m_format          = other.m_format;
        m_enableMipmaps   = other.m_enableMipmaps;
        other.m_textureId = 0;  // 将其他对象的纹理 ID 置为无效
    }
    Texture& operator=(Texture&& other) noexcept {
        if (this != &other) {
            release();
            m_textureId       = other.m_textureId;
            m_data            = std::move(other.m_data);
            m_format          = other.m_format;
            m_enableMipmaps   = other.m_enableMipmaps;
            other.m_textureId = 0;  // 将其他对象的纹理 ID 置为无效
        }
        return *this;
    }
    Texture(const Texture&)            = delete;
    Texture& operator=(const Texture&) = delete;

    /*====-------------- Access --------------====*/
public:
    GLuint textureId() const {
        return m_textureId;
    }
    const TextureData& data() const {
        return m_data;
    }
    GLenum format() const {
        return m_format;
    }
    bool enableMipmaps() {
        return m_enableMipmaps;
    }

    /*====-------------- Management --------------====*/
public:
    void bind() const {
        glBindTexture(static_cast<GLenum>(Type), m_textureId);
    }
    void unbind() const {
        glBindTexture(static_cast<GLenum>(Type), 0);
    }
    void activate(GLuint textureUnitIndex) const {
        glActiveTexture(GL_TEXTURE0 + textureUnitIndex);
        bind();
    }

    template<TextureType T = Type>
    std::enable_if_t<T != TextureType::CubeMap, void> quickSet(
        TextureWrapMode   wrapS,
        TextureWrapMode   wrapT,
        TextureWrapMode   wrapR,
        TextureFilterMode minFilter,
        TextureFilterMode magFilter,
        GLenum            dataFormat,
        GLenum            dataType,
        const void*       data
    ) {
        bind();
        if constexpr (Type == TextureType::Texture1D) {
            gl_setWrapMode(wrapS);
        } else if constexpr (Type == TextureType::Texture2D) {
            gl_setWrapMode(wrapS, wrapT);
        } else if constexpr (Type == TextureType::Texture3D) {
            gl_setWrapMode(wrapS, wrapT, wrapR);
        }
        gl_setFilterMode(minFilter, magFilter);
        setTexture(dataFormat, dataType, data);
        unbind();
    }
    template<TextureType T = Type>
    std::enable_if_t<T == TextureType::CubeMap, void> quickSet(
        TextureWrapMode   wrapS,
        TextureWrapMode   wrapT,
        TextureWrapMode   wrapR,
        TextureFilterMode minFilter,
        TextureFilterMode magFilter,
        GLenum            dataFormat,
        GLenum            dataType,
        const void*       rightData,
        const void*       leftData,
        const void*       topData,
        const void*       bottomData,
        const void*       frontData,
        const void*       backData
    ) {
        bind();
        gl_setWrapMode(wrapS, wrapT, wrapR);
        gl_setFilterMode(minFilter, magFilter);
        setTexture(dataFormat, dataType, rightData, leftData, topData, bottomData, frontData, backData);
        unbind();
    }

    template<TextureType T = Type>
    std::enable_if_t<T != TextureType::CubeMap, void>
    setTexture(GLenum dataFormat, GLenum dataType, const void* data, GLint level = 0) {
        gl_setTexture(dataFormat, dataType, data, level);
        if (m_enableMipmaps) {
            gl_generateMipmap();
        }
    }
    template<TextureType T = Type>
    std::enable_if_t<T == TextureType::CubeMap, void> setTexture(
        GLenum      dataFormat,
        GLenum      dataType,
        const void* rightData,
        const void* leftData,
        const void* topData,
        const void* bottomData,
        const void* frontData,
        const void* backData,
        GLint       level = 0
    ) {
        gl_setTexture(GL_TEXTURE_CUBE_MAP_POSITIVE_X, dataFormat, dataType, rightData, level);
        gl_setTexture(GL_TEXTURE_CUBE_MAP_NEGATIVE_X, dataFormat, dataType, leftData, level);
        gl_setTexture(GL_TEXTURE_CUBE_MAP_POSITIVE_Y, dataFormat, dataType, topData, level);
        gl_setTexture(GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, dataFormat, dataType, bottomData, level);
        gl_setTexture(GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, dataFormat, dataType, backData, level);
        gl_setTexture(GL_TEXTURE_CUBE_MAP_POSITIVE_Z, dataFormat, dataType, frontData, level);
        if (m_enableMipmaps) 
            gl_generateMipmap();
    }

private:
    void release() {
        if (m_textureId != 0) {
            glDeleteTextures(1, &m_textureId);
            m_textureId = 0;
        }
    }

    /*====-------------- 转发 GL 接口 --------------====*/
    // 尽量不做额外判断，不会调用 bind 和 unbind
public:
    void gl_generateMipmap() {
        glGenerateMipmap(static_cast<GLenum>(Type));
    }

    template<TextureType T = Type>
    std::enable_if_t<T == TextureType::Texture1D, void> gl_setWrapMode(TextureWrapMode wrapS) {
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_WRAP_S, static_cast<GLenum>(wrapS));
    }
    template<TextureType T = Type>
    std::enable_if_t<T == TextureType::Texture2D, void> gl_setWrapMode(TextureWrapMode wrapS, TextureWrapMode wrapT) {
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_WRAP_S, static_cast<GLenum>(wrapS));
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_WRAP_T, static_cast<GLenum>(wrapT));
    }
    template<TextureType T = Type>
    std::enable_if_t<T == TextureType::Texture3D || T == TextureType::CubeMap, void>
    gl_setWrapMode(TextureWrapMode wrapS, TextureWrapMode wrapT, TextureWrapMode wrapR) {
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_WRAP_S, static_cast<GLenum>(wrapS));
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_WRAP_T, static_cast<GLenum>(wrapT));
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_WRAP_R, static_cast<GLenum>(wrapR));
    }

    void gl_setFilterMode(TextureFilterMode minFilter, TextureFilterMode magFilter) {
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_MIN_FILTER, static_cast<GLenum>(minFilter));
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_MAG_FILTER, static_cast<GLenum>(magFilter));
        m_enableMipmaps =
            (GLint)minFilter == GL_LINEAR_MIPMAP_LINEAR || (GLint)minFilter == GL_NEAREST_MIPMAP_LINEAR ||
            (GLint)minFilter == GL_LINEAR_MIPMAP_NEAREST || (GLint)minFilter == GL_NEAREST_MIPMAP_NEAREST;
    }

    void gl_setLOD(GLuint baseLevel = 0, GLuint maxLevel = 1000, GLfloat minLOD = -1000.0f, GLfloat maxLOD = 1000.0f) {
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_BASE_LEVEL, baseLevel);
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_MAX_LEVEL, maxLevel);
        glTexParameterf(static_cast<GLenum>(Type), GL_TEXTURE_MIN_LOD, minLOD);
        glTexParameterf(static_cast<GLenum>(Type), GL_TEXTURE_MAX_LOD, maxLOD);
    }

    void gl_setShadowMap(GLenum compareMode, GLenum compareFunc) {
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_COMPARE_MODE, compareMode);
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_COMPARE_FUNC, compareFunc);
    }

    void gl_setSwizzle(GLenum swizzleR, GLenum swizzleG, GLenum swizzleB, GLenum swizzleA) {
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_SWIZZLE_R, swizzleR);
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_SWIZZLE_G, swizzleG);
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_SWIZZLE_B, swizzleB);
        glTexParameteri(static_cast<GLenum>(Type), GL_TEXTURE_SWIZZLE_A, swizzleA);
    }

    template<TextureType T = Type>
    std::enable_if_t<T != TextureType::CubeMap, void>
    gl_setTexture(GLenum dataFormat, GLenum dataType, const void* data, GLint level = 0) {
        GLenum texType = static_cast<GLenum>(Type);
        if constexpr (Type == TextureType::Texture1D) {
            glTexImage2D(texType, level, m_format, m_data.width, 1, 0, dataFormat, dataType, data);
        } else if constexpr (Type == TextureType::Texture2D) {
            glTexImage2D(texType, level, m_format, m_data.width, m_data.height, 0, dataFormat, dataType, data);
        } else if constexpr (Type == TextureType::Texture3D) {
            glTexImage3D(
                texType, level, m_format, m_data.width, m_data.height, m_data.depth, 0, dataFormat, dataType, data
            );
        }
    }
    template<TextureType T = Type>
    std::enable_if_t<T == TextureType::CubeMap, void>
    gl_setTexture(GLenum face, GLenum dataFormat, GLenum dataType, const void* data, GLint level = 0) {
        glTexImage2D(face, level, m_format, m_data.width, m_data.height, 0, dataFormat, dataType, data);
    }
};

using Texture1D   = Texture<TextureType::Texture1D>;
using Texture2D   = Texture<TextureType::Texture2D>;
using Texture3D   = Texture<TextureType::Texture3D>;
using TextureCube = Texture<TextureType::CubeMap>;

}  // namespace YAGE::Graphics
