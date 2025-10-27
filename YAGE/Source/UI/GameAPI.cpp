#include <QDebug>
#include "GameAPI.h"
#include "Manager/GameEngine.h"

namespace YAGE::UI {
using Manager::GameEngine;

void gameEngineInit(Manager::GLADloadproc func) {
    GameEngine::instance().init(func);
}

void gameEngineUpdate(milliseconds deltaTimeMs, milliseconds totalTimeMs) {
    GameEngine::instance().update(deltaTimeMs, totalTimeMs);
}

void gameEngineRender(milliseconds deltaTimeMs, milliseconds totalTimeMs) {
    GameEngine::instance().render(deltaTimeMs, totalTimeMs);
}

void gameResize(int w, int h) {
    GameEngine::instance().renderer().resize(w, h);
}

void gameEngineStop() {
    GameEngine::instance().stop();
}

}  // namespace YAGE::UI
