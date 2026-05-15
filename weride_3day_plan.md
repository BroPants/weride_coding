# 文远知行 感知工程师 · 3天备考全计划

> 截止日期：面试前。当前日期：2026-05-15，仅剩 **3天**。
> 题目来源：已有面经 + 牛客/CSDN/知乎补充 + 深蓝学院题库

---

## 题库总览（共 26 题，按优先级排序）

| 优先级 | # | 题目 | 类型 | 难度 | 天次 |
|-------|---|------|------|------|------|
| 🔴 必考 | 1 | IoU 计算（2D bbox） | 几何/感知 | ★★☆ | Day1 |
| 🔴 必考 | 2 | NMS 手写实现 | 感知核心 | ★★☆ | Day1 |
| 🔴 必考 | 3 | 线段相交判断 + 交点坐标 | 几何算法 | ★★★ | Day1 |
| 🔴 必考 | 4 | 零钱兑换变种（最少硬币数） | 动态规划 | ★★☆ | Day1 |
| 🔴 必考 | 5 | 跳跃游戏 I / II | DP / 贪心 | ★★☆ | Day1 |
| 🔴 必考 | 6 | 反转链表指定区间 [m, n] | 链表 | ★★☆ | Day1 |
| 🔴 必考 | 7 | 卡尔曼滤波伪代码/推导 | 滤波 | ★★★ | Day2 |
| 🔴 必考 | 8 | 实现 shared_ptr 引用计数 | C++ 系统 | ★★★ | Day2 |
| 🔴 必考 | 9 | 线程安全环形缓冲区 | C++ 并发 | ★★★ | Day2 |
| 🔴 必考 | 10 | Dijkstra 最短路径 | 图论 | ★★☆ | Day2 |
| 🟡 高频 | 11 | 点是否在凸多边形/三角形内 | 几何算法 | ★★☆ | Day2 |
| 🟡 高频 | 12 | 矩阵字符串搜索（DFS + 回溯） | 搜索 | ★★☆ | Day2 |
| 🟡 高频 | 13 | 两有序数组的中位数 | 二分 | ★★★ | Day3 |
| 🟡 高频 | 14 | 二叉树直径 | 树/DFS | ★☆☆ | Day1 |
| 🟡 高频 | 15 | 二叉树层次遍历（BFS/锯齿） | 树/BFS | ★☆☆ | Day1 |
| 🟡 高频 | 16 | 匈牙利算法（多目标跟踪关联） | 图/匹配 | ★★★ | Day3 |
| 🟡 高频 | 17 | 3D IoU 计算（带yaw角旋转框） | 3D几何 | ★★★ | Day3 |
| 🟡 高频 | 18 | 八皇后问题（C++ 回溯） | 回溯 | ★★☆ | Day3 |
| 🟡 高频 | 19 | 给定 2D 点集拟合直线（最小二乘） | 数值算法 | ★★☆ | Day3 |
| 🟢 了解 | 20 | DBSCAN 聚类原理 + 伪代码 | 点云处理 | ★★☆ | Day3 |
| 🟢 了解 | 21 | A* 算法实现 | 图论 | ★★☆ | Day2 |
| 🟢 了解 | 22 | 时间戳对齐 + 数据缓冲队列设计 | 传感器融合 | ★★☆ | Day3 |
| 🟢 了解 | 23 | BEV 感知原理 + 与 SLAM 对比 | 感知理论 | ★★☆ | Day3 |
| 🟢 了解 | 24 | 贪心题：数组最小代价归零 | 贪心 | ★★☆ | Day1 |
| 🟢 了解 | 25 | 停车场调度系统设计 | 系统设计 | ★★★ | Day3 |
| 🟢 了解 | 26 | RCNN → YOLO 演进 + 各层作用 | 深度学习 | ★★☆ | Day3 |

---

## 第一天（Day 1）：算法基础 + 感知必考几何

**目标：把所有必考题至少写一遍**

### 上午（3h）：感知必考几何 + DP

#### 题1：2D IoU 计算
```
给定两个矩形框（轴对齐），格式 [x1,y1,x2,y2]，计算它们的 IoU。
要求：C++ 实现，处理无交叉情况（返回0.0）。

输入：box_a = {1,1,4,4}, box_b = {2,2,5,5}
输出：交集面积/(并集面积) = 4/(9+9-4) = 0.2857...
```
**关键点**：
- `inter_x1 = max(a.x1, b.x1)`, `inter_x2 = min(a.x2, b.x2)`
- 判断 `inter_w = max(0, inter_x2-inter_x1)` 防负数
- `union = area_a + area_b - inter`

---

#### 题2：NMS 手写
```
输入：boxes (N×4), scores (N,), iou_threshold
输出：保留框的下标列表
算法：按score降序 → 贪心选最高分 → 剔除与之IoU>阈值的框 → 循环
```
**C++ 骨架**：
```cpp
vector<int> nms(vector<array<float,4>>& boxes,
                vector<float>& scores, float thresh) {
    // 1. 按 scores 降序排序索引
    // 2. 依次选取，用 iou() 过滤
}
```

---

#### 题3：线段相交判断 + 交点
```
给定线段 AB 和 CD，判断是否相交；若相交返回交点 (x, y)。
边界：端点重合、共线重叠、平行不相交。
```
**参数方程法**：
- P = A + t*(B-A),  Q = C + s*(D-C)
- 令 P=Q，解 t, s；当 t∈[0,1] 且 s∈[0,1] 时相交
- 分母 = cross(B-A, D-C)，分母≈0 则平行/共线

---

#### 题4：零钱兑换
```
coins = [1,5,10,25], amount = 36 → 最少硬币数
dp[i] = min(dp[i], dp[i-c]+1) for c in coins
```

#### 题5：跳跃游戏
```
LC55：判断能否到终点 → 维护 maxReach，O(n)
LC45：最少跳几步 → 贪心，记录当前边界和下一步最远
```

---

### 下午（2.5h）：链表 + 树 + 贪心

#### 题6：反转链表 [m, n]
```cpp
// dummy → prev → start → then 指针操作
// 循环 n-m 次，每次把 then 移到 prev 后面
```

#### 题14：二叉树直径
```cpp
int dfs(TreeNode* node, int& ans) {
    if (!node) return 0;
    int l = dfs(node->left, ans);
    int r = dfs(node->right, ans);
    ans = max(ans, l + r);
    return 1 + max(l, r);
}
```

#### 题15：二叉树层次遍历（锯齿变种）
- 标准 BFS；锯齿：用 `level%2` 决定是否 reverse

#### 题24：贪心-数组最小代价归零
```
每次可选 i<j 免费操作 或 i>j 花费1金币，令 a[i]=a[j]=0
贪心：从右到左配对（i<j 优先），统计需要付费次数
```

---

### 晚上（1.5h）：复习 + 边界 case 手写

- 把今天的题目无参考再写一遍
- 重点盯住：IoU 边界、NMS 循环条件、链表 dummy 节点

---

## 第二天（Day 2）：C++ 系统 + 图论 + 滤波

**目标：搞定 C++ 高频考点，卡尔曼滤波能口述推导**

### 上午（3h）：C++ 核心手撕

#### 题8：实现 shared_ptr（线程安全）
```cpp
template<typename T>
class SharedPtr {
    T* ptr_;
    atomic<int>* count_;  // atomic 保证线程安全
public:
    explicit SharedPtr(T* p) : ptr_(p), count_(new atomic<int>(1)) {}
    SharedPtr(const SharedPtr& o) : ptr_(o.ptr_), count_(o.count_) {
        ++(*count_);
    }
    SharedPtr& operator=(const SharedPtr& o) {
        if (this != &o) {
            release();
            ptr_ = o.ptr_; count_ = o.count_;
            ++(*count_);
        }
        return *this;
    }
    ~SharedPtr() { release(); }
    T& operator*() { return *ptr_; }
    T* operator->() { return ptr_; }
private:
    void release() {
        if (--(*count_) == 0) { delete ptr_; delete count_; }
    }
};
```
**追问**：`atomic` vs `mutex`？  
→ atomic 无锁，适合简单计数器；mutex 更通用但有竞争开销。

---

#### 题9：线程安全环形缓冲区
```cpp
class CircularBuffer {
    vector<int> buf_;
    size_t head_=0, tail_=0, size_=0, cap_;
    mutex mtx_;
    condition_variable not_empty_, not_full_;
public:
    explicit CircularBuffer(size_t cap) : buf_(cap), cap_(cap) {}

    void push(int val) {
        unique_lock<mutex> lk(mtx_);
        not_full_.wait(lk, [&]{ return size_ < cap_; });
        buf_[tail_] = val;
        tail_ = (tail_+1) % cap_;
        ++size_;
        not_empty_.notify_one();
    }

    int pop() {
        unique_lock<mutex> lk(mtx_);
        not_empty_.wait(lk, [&]{ return size_ > 0; });
        int v = buf_[head_];
        head_ = (head_+1) % cap_;
        --size_;
        not_full_.notify_one();
        return v;
    }
};
```
**追问**：如何避免死锁？  
→ 统一加锁顺序；condition_variable 必须配合 unique_lock；避免持锁期间调用回调。

---

### 下午（2h）：图论 + 几何

#### 题10：Dijkstra
```cpp
// 优先队列（min-heap），dist[] 初始化为 INF
// 每次取出最小 dist 节点，松弛其邻居
// 时间复杂度：O((V+E)logV)
```

#### 题21：A* 算法
- 在 Dijkstra 基础上加启发函数 `h(n)`（欧式距离/曼哈顿距离）
- `f(n) = g(n) + h(n)`；h 可采纳（不高估）则保证最优
- 自动驾驶中：h = 欧式距离，适合开放道路

#### 题11：点在凸多边形内判断
```
方法：射线法 or 叉积法
叉积法（凸多边形专用）：
  对每条边 AB，计算 cross(AB, AP)
  若所有叉积同号（全正或全负），点在内部
```

#### 题12：矩阵字符串搜索
```cpp
// DFS，visited[][] 标记，回溯时恢复
// 首字母可能有多个起点，逐一尝试
// 进阶：Trie 前缀树剪枝（多字符串搜索）
```

---

### 晚上（2h）：卡尔曼滤波

#### 题7：卡尔曼滤波推导
**5个核心公式（必须背会）**：
```
预测阶段：
  x̂⁻ₖ = F·x̂ₖ₋₁ + B·uₖ       （状态预测）
  P⁻ₖ  = F·Pₖ₋₁·Fᵀ + Q        （协方差预测）

更新阶段：
  Kₖ   = P⁻ₖ·Hᵀ·(H·P⁻ₖ·Hᵀ+R)⁻¹  （卡尔曼增益）
  x̂ₖ  = x̂⁻ₖ + Kₖ·(zₖ - H·x̂⁻ₖ)  （状态更新）
  Pₖ   = (I - Kₖ·H)·P⁻ₖ           （协方差更新）
```
**应用场景**：目标跟踪，状态=[x,y,vx,vy]，观测=[x,y]  
**追问**：为什么不用粒子滤波？→ 计算量 O(N)，适合非线性非高斯但实时性差

---

## 第三天（Day 3）：感知专项 + 综合冲刺

**目标：感知方向题全覆盖，模拟面试节奏**

### 上午（3h）：感知算法专项

#### 题16：匈牙利算法（多目标跟踪）
```
用途：将 M 个检测框与 N 个跟踪器做最优关联
输入：代价矩阵 C[M][N]（通常用 1-IoU 或马氏距离）
算法：KM 算法，时间复杂度 O(n³)
```
**在 SORT 算法中的位置**：
```
卡尔曼预测 → 匈牙利算法关联 → 更新匹配器 → 输出轨迹
```

#### 题17：3D IoU（带旋转）
- 水平面投影（BEV视角）→ 转化为旋转矩形相交
- 用 Sutherland-Hodgman 多边形裁剪计算交叉面积
- 加上高度维度：`inter_h = min(z1+h1, z2+h2) - max(z1, z2)`

#### 题19：最小二乘拟合直线
```
给定 N 个点 {(xᵢ, yᵢ)}，求 y = kx + b
正规方程：
  k = (N·Σxᵢyᵢ - Σxᵢ·Σyᵢ) / (N·Σxᵢ² - (Σxᵢ)²)
  b = (Σyᵢ - k·Σxᵢ) / N
```
**追问**：垂直线怎么处理？→ 用 ax+by+c=0 总体最小二乘

#### 题20：DBSCAN 聚类
```
两个参数：eps（邻域半径），min_pts（核心点最少邻居数）
核心点 → 扩展邻域 → 同簇；噪声点单独标记
优势：无需指定簇数，可检测任意形状；适合点云地面滤除
```

---

### 下午（2.5h）：经典算法补全 + 理论

#### 题13：两有序数组的中位数
```cpp
// O(log(m+n)) 二分法
// 在较短数组上二分，找到合适的分割点
// 关键：确保 left_A <= right_B 且 left_B <= right_A
```

#### 题18：八皇后（回溯）
```cpp
void solve(int row, vector<int>& cols, vector<int>& d1, vector<int>& d2) {
    if (row == 8) { count++; return; }
    for (int col = 0; col < 8; col++) {
        if (cols[col] || d1[row-col+7] || d2[row+col]) continue;
        cols[col] = d1[row-col+7] = d2[row+col] = 1;
        solve(row+1, cols, d1, d2);
        cols[col] = d1[row-col+7] = d2[row+col] = 0;
    }
}
```

#### 题22：时间戳对齐设计
```
硬件：PTP 协议触发，误差 <1ms
软件：
  - 各传感器数据进独立队列（按时间戳有序）
  - 以主传感器（LiDAR）时间戳为基准
  - 线性插值：data = d₀ + (t-t₀)/(t₁-t₀) * (d₁-d₀)
  - 缓冲队列窗口：保留 ±100ms 的数据
```

#### 题23：BEV 感知理论口述
```
BEV 优势：
  - 统一表征空间（不同相机视锥融合）
  - 与规控模块接口天然对齐（俯视图）
  - 可替代局部 SLAM map（无 HD Map 场景）

核心技术：
  - LSS / BEVDet：Lift-Splat-Shoot，2D→3D depth 预测
  - BEVFusion：LiDAR + Camera 融合到 BEV 空间
  - 端到端方案（UniAD）：感知→预测→规划联合训练
```

#### 题25：停车场调度系统（口述）
```
地图：占据栅格（0.1m/格）
规划：A* 做全局路径，D* Lite 做局部重规划
避障：动态障碍物预测 + 速度障碍法（VO）
优化目标：时间最短 + 转弯次数最少（加权）
```

---

### 晚上（1.5h）：全题模拟 + 收尾

**模拟面试流程**（每题限时）：
- [ ] IoU + NMS：15min 写完
- [ ] 线段相交：15min
- [ ] shared_ptr：20min
- [ ] 卡尔曼滤波：口述5公式 5min
- [ ] Dijkstra：15min

---

## 3天时间轴

```
Day 1（基础算法日）         Day 2（系统+图论日）        Day 3（感知冲刺日）
─────────────────────      ─────────────────────      ─────────────────────
上午 IoU/NMS/线段相交       上午 shared_ptr/环形缓冲区   上午 匈牙利/3D-IoU/拟合直线
下午 DP/链表/树/贪心        下午 Dijkstra/A*/几何/矩阵   下午 中位数/八皇后/理论题
晚上 无参考复写今日题        晚上 卡尔曼滤波5公式         晚上 全题限时模拟
```

---

## 必背清单（面试前1小时再过一遍）

### C++ 关键词
- `atomic<int>` 无锁计数 vs `mutex` 有锁通用
- `condition_variable::wait(lk, pred)` 防虚假唤醒
- `unique_lock` 支持提前解锁，`lock_guard` 不支持
- 智能指针：`unique_ptr`（独占）/ `shared_ptr`（共享）/ `weak_ptr`（破环）

### 算法复杂度速查
| 算法 | 时间 | 空间 |
|------|------|------|
| Dijkstra（优先队列） | O((V+E)logV) | O(V) |
| A* | O(E logV) 最好 | O(V) |
| 匈牙利（KM） | O(n³) | O(n²) |
| NMS（排序后贪心） | O(n²) | O(n) |
| 卡尔曼滤波（单帧） | O(n³)（矩阵求逆） | O(n²) |

### 感知面试必答要点
1. **为什么用卡尔曼而不是粒子滤波**：线性高斯场景下KF最优；粒子滤波O(N)粒子计算重，实时性差
2. **NMS 的缺点**：重叠物体漏检；解法：Soft-NMS（权重衰减代替硬删除）
3. **BEV 核心挑战**：2D→3D 深度歧义；解法：深度估计网络或 LiDAR 辅助
4. **时间戳同步最大误差来源**：网络延迟、曝光时间、处理延迟；硬件同步 < 软件同步

---

*祝面试顺利！*
