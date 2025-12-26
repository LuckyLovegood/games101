cmake_minimum_required (VERSION 3.10)
project (Transformation)

# 设置 Eigen 路径
set(EIGEN_INCLUDE_DIR "E:/tool/eigen-3.4.0")

# 创建可执行文件
add_executable (Transformation
    main.cpp
    TriangleUtils.h
    TriangleUtils.cpp
)

# 针对这个项目添加包含目录
target_include_directories(Transformation PRIVATE ${EIGEN_INCLUDE_DIR})
