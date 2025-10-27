#pragma once

#include <functional>
#include <list>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <string>
#include <stdexcept>
#include <QDebug>

namespace YAGE::Utils {
using std::string;
using std::unique_ptr;
using std::unordered_map;
using std::unordered_set;
using std::vector;

// TODO == hxx 多线程事件发送，需要封装 Boost.io 作为线程安全的事件库（用 IEventEmitter 标准化 on、off、emit 接口）

template<typename... Args>
class EventEmitter
{
public:
    using CallbackType = std::function<bool(Args...)>;  // 返回 true 表示取消监听

private:
    unsigned int m_counter     = 0;
    unsigned int m_emitCounter = 0;  // 是否正在发射事件，0 表示未发射
    unordered_map<unsigned int, CallbackType> m_eventHandlers;
    unordered_map<unsigned int, CallbackType> m_pendingAddHandlers;  // 延迟添加的回调
    unordered_set<unsigned int>               m_pendingRemoveHandlers;

public:
    EventEmitter()                                   = default;
    ~EventEmitter()                                  = default;
    EventEmitter(const EventEmitter&)                = delete;
    EventEmitter& operator=(const EventEmitter&)     = delete;
    EventEmitter(EventEmitter&&) noexcept            = default;
    EventEmitter& operator=(EventEmitter&&) noexcept = default;

    bool emitting() const {
        return m_emitCounter > 0;
    }

    unsigned int on(CallbackType callback) {
        if (!callback) return 0;
        if (emitting()) m_pendingAddHandlers[++m_counter] = std::move(callback);
        else m_eventHandlers[++m_counter] = std::move(callback);
        return m_counter;
    }

    void off(unsigned int token) {
        if (token == 0) return;  // 无效 token
        if (emitting()) {
            auto it = m_pendingAddHandlers.find(token);
            if (it != m_pendingAddHandlers.end()) {
                m_pendingAddHandlers.erase(it);
                return;  // 在 pending 中找到，直接删除
            } else m_pendingRemoveHandlers.insert(token);
        } else {
            m_eventHandlers.erase(token);
        }
    }

    void emit(Args... args) {
        m_emitCounter++;
        for (auto it = m_eventHandlers.begin(); it != m_eventHandlers.end(); ++it) {
            auto& [token, handler] = *it;
            if (m_pendingRemoveHandlers.contains(token)) continue;
            try {
                bool remove = handler(std::forward<Args>(args)...);
                if (remove) m_pendingRemoveHandlers.insert(token);  // 标记为待删除
            } catch (const std::exception& e) {
                qWarning() << "EventEmitter: callback exception:" << e.what();
            } catch (...) {
                qWarning() << "EventEmitter: callback exception!";
            }
        }
        m_emitCounter--;

        if (!emitting()) {  // 所有递归 emit 都结束后，由最初调用的 emit 完成延迟删除、添加
            // 延迟删除
            for (auto token: m_pendingRemoveHandlers) {
                m_eventHandlers.erase(token);
            }
            m_pendingRemoveHandlers.clear();

            // 延迟添加
            for (auto& [token, handler]: m_pendingAddHandlers) {
                m_eventHandlers[token] = std::move(handler);
            }
            m_pendingAddHandlers.clear();
        }
    }
};

}  // namespace YAGE::Utils
