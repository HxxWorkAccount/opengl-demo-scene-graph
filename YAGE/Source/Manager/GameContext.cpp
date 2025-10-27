#include "GameContext.h"

namespace YAGE::Manager {

RenderContext GameContext::renderContext = {milliseconds(0), milliseconds(0)};
LogicContext  GameContext::logicContext  = {milliseconds(0), milliseconds(0)};

}  // namespace YAGE::Manager
