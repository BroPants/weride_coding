/*
 * 题目：卡尔曼滤波实现 — 参考答案
 *
 * 解题思路：
 *   使用简单的手写矩阵运算（避免依赖 Eigen）实现标准线性卡尔曼滤波器。
 *   状态 x=[px,py,vx,vy]，观测 z=[px,py]。
 *
 * 面试中最重要的是：能口述5个公式并说清楚每个变量的物理含义。
 *
 * 面试追问：
 * Q1：卡尔曼增益 K 的物理含义？
 * A1：K 决定"相信预测"还是"相信观测"的权重。
 *     R 大（传感器噪声大）→ K 小 → 更信任预测；
 *     Q 大（模型噪声大）→ K 大 → 更信任观测。
 *
 * Q2：扩展卡尔曼滤波（EKF）适用什么场景？
 * A2：非线性系统（如雷达极坐标转笛卡尔），对非线性函数做一阶泰勒展开，
 *     用雅可比矩阵代替 F 和 H。
 *
 * Q3：为什么不用粒子滤波？
 * A3：粒子滤波复杂度 O(N)，N 是粒子数，适合非线性非高斯场景，
 *     但实时性差。目标跟踪通常满足近似线性高斯，KF 更优。
 *
 * Q4：卡尔曼滤波在 SORT 算法中的作用？
 * A4：预测当前帧中跟踪目标的位置（因为检测有时延迟），
 *     预测结果与新检测框用匈牙利算法做关联匹配。
 */

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

using Matrix = vector<vector<float>>;

Matrix matMul(const Matrix& A, const Matrix& B) {
    int r = A.size(), m = B.size(), c = B[0].size();
    Matrix C(r, vector<float>(c, 0));
    for (int i=0; i<r; i++)
        for (int k=0; k<m; k++)
            for (int j=0; j<c; j++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

Matrix matAdd(const Matrix& A, const Matrix& B) {
    Matrix C = A;
    for (int i=0; i<(int)A.size(); i++)
        for (int j=0; j<(int)A[0].size(); j++)
            C[i][j] += B[i][j];
    return C;
}

Matrix matSub(const Matrix& A, const Matrix& B) {
    Matrix C = A;
    for (int i=0; i<(int)A.size(); i++)
        for (int j=0; j<(int)A[0].size(); j++)
            C[i][j] -= B[i][j];
    return C;
}

Matrix matTrans(const Matrix& A) {
    Matrix T(A[0].size(), vector<float>(A.size(), 0));
    for (int i=0; i<(int)A.size(); i++)
        for (int j=0; j<(int)A[0].size(); j++)
            T[j][i] = A[i][j];
    return T;
}

// 2×2 矩阵求逆
Matrix inv2x2(const Matrix& A) {
    float det = A[0][0]*A[1][1] - A[0][1]*A[1][0];
    return {{ A[1][1]/det, -A[0][1]/det},
            {-A[1][0]/det,  A[0][0]/det}};
}

Matrix eye(int n) {
    Matrix I(n, vector<float>(n, 0));
    for (int i=0; i<n; i++) I[i][i] = 1;
    return I;
}

struct KalmanFilter {
    Matrix x;  // 4×1 状态
    Matrix P;  // 4×4 协方差
    Matrix F;  // 4×4 状态转移
    Matrix H;  // 2×4 观测矩阵
    Matrix Q;  // 4×4 过程噪声
    Matrix R;  // 2×2 测量噪声
    Matrix I4; // 4×4 单位矩阵

    KalmanFilter(float dt = 1.0f) {
        x  = {{0},{0},{0},{0}};
        P  = {{100,0,0,0},{0,100,0,0},{0,0,100,0},{0,0,0,100}};
        F  = {{1,0,dt,0},{0,1,0,dt},{0,0,1,0},{0,0,0,1}};
        H  = {{1,0,0,0},{0,1,0,0}};
        Q  = {{0.1f,0,0,0},{0,0.1f,0,0},{0,0,1,0},{0,0,0,1}};
        R  = {{0.5f,0},{0,0.5f}};
        I4 = eye(4);
    }

    void predict() {
        x = matMul(F, x);
        P = matAdd(matMul(matMul(F, P), matTrans(F)), Q);
    }

    void update(const Matrix& z) {
        Matrix Ht = matTrans(H);
        Matrix S  = matAdd(matMul(matMul(H, P), Ht), R);     // 2×2
        Matrix K  = matMul(matMul(P, Ht), inv2x2(S));        // 4×2
        Matrix y  = matSub(z, matMul(H, x));                 // 2×1 残差
        x = matAdd(x, matMul(K, y));
        P = matMul(matSub(I4, matMul(K, H)), P);
    }
};

int main() {
    KalmanFilter kf;
    // 用第一帧观测初始化状态
    kf.x = {{10.2f},{4.9f},{10.0f},{0.0f}};

    vector<pair<float,float>> obs = {
        {10.2f,4.9f},{19.8f,5.1f},{30.1f,4.8f},{39.7f,5.2f},{50.3f,5.0f}
    };

    cout << "时刻\t观测px\t估计px\t估计vx" << endl;
    for (int t=0; t<(int)obs.size(); t++) {
        kf.predict();
        Matrix z = {{obs[t].first},{obs[t].second}};
        kf.update(z);
        printf("%d\t%.1f\t%.2f\t%.2f\n",
               t+1, obs[t].first, kf.x[0][0], kf.x[2][0]);
    }
    cout << "(预期 vx 收敛到 ≈ 10.0，px 接近真实位置)" << endl;

    return 0;
}
