/*
 * 题目：卡尔曼滤波实现（目标跟踪场景）
 *
 * 描述：
 *   在自动驾驶目标跟踪中，使用卡尔曼滤波对目标状态进行预测和更新。
 *   状态向量 x = [px, py, vx, vy]（位置 + 速度，4维）
 *   观测向量 z = [px, py]（只观测位置，2维）
 *
 * 5个核心公式（必须背会）：
 *   预测阶段：
 *     x̂⁻ = F·x̂                    (状态预测)
 *     P⁻  = F·P·Fᵀ + Q            (协方差预测)
 *   更新阶段：
 *     K   = P⁻·Hᵀ·(H·P⁻·Hᵀ + R)⁻¹  (卡尔曼增益)
 *     x̂  = x̂⁻ + K·(z - H·x̂⁻)     (状态更新)
 *     P   = (I - K·H)·P⁻             (协方差更新)
 *
 * 矩阵参数说明：
 *   F（4×4）：状态转移矩阵，匀速运动模型
 *     [1,0,dt,0]
 *     [0,1,0,dt]
 *     [0,0,1, 0]
 *     [0,0,0, 1]
 *   H（2×4）：观测矩阵，提取位置分量
 *     [1,0,0,0]
 *     [0,1,0,0]
 *   Q（4×4）：过程噪声协方差（对角矩阵，表示模型不确定性）
 *   R（2×2）：测量噪声协方差（对角矩阵，表示传感器精度）
 *   P（4×4）：状态估计协方差（初始化为较大值）
 *
 * 本题用简化的 Eigen 风格手写矩阵运算（仅用 vector<vector<float>>）
 */

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

using Matrix = vector<vector<float>>;

// 工具函数：矩阵乘法 A×B
Matrix matMul(const Matrix& A, const Matrix& B) {
    int r = A.size(), m = B.size(), c = B[0].size();
    Matrix C(r, vector<float>(c, 0));
    // TODO
    return C;
}

// 工具函数：矩阵加法
Matrix matAdd(const Matrix& A, const Matrix& B) {
    Matrix C = A;
    // TODO
    return C;
}

// 工具函数：矩阵转置
Matrix matTrans(const Matrix& A) {
    Matrix T(A[0].size(), vector<float>(A.size(), 0));
    // TODO
    return T;
}

// 工具函数：2×2 矩阵求逆
Matrix inv2x2(const Matrix& A) {
    // TODO: 行列式 det = A[0][0]*A[1][1] - A[0][1]*A[1][0]
    return A;
}

// 卡尔曼滤波器
struct KalmanFilter {
    Matrix x;  // 状态 [px,py,vx,vy]
    Matrix P;  // 协方差
    Matrix F;  // 状态转移
    Matrix H;  // 观测矩阵
    Matrix Q;  // 过程噪声
    Matrix R;  // 测量噪声
    Matrix I;  // 单位矩阵

    KalmanFilter() { /* TODO: 初始化各矩阵 */ }

    // TODO: 预测步骤
    void predict() {}

    // TODO: 更新步骤（传入观测 z=[px,py]）
    void update(const Matrix& z) {}
};

int main() {
    KalmanFilter kf;

    // 模拟目标沿 x 方向匀速运动，观测含噪声
    // 真实轨迹：px = 10*t, py = 5（固定）
    // 观测：加入 ±0.5 的噪声
    vector<pair<float,float>> observations = {
        {10.2f, 4.9f}, {19.8f, 5.1f}, {30.1f, 4.8f},
        {39.7f, 5.2f}, {50.3f, 5.0f}
    };

    cout << "时刻\t观测px\t估计px\t估计vx" << endl;
    for (int t = 0; t < (int)observations.size(); t++) {
        kf.predict();
        Matrix z = {{observations[t].first}, {observations[t].second}};
        kf.update(z);
        // TODO: 打印 x[0][0]（px）, x[2][0]（vx）
        cout << t+1 << "\t" << observations[t].first
             << "\t" << 0 << "\t" << 0 << endl;
    }
    cout << "(预期 vx 收敛到 ≈ 10.0)" << endl;

    return 0;
}
