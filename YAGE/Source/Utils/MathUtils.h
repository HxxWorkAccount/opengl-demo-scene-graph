#pragma once
#include <cmath>
#include "glm/glm.hpp"

namespace YAGE::Utils {

template<typename T>
inline T normalizeAngle(T angle) {
    while (angle > 180.0)
        angle -= 360.0;
    while (angle < -180.0)
        angle += 360.0;
    return angle;
}

glm::mat4 createLocalToWorld(const glm::vec3& position, const glm::vec3& forward);

}  // namespace YAGE::Utils
