#include "TriangleUtils.h"

// 计算 2D 向量的叉乘 (只返回 Z 轴分量的大小)
float crossProduct2D(const Eigen::Vector2f& v1, const Eigen::Vector2f& v2) {
    return v1.x() * v2.y() - v1.y() * v2.x();
}

bool isPointInTriangle(const Eigen::Vector2f& p,
                       const Eigen::Vector2f& a,
                       const Eigen::Vector2f& b,
                       const Eigen::Vector2f& c) {
    // 计算三条边对应的向量
    Eigen::Vector2f ab = b - a;
    Eigen::Vector2f bc = c - b;
    Eigen::Vector2f ca = a - c;

    // 计算顶点到待测点的向量
    Eigen::Vector2f ap = p - a;
    Eigen::Vector2f bp = p - b;
    Eigen::Vector2f cp = p - c;

    // 执行叉乘
    float res1 = crossProduct2D(ab, ap);
    float res2 = crossProduct2D(bc, bp);
    float res3 = crossProduct2D(ca, cp);

    // 判断符号是否一致
    // 如果三个值都 >= 0 或者都 <= 0，则在内部（包含边界）
    if ((res1 >= 0 && res2 >= 0 && res3 >= 0) ||
        (res1 <= 0 && res2 <= 0 && res3 <= 0)) {
        return true;
    }

    return false;
}
