/*
 * 题目：3D IoU 计算（带旋转角）— 参考答案
 *
 * 解题思路：
 *   1. 高度方向交集：简单的区间交叉
 *   2. BEV 旋转矩形交集：
 *      a. 计算两矩形的4顶点
 *      b. Sutherland-Hodgman 裁剪
 *      c. Shoelace 公式求面积
 *
 * 面试追问：
 * Q1：Sutherland-Hodgman 算法的时间复杂度？
 * A1：O(n*m)，n,m 为两多边形的边数。对于矩形 n=m=4，实际 O(1)。
 *
 * Q2：为什么 BEV IoU 比 3D IoU 更常用？
 * A2：感知输出的高度估计噪声较大，BEV IoU 对高度不敏感，
 *     更鲁棒，且计算简单，是 3D 目标检测评估的标准指标之一。
 *
 * Q3：有旋转的矩形 IoU 还有什么近似方法？
 * A3：旋转角差异较小时，用轴对齐外接矩形的 IoU 近似；
 *     或用旋转矩形中心距离直接评估（简化版匹配）。
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

struct BBox3D { float cx,cy,cz,l,w,h,yaw; };
struct Point2D { float x,y; };

vector<Point2D> getCorners(float cx, float cy, float l, float w, float yaw) {
    float cos_y = cosf(yaw), sin_y = sinf(yaw);
    float hl = l/2, hw = w/2;
    vector<pair<float,float>> local = {{hl,hw},{hl,-hw},{-hl,-hw},{-hl,hw}};
    vector<Point2D> corners;
    for (auto [lx,ly] : local)
        corners.push_back({cx + lx*cos_y - ly*sin_y,
                           cy + lx*sin_y + ly*cos_y});
    return corners;
}

// 计算点是否在有向边 (a→b) 的内侧（左侧）
static float edgeCross(Point2D a, Point2D b, Point2D p) {
    return (b.x-a.x)*(p.y-a.y) - (b.y-a.y)*(p.x-a.x);
}

// 线段 a→b 与边 c→d 的交点
static Point2D lineIntersect(Point2D a, Point2D b, Point2D c, Point2D d) {
    float A1 = b.y-a.y, B1 = a.x-b.x, C1 = A1*a.x+B1*a.y;
    float A2 = d.y-c.y, B2 = c.x-d.x, C2 = A2*c.x+B2*c.y;
    float det = A1*B2 - A2*B1;
    return {(C1*B2-C2*B1)/det, (A1*C2-A2*C1)/det};
}

vector<Point2D> sutherlandHodgman(const vector<Point2D>& subject,
                                   const vector<Point2D>& clip) {
    vector<Point2D> output = subject;
    int n = clip.size();
    for (int i = 0; i < n; i++) {
        if (output.empty()) return {};
        vector<Point2D> input = output;
        output.clear();
        Point2D A = clip[i], B = clip[(i+1)%n];
        for (int j = 0; j < (int)input.size(); j++) {
            Point2D cur  = input[j];
            Point2D prev = input[(j-1+input.size())%input.size()];
            bool cur_in  = edgeCross(A,B,cur)  >= 0;
            bool prev_in = edgeCross(A,B,prev) >= 0;
            if (cur_in) {
                if (!prev_in) output.push_back(lineIntersect(prev,cur,A,B));
                output.push_back(cur);
            } else if (prev_in) {
                output.push_back(lineIntersect(prev,cur,A,B));
            }
        }
    }
    return output;
}

float polygonArea(const vector<Point2D>& poly) {
    float area = 0;
    int n = poly.size();
    for (int i=0; i<n; i++) {
        int j = (i+1)%n;
        area += poly[i].x * poly[j].y;
        area -= poly[j].x * poly[i].y;
    }
    return fabsf(area) / 2.0f;
}

float iou3d(const BBox3D& a, const BBox3D& b) {
    // 高度方向交集
    float az0=a.cz-a.h/2, az1=a.cz+a.h/2;
    float bz0=b.cz-b.h/2, bz1=b.cz+b.h/2;
    float z_inter = max(0.0f, min(az1,bz1) - max(az0,bz0));
    if (z_inter == 0) return 0.0f;

    // BEV 旋转矩形交集
    auto ca = getCorners(a.cx,a.cy,a.l,a.w,a.yaw);
    auto cb = getCorners(b.cx,b.cy,b.l,b.w,b.yaw);
    auto inter_poly = sutherlandHodgman(ca, cb);
    float bev_inter = inter_poly.empty() ? 0 : polygonArea(inter_poly);

    float inter_3d = bev_inter * z_inter;
    float vol_a = a.l * a.w * a.h;
    float vol_b = b.l * b.w * b.h;
    float uni = vol_a + vol_b - inter_3d;
    return inter_3d / uni;
}

int main() {
    BBox3D b1={0,0,0,4,2,2,0}, b2={0,0,0,4,2,2,0};
    printf("Test1 (identical): %.4f  (expected 1.0)\n", iou3d(b1,b2));

    BBox3D b3={0,0,0,2,2,2,0}, b4={5,0,0,2,2,2,0};
    printf("Test2 (no overlap): %.4f  (expected 0.0)\n", iou3d(b3,b4));

    BBox3D b5={0,0,0,4,2,2,0}, b6={1,0,0,4,2,2,3.14159f/4};
    printf("Test3 (45deg rotation): %.4f  (expected >0 <1)\n", iou3d(b5,b6));

    BBox3D b7={0,0,0,4,2,2,0}, b8={0,0,5,4,2,2,0};
    printf("Test4 (height no overlap): %.4f  (expected 0.0)\n", iou3d(b7,b8));

    return 0;
}
