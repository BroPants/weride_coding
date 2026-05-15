/*
 * 题目：多传感器时间戳对齐 — 参考答案
 *
 * 设计要点：
 *   - buffer_ 使用 deque 保持时间戳有序，支持高效头部删除
 *   - interpolate：二分查找定位前后帧，线性插值
 *   - nearest：找最近的时间戳
 *   - pruneOldFrames：清理 [current - window, current] 窗口外的旧帧
 *
 * 面试口述要点（比代码更重要）：
 *
 * Q1：硬件同步 vs 软件同步的区别？
 * A1：硬件同步（PTP/GPS PPS）通过硬件信号触发多传感器同时采样，
 *     误差 < 1ms，但需要硬件支持。
 *     软件同步通过时间戳记录和插值对齐，简单灵活，误差 1-5ms。
 *
 * Q2：线性插值的局限？
 * A2：仅适合运动较平滑的场景；目标急剧转向时插值误差大；
 *     改进：IMU 辅助插值（利用高频姿态数据做运动补偿）。
 *
 * Q3：缓冲队列多长合适？
 * A3：至少覆盖最大传感器间隔的 2-3 倍：
 *     Camera@30Hz → 33ms 间隔，LiDAR@10Hz → 100ms 间隔
 *     缓冲窗口取 200-300ms，保证插值时两侧都有数据。
 *
 * Q4：如果某帧数据延迟到达（乱序），如何处理？
 * A4：插入时保持有序（二分查找插入位置）；
 *     或设置最大延迟阈值，超时的旧帧直接丢弃。
 */

#include <iostream>
#include <deque>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

struct SensorFrame { double timestamp; float value; };

class TimestampAligner {
public:
    explicit TimestampAligner(double window = 0.1) : window_(window) {}

    void addFrame(const SensorFrame& frame) {
        // 保持有序插入
        auto it = lower_bound(buffer_.begin(), buffer_.end(), frame,
            [](const SensorFrame& a, const SensorFrame& b){
                return a.timestamp < b.timestamp;
            });
        buffer_.insert(it, frame);
    }

    bool interpolate(double t, float& out) const {
        if (buffer_.size() < 2) return false;
        // 找到第一个 timestamp >= t 的帧
        auto it = lower_bound(buffer_.begin(), buffer_.end(), t,
            [](const SensorFrame& f, double ts){ return f.timestamp < ts; });

        if (it == buffer_.end()) return false;   // t 超出右边界
        if (it == buffer_.begin()) {             // t 超出左边界
            if (it->timestamp == t) { out = it->value; return true; }
            return false;
        }
        auto next = it;
        auto prev = it - 1;
        double ratio = (t - prev->timestamp) / (next->timestamp - prev->timestamp);
        out = prev->value + ratio * (next->value - prev->value);
        return true;
    }

    bool nearest(double t, SensorFrame& out) const {
        if (buffer_.empty()) return false;
        auto it = lower_bound(buffer_.begin(), buffer_.end(), t,
            [](const SensorFrame& f, double ts){ return f.timestamp < ts; });
        if (it == buffer_.end()) { out = buffer_.back(); return true; }
        if (it == buffer_.begin()) { out = buffer_.front(); return true; }
        auto prev = it - 1;
        out = (t - prev->timestamp < it->timestamp - t) ? *prev : *it;
        return true;
    }

    void pruneOldFrames(double current_time) {
        double cutoff = current_time - window_;
        while (!buffer_.empty() && buffer_.front().timestamp < cutoff)
            buffer_.pop_front();
    }

    size_t size() const { return buffer_.size(); }

private:
    deque<SensorFrame> buffer_;
    double window_;
};

int main() {
    TimestampAligner aligner;
    for (auto& f : vector<SensorFrame>{
        {1.000,10},{1.033,11},{1.067,12},{1.100,13},{1.133,14}})
        aligner.addFrame(f);

    cout << "=== 线性插值 ===" << endl;
    for (double t : {1.000, 1.050, 1.100}) {
        float v; bool ok = aligner.interpolate(t, v);
        printf("t=%.3f: %s  val=%.2f\n", t, ok?"OK":"FAIL", v);
    }

    cout << "\n=== 最近邻 ===" << endl;
    SensorFrame nn; aligner.nearest(1.045, nn);
    printf("t=1.045 最近: ts=%.3f val=%.1f  (expected 1.033)\n",
           nn.timestamp, nn.value);

    cout << "\n=== 清理 ===" << endl;
    cout << "清理前: " << aligner.size() << endl;
    aligner.pruneOldFrames(1.100);
    cout << "pruneOldFrames(1.100)后: " << aligner.size() << endl;

    return 0;
}
