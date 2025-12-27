#include "Triangle.hpp"     // 引入三角形类的定义，用于管理顶点和几何信息
#include "rasterizer.hpp"   // 引入光栅化器的定义，这是作业的核心，负责绘图逻辑
#include <Eigen/Eigen>      // 引入 Eigen 库，用于进行矩阵和向量的线性代数计算
#include <iostream>         // 引入输入输出流，用于打印日志
#include <opencv2/opencv.hpp> // 引入 OpenCV，用于图像显示和保存

// 定义圆周率 PI，用于角度转弧度计算
constexpr double MY_PI = 3.1415926;

/**
 * @brief 获取视图矩阵 (View Matrix)
 *
 * 视图变换的目的是将摄像机移动到原点 (0,0,0)，并看向 -Z 方向，Up 方向为 +Y。
 * 所有的物体都需要跟随摄像机做逆变换。
 *
 * @param eye_pos 摄像机在世界坐标系中的位置
 * @return Eigen::Matrix4f 4x4 的视图变换矩阵
 */
Eigen::Matrix4f get_view_matrix(Eigen::Vector3f eye_pos)
{
    // 初始化一个单位矩阵
    Eigen::Matrix4f view = Eigen::Matrix4f::Identity();

    // 定义平移矩阵
    Eigen::Matrix4f translate;

    // 构造平移矩阵，将摄像机移动到原点。
    // 矩阵的形式为：
    // [1, 0, 0, -Tx]
    // [0, 1, 0, -Ty]
    // [0, 0, 1, -Tz]
    // [0, 0, 0,   1]
    translate <<    1, 0, 0, -eye_pos[0],
                    0, 1, 0, -eye_pos[1],
                    0, 0, 1, -eye_pos[2],
                    0, 0, 0,    1;

    // 应用平移变换 (左乘)
    view = translate * view;

    // 注意：本作业假设摄像机已经看向 -Z，Up 为 +Y，所以只需要处理位置平移，不需要处理旋转。
    return view;
}

/**
 * @brief 获取模型矩阵 (Model Matrix)
 *
 * 模型变换将物体从局部坐标系转换到世界坐标系。
 * 在本作业中，只需要实现绕 Z 轴的旋转。
 *
 * @param rotation_angle 旋转角度 (单位：度)
 * @return Eigen::Matrix4f 4x4 的模型变换矩阵
 */
Eigen::Matrix4f get_model_matrix(float rotation_angle)
{
    Eigen::Matrix4f model = Eigen::Matrix4f::Identity();

    // TODO: 实现该函数
    // 1. 将角度 (degree) 转换为弧度 (radian)。公式：rad = deg * PI / 180
    double rad = rotation_angle * MY_PI / 180;

    // 2. 构造绕 Z 轴旋转的矩阵。
    //    绕 Z 轴旋转矩阵公式：
    //    [ cos  -sin   0   0 ]
    //    [ sin   cos   0   0 ]
    //    [  0     0    1   0 ]
    //    [  0     0    0   1 ]


    model<<     cos(rad),-sin(rad), 0,      0,
                sin(rad),cos(rad),  0,      0,
                0,          0,      1,      0,
                0,          0,      0,      1;

    return model;
}

/**
 * @brief 获取投影矩阵 (Projection Matrix)
 *
 * 透视投影变换将视锥体 (Frustum) 压缩成一个标准立方体 (Canonical Cube) [-1, 1]^3。
 *
 * @param eye_fov 垂直视场角 (Field of View in Vertical)，单位：度
 * @param aspect_ratio 宽高比 (Width / Height)
 * @param zNear 近平面距离 (注意：通常为正值，但在右手坐标系看向 -Z 时，坐标为 -zNear)
 * @param zFar 远平面距离
 * @return Eigen::Matrix4f 4x4 的透视投影矩阵
 */
Eigen::Matrix4f get_projection_matrix(float eye_fov, float aspect_ratio,
                                      float zNear, float zFar)
{
    // 学生需要实现此函数

    Eigen::Matrix4f projection = Eigen::Matrix4f::Identity();

    // TODO: 实现该函数
    // 1. 将 eye_fov 转换为弧度。
    eye_fov=eye_fov*MY_PI/180;
    // 2. 根据 fov 和 aspect_ratio 计算视锥体近平面的
    //    顶部 (top/t), 底部 (bottom/b), 左侧 (left/l), 右侧 (right/r) 边界。
    //    t = |zNear| * tan(fov/2)
    //    r = t * aspect_ratio

    //计算边界 (t, b, l, r, n, f)
    float n=-zNear;
    float f=-zFar;
    float top=std::abs(n)*tan(eye_fov/2);
    float bottom=-top;
    float r=aspect_ratio*top;
    float l=-r;


    // 3. 构造 透视->正交 (Perspective to Orthographic) 挤压矩阵 M_persp->ortho。
    Eigen::Matrix4f M_persp_to_ortho;
    M_persp_to_ortho << n, 0, 0, 0,
                        0, n, 0, 0,
                        0, 0, n+f, -n*f,
                        0, 0, 1, 0;
    // 4. 构造 正交投影 (Orthographic Projection) 矩阵 M_ortho。
    //    M_ortho 包含平移 (移动到原点) 和 缩放 (缩放到 [-1, 1]^3)。
    Eigen::Matrix4f M_trans;
    M_trans<<   1, 0, 0, -(r+l)/2,
                0, 1, 0, -(top+bottom)/2,
                0, 0, 1, -(n+f)/2,
                0, 0, 0, 1;

    Eigen::Matrix4f M_scale;
    M_scale<<   2/(r-l), 0, 0, 0,
                0, 2/(top-bottom), 0, 0,
                0, 0, 2/(n-f), 0,
                0, 0, 0, 1;
    Eigen::Matrix4f M_ortho;
    M_ortho=M_scale*M_trans;
    // 5. 最终矩阵 projection = M_ortho * M_persp->ortho。
    projection=M_ortho*M_persp_to_ortho;
    return projection;
}

int main(int argc, const char** argv)
{
    float angle = 0; // 初始旋转角度
    bool command_line = false; // 是否为命令行模式 (不显示窗口，直接保存图片)
    std::string filename = "output.png"; // 默认输出文件名

    // 处理命令行参数
    if (argc >= 3) {
        command_line = true;
        angle = std::stof(argv[2]); // 读取命令行传入的角度
        if (argc == 4) {
            filename = std::string(argv[3]); // 读取命令行传入的文件名
        }
    }

    // 初始化光栅化器，设置屏幕宽高为 700x700
    rst::rasterizer r(700, 700);

    // 设置摄像机位置 (在世界坐标系下)
    Eigen::Vector3f eye_pos = {0, 0, 5};

    // 定义三角形的三个顶点坐标
    std::vector<Eigen::Vector3f> pos{{2, 0, -2}, {0, 2, -2}, {-2, 0, -2}};

    // 定义三角形的顶点索引 (0, 1, 2 构成一个三角形)
    std::vector<Eigen::Vector3i> ind{{0, 1, 2}};

    // 将顶点数据加载到光栅化器中，返回缓冲区的 ID
    auto pos_id = r.load_positions(pos);
    // 将索引数据加载到光栅化器中，返回缓冲区的 ID
    auto ind_id = r.load_indices(ind);

    int key = 0; // 用于存储键盘按键
    int frame_count = 0; // 帧数计数器

    // 如果是命令行模式 (用于自动化测试或无头渲染)
    if (command_line) {
        // 清除 颜色缓冲区 和 深度缓冲区
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        // 设置 MVP 矩阵
        r.set_model(get_model_matrix(angle));           // 设置模型变换
        r.set_view(get_view_matrix(eye_pos));           // 设置视图变换
        r.set_projection(get_projection_matrix(45, 1, 0.1, 50)); // 设置投影变换

        // 执行绘图命令 (绘制三角形)
        r.draw(pos_id, ind_id, rst::Primitive::Triangle);

        // 获取绘制好的帧缓冲区数据，并转换为 OpenCV 的 Mat 格式
        cv::Mat image(700, 700, CV_32FC3, r.frame_buffer().data());

        // 将浮点型颜色 (0.0-1.0) 转换为 8位整数型颜色 (0-255) 以便保存
        image.convertTo(image, CV_8UC3, 1.0f);

        // 保存图片到磁盘
        cv::imwrite(filename, image);

        return 0;
    }

    // 交互模式：进入渲染循环，直到按下 ESC 键 (ASCII 27)
    while (key != 27) {
        // 1. 清屏
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        // 2. 设置矩阵 (MVP 变换)
        r.set_model(get_model_matrix(angle)); // 根据当前角度更新模型矩阵
        r.set_view(get_view_matrix(eye_pos));
        r.set_projection(get_projection_matrix(45, 1, 0.1, 50));

        // 3. 绘制
        r.draw(pos_id, ind_id, rst::Primitive::Triangle);

        // 4. 将结果显示在窗口中
        cv::Mat image(700, 700, CV_32FC3, r.frame_buffer().data());
        image.convertTo(image, CV_8UC3, 1.0f);
        cv::imshow("image", image); // 显示图像窗口

        // 等待 10ms，并获取键盘输入
        key = cv::waitKey(10);

        std::cout << "frame count: " << frame_count++ << '\n';

        // 5. 处理输入：按 'a' 逆时针旋转，按 'd' 顺时针旋转
        if (key == 'a') {
            angle += 10;
        }
        else if (key == 'd') {
            angle -= 10;
        }
    }

    return 0;
}
