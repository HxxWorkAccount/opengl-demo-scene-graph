#pragma once
#include <functional>
#include <QDebug>
#include <QSet>
#include <QPointF>  // 存储鼠标坐标

namespace YAGE::Manager {

class InputManager
{
public:
    static InputManager& instance() {
        static InputManager inst;
        return inst;
    }

private:
    QSet<int> m_pressedKeys;
    QSet<int> m_pressedMouseButtons;
    QPointF   m_mousePos;    // 当前鼠标位置
    QPointF   m_mouseDelta;  // 鼠标自上一帧的移动
    bool      m_mouseLock = false;

    std::function<void(bool)> m_onLockModeChanged;

    InputManager()                               = default;
    InputManager(const InputManager&)            = delete;
    InputManager& operator=(const InputManager&) = delete;

public:
    QPointF mouseDelta() const {
        /* 这里把 y 分量取反，因为 qt 的屏幕原点在左上角 */
        return QPointF(m_mouseDelta.x(), -m_mouseDelta.y());
    }
    QPointF mouseRealDelta() const {
        return m_mouseDelta;
    }
    bool mouseLock() const {
        return m_mouseLock;
    }
    void mouseLock(bool lock) {
        if (lock == m_mouseLock) return;
        m_mouseLock = lock;
        if (m_onLockModeChanged) m_onLockModeChanged(lock);
    }

    bool isKeyPressed(int key) const {
        return m_pressedKeys.contains(key);
    }

    bool isMouseButtonPressed(int button) const {
        return m_pressedMouseButtons.contains(button);
    }

    /*====-------------- QT Events --------------====*/
    // 仅供 QT 侧代码调用
public:
    void onKeyPressed(int key) {
        m_pressedKeys.insert(key);
    }
    void onKeyReleased(int key) {
        m_pressedKeys.remove(key);
    }

    void onMousePressed(int button) {
        m_pressedMouseButtons.insert(button);
    }
    void onMouseReleased(int button) {
        m_pressedMouseButtons.remove(button);
    }

    void onMouseMove(const QPointF& pos) {
        // if (m_mouseLock) {
        if (false) {
            m_mouseDelta = pos;
        } else {
            if (m_mousePos.isNull()) {  // 第一次移动，只记录位置，不计算增量
                m_mousePos = pos;
                return;
            }
            m_mouseDelta = pos - m_mousePos;
            m_mousePos   = pos;
        }
    }
    
    void onLockModeChanged(std::function<void(bool)> callback) {
        m_onLockModeChanged = std::move(callback);
    }

    /* 给引擎调用 */
    void newFrame() {
        m_mouseDelta = QPointF(0, 0);
    }
};

}  // namespace YAGE::Manager
