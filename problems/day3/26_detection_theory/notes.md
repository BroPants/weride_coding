# 目标检测演进：RCNN → YOLO + NMS（口述题）

## 核心问题列表

1. **RCNN 系列演进（RCNN → Fast RCNN → Faster RCNN）**
2. **各模块作用（backbone / RPN / RoI Pooling / Head）**
3. **YOLO 系列思路与 RCNN 的区别**
4. **NMS 的作用与局限**

---

## 1. RCNN 系列演进

### RCNN（2014）
```
流程：
  1. Selective Search 产生 ~2000 个候选区域（Region Proposals）
  2. 每个候选区域 crop → resize → CNN 提特征
  3. SVM 分类 + 回归框

问题：
  - 2000 次 CNN 前向，速度极慢（~47s/张）
  - Selective Search 是独立预处理，无法端到端训练
```

### Fast RCNN（2015）
```
关键改进：只做一次 CNN 前向
  1. 整张图经过 CNN，得到特征图（Feature Map）
  2. Selective Search 产生候选框（在原图上）
  3. 将原图候选框映射到特征图上，用 RoI Pooling 提特征
  4. 全连接层 → 分类 + 回归（端到端训练）

RoI Pooling 原理：
  将任意尺寸的 RoI 区域在特征图上划分为固定网格（如7×7），
  每格取最大值（Max Pooling），输出固定尺寸特征

速度：~2s/张（瓶颈变为 Selective Search）
```

### Faster RCNN（2015）
```
关键改进：用 RPN 替换 Selective Search
  1. 共享 backbone（VGG/ResNet）提取特征图
  2. RPN（Region Proposal Network）：
     在特征图每个位置预测 k 个 anchor 的"是否有目标"和"偏移量"
     → 输出候选框（前景概率过滤）
  3. RoI Pooling → 分类 + 精细回归
  4. 端到端训练（4步交替训练）

速度：~0.2s/张，成为当时最快的两阶段检测器
```

---

## 2. 各模块详解

### Backbone（骨干网络）
- 作用：提取多尺度语义特征
- 常用：VGG-16、ResNet-50/101、FPN（特征金字塔）
- FPN：将不同分辨率特征图融合，解决小目标检测问题

### RPN（Region Proposal Network）
```
输入：特征图（H×W×C）
操作：3×3 卷积 → 两个并行 1×1 卷积
  - cls 分支：每位置 k 个 anchor 的前/背景二分类（2k 个分数）
  - reg 分支：每个 anchor 的 4 个偏移量（4k 个值）
Anchor：预设的多尺度多比例矩形框
输出：Top-N 候选框（经过 NMS 过滤）
```

### RoI Pooling vs RoI Align
```
RoI Pooling：
  量化映射（取整），导致特征错位，对小目标和旋转框不友好

RoI Align（Mask RCNN 2017）：
  双线性插值，避免量化误差，精度显著提升
  对旋转框（OBB）、分割任务更友好
```

---

## 3. YOLO 系列（One-Stage）

### YOLO vs Faster RCNN
| 维度 | Faster RCNN（Two-Stage） | YOLO（One-Stage） |
|------|------------------------|-----------------|
| 流程 | RPN 候选 → 精细分类 | 直接预测 |
| 精度 | 高（尤其小目标） | 稍低（YOLO v5+ 已接近） |
| 速度 | 慢（两次推理） | 快（实时） |
| 适用 | 精度优先 | 速度优先（自动驾驶实时感知） |

### YOLO 核心思想
```
将图像分割为 S×S 网格，每格预测 B 个 bbox（xywh + conf）+ C 类概率
直接回归，无需候选框生成步骤

演进：
  v1(2016)：提出 one-stage 框架
  v3(2018)：多尺度预测（FPN思路），效果大幅提升
  v5(2020)：CSPNet骨干，工程优化，成为实际最常用版本
  v8(2023)：anchor-free，检测头统一
```

---

## 4. NMS 详解（必须能手写）

### 标准 NMS
```
输入：boxes (N×4), scores (N,), threshold
算法：
  1. 按 score 降序排序
  2. 取最高分框加入结果
  3. 计算其与剩余框的 IoU
  4. 删除 IoU > threshold 的框
  5. 重复直到空

时间：O(n²)，空间：O(n)
```

### Soft-NMS（解决密集目标漏检）
```
不直接删除，而是对 score 施加惩罚：
  linear：  score *= (1 - iou)     当 iou > threshold 时
  gaussian：score *= exp(-iou²/σ)  所有框都惩罚

最后按 score 阈值过滤，保留高分框
```

### NMS 在感知中的位置
```
3D 目标检测后处理流程：
  检测头输出 → NMS（BEV空间，用BEV IoU）
             → 3D 后处理（速度估计、朝向修正）
             → 输出 3D BBox 列表供跟踪模块
```

---

## 5. 面试回答模板

**Q：请解释 RoI Pooling 的作用**

> RoI Pooling 解决了不同尺寸候选框需要统一输出特征维度的问题。将特征图上任意大小的 RoI 区域划分为固定大小的网格（如7×7），每个格子做 Max Pooling，输出固定大小的特征向量，再送入全连接层做分类和回归。

**Q：YOLO 和 Faster RCNN 怎么选？**

> 自动驾驶实时感知（10-30Hz）优先用 YOLO 系，速度更快；如果是离线分析或精度要求极高（如航拍目标检测）用 Faster RCNN。实际工程中常用 YOLO + 自定义骨干网络的混合方案。

---

*练习方式：画出 Faster RCNN 完整架构图（不看笔记），标注每个模块的输入/输出尺寸*
