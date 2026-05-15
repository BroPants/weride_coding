/*
 * 题目：线程安全环形缓冲区 — 参考答案
 *
 * 设计要点：
 *   - mutex 保护所有读写操作
 *   - condition_variable not_full_ 用于 push 阻塞（满时等）
 *   - condition_variable not_empty_ 用于 pop 阻塞（空时等）
 *   - wait(lk, pred) 防止虚假唤醒（spurious wakeup）
 *   - 环形逻辑：tail = (tail+1) % cap_
 *
 * 面试追问：
 * Q1：如何避免死锁？
 * A1：
 *   1. 加锁顺序一致（只有一把锁时不存在此问题）
 *   2. 使用 RAII（unique_lock/lock_guard）保证锁一定释放
 *   3. condition_variable::wait 会释放锁再等待，不会死锁
 *   4. 不在持锁期间调用外部回调（回调可能也要加锁）
 *
 * Q2：为什么用 unique_lock 而不是 lock_guard？
 * A2：condition_variable::wait 需要在等待时解锁并在唤醒后重新加锁，
 *     这要求锁是可解锁的（unique_lock 支持，lock_guard 不支持）。
 *
 * Q3：lock-free 环形缓冲区如何实现？
 * A3：用 atomic<size_t> 作为 head 和 tail，
 *     push 时用 CAS 原子地推进 tail，pop 同理。
 *     适合单生产者单消费者（SPSC）场景，性能更好。
 *
 * Q4：自动驾驶中的应用场景？
 * A4：传感器数据流（LiDAR/Camera）与处理线程之间的解耦缓冲，
 *     生产者（驱动层）以固定频率写入，消费者（感知算法）异步处理。
 */

#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
using namespace std;

class CircularBuffer {
public:
    explicit CircularBuffer(size_t cap)
        : buf_(cap), cap_(cap), head_(0), tail_(0), size_(0) {}

    void push(int val) {
        unique_lock<mutex> lk(mtx_);
        not_full_.wait(lk, [this]{ return size_ < cap_; });
        buf_[tail_] = val;
        tail_ = (tail_ + 1) % cap_;
        ++size_;
        not_empty_.notify_one();
    }

    int pop() {
        unique_lock<mutex> lk(mtx_);
        not_empty_.wait(lk, [this]{ return size_ > 0; });
        int val = buf_[head_];
        head_ = (head_ + 1) % cap_;
        --size_;
        not_full_.notify_one();
        return val;
    }

    size_t size() {
        lock_guard<mutex> lk(mtx_);
        return size_;
    }

    bool empty() {
        lock_guard<mutex> lk(mtx_);
        return size_ == 0;
    }

private:
    vector<int>        buf_;
    size_t             cap_, head_, tail_, size_;
    mutex              mtx_;
    condition_variable not_empty_, not_full_;
};

int main() {
    cout << "=== Test1: 单线程 ===" << endl;
    CircularBuffer cb(5);
    cb.push(10); cb.push(20); cb.push(30);
    cout << "size=" << cb.size() << "  (expected 3)" << endl;
    cout << "pop: " << cb.pop() << "  (expected 10)" << endl;
    cout << "pop: " << cb.pop() << "  (expected 20)" << endl;
    cout << "size=" << cb.size() << "  (expected 1)" << endl;

    cout << "\n=== Test2: 多线程 ===" << endl;
    CircularBuffer cb2(3);
    vector<int> consumed;
    mutex cmtx;

    thread producer([&]() {
        for (int v : {1,2,3,4,5}) {
            cb2.push(v);
            this_thread::sleep_for(chrono::milliseconds(10));
        }
    });

    thread consumer([&]() {
        for (int i = 0; i < 5; i++) {
            int v = cb2.pop();
            lock_guard<mutex> lk(cmtx);
            consumed.push_back(v);
        }
    });

    producer.join();
    consumer.join();

    cout << "消费顺序: ";
    for (int v : consumed) cout << v << " ";
    cout << "\n(expected 1 2 3 4 5)" << endl;

    return 0;
}
