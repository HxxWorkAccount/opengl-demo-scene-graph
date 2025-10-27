#include "MathUtils.h"

namespace YAGE::Utils {

glm::mat4 createLocalToWorld(const glm::vec3& position, const glm::vec3& forward) {
    glm::vec3 nForward    = glm::normalize(forward);
    glm::vec3 worldUpHint = forward + glm::vec3(0.0f, 1.0f, 0.0f);

    // 计算右向量 (局部 X 轴)
    glm::vec3 nRight = glm::normalize(glm::cross(nForward, worldUpHint));

    // 计算上向量 (局部Y轴)
    // 再次使用叉积：right x forward 必然垂直于两者，给出最终的上向量。
    // (注意叉积的顺序：right x forward 确保了右手法则)
    glm::vec3 nUp = glm::normalize(glm::cross(nRight, nForward));

    // 构建 4x4 矩阵
    // 模型矩阵的列向量分别是 Right, Up, Forward，最后一列是位置。
    glm::mat4 localToWorld = glm::mat4(1.0f);            // 初始化为单位矩阵
    localToWorld[0]        = glm::vec4(nRight, 0.0f);    // 第一列：局部X轴方向
    localToWorld[1]        = glm::vec4(nUp, 0.0f);       // 第二列：局部Y轴方向
    localToWorld[2]        = glm::vec4(nForward, 0.0f);  // 第三列：局部Z轴方向
    localToWorld[3]        = glm::vec4(position, 1.0f);  // 第四列：位置 (平移)

    return localToWorld;
}

}  // namespace YAGE::Utils
