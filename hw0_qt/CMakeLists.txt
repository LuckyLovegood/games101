cmake_minimum_required (VERSION 3.10)
project (Transformation)

# 1. 删除或注释掉这行，因为 Windows 下很难自动找到
# find_package(Eigen3 REQUIRED)

# 2. 这里的路径替换为你第一步里复制的路径！
# 注意：Windows路径的分隔符要用斜杠 "/"，不要用反斜杠 "\"
# 举例： "D:/Softwares/eigen-3.4.0"
include_directories("E:/tool/eigen-3.4.0")

add_executable (Transformation main.cpp)
