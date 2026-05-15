/*
 * 题目：3D IoU 计算（带旋转角的 BEV 视角）
 *
 * 描述：
 *   自动驾驶中目标检测输出 3D BBox：
 *     (cx, cy, cz, length, width, height, yaw)
 *   计算两个 3D BBox 的 IoU。
 *
 * 拆分策略：
 *   3D IoU = (BEV 交集面积 × 高度方向交集) / 3D 并集体积
 *
 * 步骤：
 *   1. 计算高度方向交集：
 *      z_inter = max(0, min(z1+h1/2, z2+h2/2) - max(z1-h1/2, z2-h2/2))
 *   2. 计算 BEV 旋转矩形交集面积（难点）：
 *      a. 将两个旋转矩形表示为4顶点多边形
 *      b. Sutherland-Hodgman 多边形裁剪求交集多边形
 *      c. Shoelace 公式计算交集多边形面积
 *   3. inter_3d = bev_inter × z_inter
 *   4. union_3d = vol1 + vol2 - inter_3d
 *   5. iou_3d = inter_3d / union_3d
 *
 * 注意：本题重点考察旋转矩形4顶点计算和多边形裁剪
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

const float PI = 3.14159265f;

struct BBox3D {
    float cx, cy, cz;           // 中心坐标
    float l, w, h;              // 长、宽、高
    float yaw;                  // 绕Z轴旋转角（弧度）
};

struct Point2D { float x, y; };

// TODO: 计算旋转矩形的4个顶点（BEV视角，绕中心旋转 yaw 角）
//       顶点顺序：左前、右前、右后、左后（逆时针）
vector<Point2D> getCorners(float cx, float cy, float l, float w, float yaw) {
    return {};
}

// TODO: Sutherland-Hodgman 多边形裁剪
//       subject: 待裁剪多边形顶点
//       clip:    裁剪多边形顶点（凸，逆时针）
//       返回：交集多边形顶点
vector<Point2D> sutherlandHodgman(const vector<Point2D>& subject,
                                   const vector<Point2D>& clip) {
    return {};
}

// TODO: Shoelace 公式计算多边形面积
float polygonArea(const vector<Point2D>& poly) {
    return 0.0f;
}

// TODO: 计算 3D IoU
float iou3d(const BBox3D& a, const BBox3D& b) {
    return 0.0f;
}

int main() {
    // 测试1：完全相同的 3D BBox
    BBox3D b1 = {0, 0, 0, 4, 2, 2, 0};
    BBox3D b2 = {0, 0, 0, 4, 2, 2, 0};
    cout << "Test1 (identical): " << iou3d(b1, b2)
         << "  (expected 1.0)" << endl;

    // 测试2：无交集（水平分离）
    BBox3D b3 = {0, 0, 0, 2, 2, 2, 0};
    BBox3D b4 = {5, 0, 0, 2, 2, 2, 0};
    cout << "Test2 (no overlap): " << iou3d(b3, b4)
         << "  (expected 0.0)" << endl;

    // 测试3：旋转45度的部分重叠
    BBox3D b5 = {0, 0, 0, 4, 2, 2, 0};
    BBox3D b6 = {1, 0, 0, 4, 2, 2, PI/4};  // 旋转45度
    cout << "Test3 (45deg rotation): " << iou3d(b5, b6)
         << "  (expected > 0 and < 1)" << endl;

    // 测试4：高度方向无交集
    BBox3D b7 = {0, 0, 0, 4, 2, 2, 0};  // z ∈ [-1, 1]
    BBox3D b8 = {0, 0, 5, 4, 2, 2, 0};  // z ∈ [4, 6]
    cout << "Test4 (height no overlap): " << iou3d(b7, b8)
         << "  (expected 0.0)" << endl;

    return 0;
}
