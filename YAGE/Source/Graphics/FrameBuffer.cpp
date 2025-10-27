#include <QDebug>
#include "FrameBuffer.h"
#include "Manager/GameEngine.h"

namespace YAGE::Graphics {

/*====-------------- FrameBufferBase --------------====*/

FrameBufferBase::~FrameBufferBase() { }

FrameBufferBase::FrameBufferBase(FrameBufferBase&& other) noexcept {
    m_frameBufferId    = other.m_frameBufferId;
    m_depthAttachment  = other.m_depthAttachment;
    m_colorAttachments = std::move(other.m_colorAttachments);
    other.clearImpl();
}

FrameBufferBase& FrameBufferBase::operator=(FrameBufferBase&& other) noexcept {
    if (this != &other) {
        m_frameBufferId    = other.m_frameBufferId;
        m_depthAttachment  = other.m_depthAttachment;
        m_colorAttachments = std::move(other.m_colorAttachments);
        other.clearImpl();  // 清空其他对象的资源
    }
    return *this;
}

void FrameBufferBase::activeColor(GLenum textureUnitIndex, size_t index) const {
    // 默认假设颜色附件是 2D 贴图，如果不是则自己重写一下
    GLuint colorAttachment = m_colorAttachments[index];
    // qDebug() << "active color attachment:" << colorAttachment << "at" << textureUnitIndex;
    glActiveTexture(GL_TEXTURE0 + textureUnitIndex);
    glBindTexture(GL_TEXTURE_2D, colorAttachment);
}

/*====-------------- FrameBuffer --------------====*/

FrameBuffer::FrameBuffer(FrameBuffer&& other) noexcept
    : FrameBufferBase(std::move(other)), m_specification(other.m_specification) { }

FrameBuffer& FrameBuffer::operator=(FrameBuffer&& other) noexcept {
    if (this != &other) {
        release();
        FrameBufferBase::operator=(std::move(other));
        m_specification = std::move(other.m_specification);
    }
    return *this;
}

void FrameBuffer::rebuild() {
    release();  // 如果已存在，先删除旧的

    // 创建帧缓冲对象 FBO
    glGenFramebuffers(1, &m_frameBufferId);
    glBindFramebuffer(GL_FRAMEBUFFER, m_frameBufferId);
    // qDebug() << "rebuild bind framebuffer to" << m_frameBufferId;

    // 创建颜色附件（纹理）
    GLuint colorAttachment;
    glGenTextures(1, &colorAttachment);
    m_colorAttachments.push_back(colorAttachment);
    glBindTexture(GL_TEXTURE_2D, colorAttachment);
    if (m_specification.hdr) {  // HDR 渲染缓冲区
        qDebug() << "FrameBuffer: using HDR color attachment";
        glTexImage2D(
            GL_TEXTURE_2D, 0, GL_RGBA16F, m_specification.width, m_specification.height, 0, GL_RGBA,
            GL_FLOAT, nullptr
        );
    } else {  // 普通渲染缓冲区
        glTexImage2D(
            GL_TEXTURE_2D, 0, GL_RGBA, m_specification.width, m_specification.height, 0, GL_RGBA,
            GL_UNSIGNED_BYTE, nullptr
        );
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorAttachment, 0);

    // 创建深度/模板附件（渲染缓冲对象 RBO）
    // glGenRenderbuffers(1, &m_depthAttachment);
    // glBindRenderbuffer(GL_RENDERBUFFER, m_depthAttachment);
    // glRenderbufferStorage(
    //     GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_specification.width, m_specification.height
    // );
    // // 将 RBO 附加到 FBO
    // glFramebufferRenderbuffer(
    //     GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_depthAttachment
    // );

    // 将深度附件改为纹理
    glGenTextures(1, &m_depthAttachment);
    glBindTexture(GL_TEXTURE_2D, m_depthAttachment);
    glTexImage2D(
        GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, m_specification.width, m_specification.height, 0,
        GL_DEPTH_COMPONENT, GL_FLOAT, nullptr
    );
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // 设置边框颜色，这样超出阴影贴图的范围就不会产生阴影了
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_depthAttachment, 0);

    // 检查 FBO 是否完整
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        qCritical() << "Framebuffer is incomplete!";
    }

    // 解绑，防止意外修改
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // qDebug() << "rebuild unbind framebuffer" << 0;
}

void FrameBuffer::release() {
    if (m_frameBufferId) {
        glDeleteFramebuffers(1, &m_frameBufferId);
        for (GLuint colorAttachment : m_colorAttachments)
            glDeleteTextures(1, &colorAttachment);
        glDeleteTextures(1, &m_depthAttachment);
        // glDeleteRenderbuffers(1, &m_depthAttachment);
    }
    FrameBufferBase::clearImpl();
}

void FrameBuffer::bind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, m_frameBufferId);
    // qDebug() << "FrameBuffer: bind framebuffer" << m_frameBufferId;
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        qCritical() << "Framebuffer is incomplete!" << m_frameBufferId;
    }
    glViewport(0, 0, m_specification.width, m_specification.height);
}

void FrameBuffer::activeDepth(GLenum textureUnitIndex) const {
    glActiveTexture(GL_TEXTURE0 + textureUnitIndex);
    glBindTexture(GL_TEXTURE_2D, m_depthAttachment);
}

void FrameBuffer::resize(GLuint width, GLuint height) {
    if (width == 0 || height == 0 ||
        (width == m_specification.width && height == m_specification.height)) {
        return;
    }
    m_specification.width  = width;
    m_specification.height = height;
    rebuild();
}

/*====-------------- MRTFrameBuffer --------------====*/

MRTFrameBuffer::MRTFrameBuffer(MRTFrameBuffer&& other) noexcept
    : FrameBufferBase(std::move(other)), m_targetCount(other.m_targetCount), m_specification(other.m_specification) {
        
    }

MRTFrameBuffer& MRTFrameBuffer::operator=(MRTFrameBuffer&& other) noexcept {
    if (this != &other) {
        release();
        FrameBufferBase::operator=(std::move(other));
        m_targetCount = other.m_targetCount;
        m_specification = std::move(other.m_specification);
    }
    return *this;
}

void MRTFrameBuffer::rebuild() {
    release();  // 如果已存在，先删除旧的

    // 创建帧缓冲对象 FBO
    glGenFramebuffers(1, &m_frameBufferId);
    glBindFramebuffer(GL_FRAMEBUFFER, m_frameBufferId);
    // qDebug() << "rebuild bind framebuffer to" << m_frameBufferId;

    // 创建颜色附件（纹理）
    std::vector<GLenum> drawBuffers;
    for (int i = 0; i < m_targetCount; ++i) {
        GLuint colorAttachment;
        glGenTextures(1, &colorAttachment);
        m_colorAttachments.push_back(colorAttachment);
        glBindTexture(GL_TEXTURE_2D, colorAttachment);
        if (m_specification.hdr) {  // HDR 渲染缓冲区
            glTexImage2D(
                GL_TEXTURE_2D, 0, GL_RGBA16F, m_specification.width, m_specification.height, 0, GL_RGBA,
                GL_FLOAT, nullptr
            );
        } else {  // 普通渲染缓冲区
            glTexImage2D(
                GL_TEXTURE_2D, 0, GL_RGBA, m_specification.width, m_specification.height, 0, GL_RGBA,
                GL_UNSIGNED_BYTE, nullptr
            );
        }
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, colorAttachment, 0);
        drawBuffers.push_back(GL_COLOR_ATTACHMENT0 + i);
    }
    glDrawBuffers(static_cast<GLsizei>(drawBuffers.size()), drawBuffers.data());

    // 创建深度/模板附件（渲染缓冲对象 RBO）
    // glGenRenderbuffers(1, &m_depthAttachment);
    // glBindRenderbuffer(GL_RENDERBUFFER, m_depthAttachment);
    // glRenderbufferStorage(
    //     GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_specification.width, m_specification.height
    // );
    // // 将 RBO 附加到 FBO
    // glFramebufferRenderbuffer(
    //     GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_depthAttachment
    // );

    // 将深度附件改为纹理
    glGenTextures(1, &m_depthAttachment);
    glBindTexture(GL_TEXTURE_2D, m_depthAttachment);
    glTexImage2D(
        GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, m_specification.width, m_specification.height, 0,
        GL_DEPTH_COMPONENT, GL_FLOAT, nullptr
    );
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // 设置边框颜色，这样超出阴影贴图的范围就不会产生阴影了
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_depthAttachment, 0);

    // 检查 FBO 是否完整
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        qCritical() << "Framebuffer is incomplete!";
    }

    // 解绑，防止意外修改
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // qDebug() << "rebuild unbind framebuffer" << 0;
}

void MRTFrameBuffer::release() {
    if (m_frameBufferId) {
        glDeleteFramebuffers(1, &m_frameBufferId);
        for (GLuint colorAttachment : m_colorAttachments)
            glDeleteTextures(1, &colorAttachment);
        glDeleteTextures(1, &m_depthAttachment);
        // glDeleteRenderbuffers(1, &m_depthAttachment);
    }
    FrameBufferBase::clearImpl();
}

void MRTFrameBuffer::bind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, m_frameBufferId);
    // qDebug() << "MRTFrameBuffer: bind framebuffer" << m_frameBufferId;
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        qCritical() << "Framebuffer is incomplete!" << m_frameBufferId;
    }
    glViewport(0, 0, m_specification.width, m_specification.height);
}

void MRTFrameBuffer::activeDepth(GLenum textureUnitIndex) const {
    glActiveTexture(GL_TEXTURE0 + textureUnitIndex);
    glBindTexture(GL_TEXTURE_2D, m_depthAttachment);
}

void MRTFrameBuffer::resize(GLuint width, GLuint height) {
    if (width == 0 || height == 0 ||
        (width == m_specification.width && height == m_specification.height)) {
        return;
    }
    m_specification.width  = width;
    m_specification.height = height;
    rebuild();
}

}  // namespace YAGE::Graphics
