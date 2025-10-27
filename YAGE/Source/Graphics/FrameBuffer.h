#pragma once
#include <QDebug>
#include <vector>
#include <glad/glad.h>
#include <cstdint>

namespace YAGE::Graphics {
using std::vector;

struct FrameBufferSpec
{
    GLuint width  = 1280;
    GLuint height = 720;
    bool   hdr    = false;
};

class FrameBufferBase
{
protected:
    GLuint         m_frameBufferId   = 0;
    GLuint         m_depthAttachment = 0;
    vector<GLuint> m_colorAttachments;

public:

    FrameBufferBase()                                  = default;  // 构造函数自己重写
    virtual ~FrameBufferBase()                         = 0;
    FrameBufferBase(const FrameBufferBase&)            = delete;
    FrameBufferBase& operator=(const FrameBufferBase&) = delete;
    FrameBufferBase(FrameBufferBase&&) noexcept;
    FrameBufferBase& operator=(FrameBufferBase&&) noexcept;

    size_t colorAttachmentCount() const {
        return m_colorAttachments.size();
    }
    GLuint colorAttachment(size_t index) const {
        return m_colorAttachments[index];
    }
    GLuint depthAttachment() const {
        return m_depthAttachment;
    }

    // 绑定此帧缓冲作为渲染目标
    virtual void bind() const = 0;
    virtual void unbind() const {
        resetBinding();
    }
    inline static void resetBinding() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    virtual void activeColor(GLenum textureUnitIndex, size_t index) const;

protected:
    void clearImpl() {
        m_frameBufferId   = 0;
        m_depthAttachment = 0;
        m_colorAttachments.clear();
    }
};

class FrameBuffer : public FrameBufferBase
{
protected:
    FrameBufferSpec m_specification;

public:

    explicit FrameBuffer(const FrameBufferSpec& spec) {
        m_specification = spec;
        rebuild();
    }
    ~FrameBuffer() override {
        release();
    }
    FrameBuffer(FrameBuffer&&) noexcept;
    FrameBuffer& operator=(FrameBuffer&&) noexcept;

    // 使 FBO 失效并根据当前规格重建
    void rebuild();
    void release();

    // 绑定此帧缓冲作为渲染目标
    void bind() const override;

    void activeDepth(GLenum textureUnitIndex) const;

    void resize(GLuint width, GLuint height);
};

class MRTFrameBuffer : public FrameBufferBase
{
protected:
    FrameBufferSpec m_specification;
    int m_targetCount;

public:

    explicit MRTFrameBuffer(const FrameBufferSpec& spec, int count) : FrameBufferBase() {
        GLint maxColorAttachments;
        glGetIntegerv(GL_MAX_COLOR_ATTACHMENTS, &maxColorAttachments);
        assert(count > 0 && count <= maxColorAttachments && "target count out of range");
        m_specification = spec;
        m_targetCount = count;
        rebuild();
    }
    ~MRTFrameBuffer() override {
        release();
    }
    MRTFrameBuffer(MRTFrameBuffer&&) noexcept;
    MRTFrameBuffer& operator=(MRTFrameBuffer&&) noexcept;

    // 使 FBO 失效并根据当前规格重建
    void rebuild();
    void release();

    // 绑定此帧缓冲作为渲染目标
    void bind() const override;

    void activeDepth(GLenum textureUnitIndex) const;

    void resize(GLuint width, GLuint height);
};

}  // namespace YAGE::Graphics
