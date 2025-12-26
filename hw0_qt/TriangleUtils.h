#ifndef TRIANGLEUTILS_H
#define TRIANGLEUTILS_H
#include <Eigen/Dense>

/**
 * 判断点 p 是否在三角形 (a, b, c) 内部
 * 使用 2D 叉乘符号一致性判定
 */
bool isPointInTriangle(const Eigen::Vector2f& p,
                       const Eigen::Vector2f& a,
                       const Eigen::Vector2f& b,
                       const Eigen::Vector2f& c);
#endif // TRIANGLEUTILS_H
