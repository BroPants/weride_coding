/*
 * 题目：多传感器时间戳对齐（文远知行感知面试口述题）
 *
 * 描述：
 *   自动驾驶车辆上有多个传感器（LiDAR@10Hz、Camera@30Hz、IMU@100Hz），
 *   每个传感器数据都带有时间戳（秒），但由于硬件延迟各不同步。
 *   实现一个时间戳对齐系统，将所有传感器数据同步到同一时刻。
 *
 * 任务：
 *   1. 实现时间戳队列（每个传感器维护一个有序队列）
 *   2. 实现线性插值：在时刻 t，用前后两帧数据插值
 *   3. 实现"最近邻对齐"：找到时间戳最近的帧
 *   4. 实现滑动窗口：清理过期数据（超过 100ms 的帧）
 *
 * 线性插值公式：
 *   data(t) = data_0 + (t - t_0) / (t_1 - t_0) * (data_1 - data_0)
 *
 * 实际工程方案（口述要点）：
 *   - 硬件同步：PTP/GPS 1PPS 信号触发采集，误差 < 1ms
 *   - 软件同步：各传感器独立时钟 + 线性插值，误差 1-5ms
 *   - 缓冲策略：主传感器（LiDAR）到达时，其他传感器取最近或插值帧
 */

#include <iostream>
#include <deque>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

struct SensorFrame {
    double timestamp;  // 秒
    float  value;      // 简化：用单个 float 表示数据（实际为点云/图像等）
};

class TimestampAligner {
public:
    explicit TimestampAligner(double window_sec = 0.1)
        : window_(window_sec) {}

    // TODO: 添加新帧（保持队列有序，清理过期帧）
    void addFrame(const SensorFrame& frame) {}

    // TODO: 线性插值：获取时刻 t 的估计值
    //       若 t 超出数据范围，返回 false
    bool interpolate(double t, float& out_value) const {
        return false;
    }

    // TODO: 最近邻对齐：返回距时刻 t 最近的帧
    bool nearest(double t, SensorFrame& out_frame) const {
        return false;
    }

    // TODO: 清理早于 (t - window_) 的帧
    void pruneOldFrames(double current_time) {}

    size_t size() const { return buffer_.size(); }

private:
    deque<SensorFrame> buffer_;
    double window_;
};

int main() {
    // 模拟 Camera 数据（30Hz，每帧间隔 ≈ 33ms）
    TimestampAligner cam_aligner;
    vector<SensorFrame> cam_frames = {
        {1.000, 10.0f}, {1.033, 11.0f}, {1.067, 12.0f},
        {1.100, 13.0f}, {1.133, 14.0f}
    };
    for (auto& f : cam_frames) cam_aligner.addFrame(f);

    cout << "=== 线性插值测试 ===" << endl;
    // 在 LiDAR 时刻（100ms间隔）查询 Camera 数据
    vector<double> lidar_ts = {1.000, 1.050, 1.100};
    for (double t : lidar_ts) {
        float val;
        if (cam_aligner.interpolate(t, val))
            printf("t=%.3f: 插值值=%.2f  (expected: %.2f)\n",
                   t, val, 10.0f + (t - 1.000) / 0.033f);
        else
            printf("t=%.3f: 插值失败\n", t);
    }

    cout << "\n=== 最近邻对齐测试 ===" << endl;
    double query_t = 1.045;
    SensorFrame nearest;
    if (cam_aligner.nearest(query_t, nearest))
        printf("t=%.3f 最近帧: ts=%.3f val=%.1f  (expected ts=1.033)\n",
               query_t, nearest.timestamp, nearest.value);

    cout << "\n=== 滑动窗口清理测试 ===" << endl;
    cout << "清理前帧数: " << cam_aligner.size() << endl;
    cam_aligner.pruneOldFrames(1.100);
    cout << "清理 t<1.000 后帧数: " << cam_aligner.size()
         << "  (expected 减少过期帧)" << endl;

    return 0;
}
