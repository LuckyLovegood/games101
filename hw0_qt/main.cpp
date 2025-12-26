#include<cmath>
#include<Eigen/Core>
#include<Eigen/Dense>
#include<iostream>
#include "TriangleUtils.h"


int main(){

    // Basic Example of cpp
    std::cout << "Example of cpp \n";
    float a = 1.0, b = 2.0;
    std::cout << a << std::endl;
    std::cout << a/b << std::endl;
    std::cout << std::sqrt(b) << std::endl;
    std::cout << std::acos(-1) << std::endl;
    std::cout << std::sin(30.0/180.0*acos(-1)) << std::endl;

    // Example of vector
    std::cout << "Example of vector \n";
    // vector definition
    Eigen::Vector3f v(1.0f,2.0f,3.0f);
    Eigen::Vector3f w(1.0f,2.0f,3.0f);
    // vector output
    std::cout << "Example of output \n";
    std::cout << v << std::endl;
    // vector add
    std::cout << "Example of add \n";
    std::cout << v + w << std::endl;
    // vector scalar multiply
    std::cout << "Example of scalar multiply \n";
    std::cout << v * 3.0f << std::endl;
    std::cout << 2.0f * v << std::endl;

    // Example of matrix
    std::cout << "Example of matrix \n";
    // matrix definition
    Eigen::Matrix3f i,j;
    i << 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0;
    j << 2.0, 3.0, 1.0, 4.0, 6.0, 5.0, 9.0, 7.0, 8.0;
    // matrix output
    std::cout << "Example of output \n";
    std::cout << i << std::endl;
    std::cout << j << std::endl;
    // matrix add i + j
    std::cout<<"Example of matrix add i + j:"<<std::endl;
    std::cout<<i+j<<std::endl;
    // matrix scalar multiply i * 2.0
    std::cout<<"Example of scalar multiply i * 2.0:"<<std::endl;
    std::cout<<2.0f*i<<std::endl;
    // matrix multiply i * j
    std::cout<<"Example of martix multiply i * j:"<<std::endl;
    std::cout<<i*j<<std::endl;
    // matrix multiply vector i * v
    std::cout<<"Example of matrix multiply vector i * v:"<<std::endl;
    std::cout<<i*v<<std::endl;

    /*
     * 给定一个点P=(2,1),将该点绕原点先逆时针旋转45◦，再平移(1,2),计算出
        变换后点的坐标（要求用齐次坐标进行计算）。
     */
    // 1. 定义点 P (2, 1)
    Eigen::Vector3f p(2.0f,1.0f,1.0f);

    // 2. 定义旋转矩阵 (45度)
    // 角度转弧度
    float theta = 45.0f / 180.0f * std::acos(-1);
    Eigen::Matrix3f rotation;
    rotation << std::cos(theta), -std::sin(theta), 0,
                std::sin(theta),  std::cos(theta), 0,
                0,                0,               1;

    // 3. 定义平移矩阵 (1, 2)
    Eigen::Matrix3f translation;
    translation <<  1, 0, 1,
                    0, 1, 2,
                    0, 0, 1;
    // 4. 计算变换
    // 先旋转，再平移： M = Translation * Rotation
    // 变换后的点 P' = M * P
    Eigen::Vector3f p_transformed = translation * rotation * p;

    std::cout << "Original Point P: \n" << p << std::endl;
    std::cout << "Transformed Point P': \n" << p_transformed << std::endl;






    // --- 动态测试 isPointInTriangle 函数 ---
    std::cout << "\n--- Point in Triangle Test ---" << std::endl;

    // 1. 定义三角形顶点 (你可以随时修改这里的数值)
    Eigen::Vector2f v1(0.0f, 0.0f);
    Eigen::Vector2f v2(2.0f, 0.0f);
    Eigen::Vector2f v3(1.0f, 2.0f);

    // 2. 定义待测点 (你可以随时修改这里的数值)
    Eigen::Vector2f p_test(3.0f, 3.0f);

    // 3. 执行判断
    bool result = isPointInTriangle(p_test, v1, v2, v3);

    // 4. 动态输出 (不写死坐标)
    std::cout << "Triangle Vertices: "
              << "A(" << v1.x() << ", " << v1.y() << "), "
              << "B(" << v2.x() << ", " << v2.y() << "), "
              << "C(" << v3.x() << ", " << v3.y() << ")" << std::endl;

    std::cout << "Checking Point: "
              << "P(" << p_test.x() << ", " << p_test.y() << ")" << std::endl;

    std::cout << "Result: The point is "
              << (result ? "INSIDE" : "OUTSIDE") << " the triangle." << std::endl;

    // 进阶技巧：利用 Eigen 的 transpose() 可以一行打印向量
    std::cout << "Point P coords: " << p_test.transpose() << std::endl;
    return 0;
}
