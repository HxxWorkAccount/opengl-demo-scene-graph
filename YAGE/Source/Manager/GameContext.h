#pragma once
#include <chrono>

namespace YAGE::Manager {
using std::chrono::milliseconds;

/*====-------------- Render Context --------------====*/

typedef void* (*GLADloadproc)(const char* name);

struct RenderContext
{
    milliseconds deltaTimeMs;
    milliseconds totalTimeMs;
};

/*====-------------- Logic Context --------------====*/

struct LogicContext
{
    milliseconds deltaTimeMs;
    milliseconds totalTimeMs;
};

/*====-------------- Context --------------====*/

struct GameContext {
    static LogicContext  logicContext;
    static RenderContext renderContext;
};

}  // namespace YAGE::Manager
