/* 因为 QOpenGLContext 和 glad.h 无法同时 include，会发生冲突
   所以这里转发一些接口给 QT 用，如果有需要可以随意新增。
   注意该头文件不能 include GameEngine.h, GameObject.h 等文件 */
#include <cstdint>
#include <chrono>
#include "Manager/GameContext.h"

namespace YAGE::UI {
using std::chrono::milliseconds;

    void gameEngineInit(Manager::GLADloadproc func);
    void gameResize(int w, int h);
    void gameEngineUpdate(milliseconds deltaTimeMs, milliseconds totalTimeMs);
    void gameEngineRender(milliseconds deltaTimeMs, milliseconds totalTimeMs);
    void gameEngineStop();

}
