#include "GladWidget.h"
#include "GameAPI.h"
#include "Manager/InputManager.h"
#include <QOpenGLContext>
#include <QDebug>

namespace YAGE::UI {
using namespace std;

static void* GladGetProcAddress(const char* name) {
    QOpenGLContext* context = QOpenGLContext::currentContext();
    if (context) {
        return reinterpret_cast<void*>(context->getProcAddress(name));
    }
    return nullptr;
}

GladWidget::GladWidget(QWidget* parent, Qt::WindowFlags f)
    : QOpenGLWidget(parent, f)  //
{
    setFocusPolicy(Qt::ClickFocus);
    setMouseTracking(true);

    Manager::InputManager::instance().onLockModeChanged([this](bool lock) {
        if (lock) {
            setCursor(Qt::BlankCursor);  // 隐藏鼠标
        } else {
            unsetCursor();  // 恢复鼠标
        }
    });

    StartRenderingLoop();
}

GladWidget::~GladWidget() {
    // m_renderer->release();
}

void GladWidget::StartRenderingLoop() {
    if (!m_timer) {
        m_timer = new QTimer(this);  // 自动释放的计时器
        connect(m_timer, &QTimer::timeout, this, [this]() { this->RenderingLoop(); });
        // m_timer->start(16); // ~60fps
        m_timer->start(33);  // ~30fps
        // m_timer->start(200);  // ~5fps
        // m_timer->start(1000);  // ~1fps
    }
}

void GladWidget::RenderingLoop() {
    /* 更新时间间隔 */
    m_intervalMs = m_timer->intervalAsDuration();
    this->update();  // 请求绘制，会触发 paintGL()。QT 会自动管理双缓冲切换
}

void GladWidget::initializeGL() {
    auto ctx = QOpenGLContext::currentContext();
    if (!ctx) {
        qDebug() << "No current OpenGL context found. Creating a new one.";
        return;
    }

    // m_start = std::chrono::steady_clock::now();
    // m_renderer.reset(Renderer::IOpenGLRenderer::create());
    // m_renderer->init(GladGetProcAddress);

    gameEngineInit(GladGetProcAddress);
    QObject::connect(qApp, &QCoreApplication::aboutToQuit, []() {
        qDebug() << "\nProgram is about to quit. Cleaning up resources.";
        gameEngineStop();
    });
}
void GladWidget::paintGL() {
    // qDebug() << "===== new frame =====";
    auto currTime    = chrono::steady_clock::now();
    auto totalTimeMs = chrono::duration_cast<chrono::milliseconds>(currTime - m_start);
    gameEngineUpdate(m_intervalMs, totalTimeMs);
    gameEngineRender(m_intervalMs, totalTimeMs);
}

void GladWidget::resizeGL(int w, int h) {
    gameResize(w, h);
}

void GladWidget::keyPressEvent(QKeyEvent* event) {
    if (!event->isAutoRepeat()) {
        YAGE::Manager::InputManager::instance().onKeyPressed(event->key());
    }
    // 调用基类实现
    QOpenGLWidget::keyPressEvent(event);
}

void GladWidget::keyReleaseEvent(QKeyEvent* event) {
    if (!event->isAutoRepeat()) {
        YAGE::Manager::InputManager::instance().onKeyReleased(event->key());
    }
    // 调用基类实现
    QOpenGLWidget::keyReleaseEvent(event);
}

void GladWidget::mousePressEvent(QMouseEvent* event) {
    Manager::InputManager::instance().onMousePressed(event->button());
    QOpenGLWidget::mousePressEvent(event);
}

void GladWidget::mouseReleaseEvent(QMouseEvent* event) {
    Manager::InputManager::instance().onMouseReleased(event->button());
    QOpenGLWidget::mouseReleaseEvent(event);
}

void GladWidget::mouseMoveEvent(QMouseEvent* event) {
    auto& input = YAGE::Manager::InputManager::instance();
    if (input.mouseLock()) {
        // 下面这个还是有问题，先不用了
        // 锁定模式下，计算相对于窗口中心的增量
        // QPoint  center = rect().center();
        // QPointF delta  = event->position() - center;
        // input.onMouseMove(delta);
        // 将光标重置回中心
        // QCursor::setPos(mapToGlobal(center));
        input.onMouseMove(event->position());
    } else {
        // 正常模式
        input.onMouseMove(event->position());
    }

    QOpenGLWidget::mouseMoveEvent(event);
}


}  // namespace YAGE::UI
