/*
 * 题目：线程安全环形缓冲区（文远知行技术面真题）
 *
 * 描述：
 *   实现一个固定容量的线程安全环形缓冲区（Circular Buffer / Ring Buffer）。
 *   支持多个生产者线程 push()，多个消费者线程 pop()。
 *   - 缓冲区满时，push() 阻塞等待（不丢数据）
 *   - 缓冲区空时，pop()  阻塞等待
 *
 * 核心考点：
 *   - mutex + condition_variable 实现线程同步
 *   - 环形逻辑：tail = (tail+1) % capacity
 *   - 条件变量 wait 必须配合 predicate（防虚假唤醒）
 *   - 生产者消费者模式，避免死锁
 *
 * 数据结构：
 *   head：下一个读取位置
 *   tail：下一个写入位置
 *   size：当前元素数量
 *   capacity：最大容量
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
    explicit CircularBuffer(size_t capacity)
        : buf_(capacity), cap_(capacity), head_(0), tail_(0), size_(0) {}

    // TODO: 生产者写入（满则阻塞）
    void push(int val) {}

    // TODO: 消费者读取（空则阻塞）
    int pop() { return -1; }

    // TODO: 查询当前元素数量（线程安全）
    size_t size() { return 0; }

    // TODO: 查询是否为空
    bool empty() { return true; }

private:
    vector<int>         buf_;
    size_t              cap_;
    size_t              head_, tail_, size_;
    mutex               mtx_;
    condition_variable  not_empty_;
    condition_variable  not_full_;
};

// ==================== 测试 ====================
int main() {
    CircularBuffer cb(5);

    // 测试1：单线程基本 push/pop
    cout << "=== Test1: 单线程 ===" << endl;
    cb.push(10); cb.push(20); cb.push(30);
    cout << "push 10,20,30 | size=" << cb.size() << "  (expected 3)" << endl;
    cout << "pop: " << cb.pop() << "  (expected 10)" << endl;
    cout << "pop: " << cb.pop() << "  (expected 20)" << endl;
    cout << "size=" << cb.size() << "  (expected 1)" << endl;

    // 测试2：多线程生产者消费者
    cout << "\n=== Test2: 多线程（1生产者 + 1消费者）===" << endl;
    CircularBuffer cb2(3);
    vector<int> produced = {1,2,3,4,5};
    vector<int> consumed;
    mutex cmtx;

    thread producer([&]() {
        for (int v : produced) {
            cb2.push(v);
            cout << "pushed " << v << endl;
            this_thread::sleep_for(chrono::milliseconds(10));
        }
    });

    thread consumer([&]() {
        for (int i = 0; i < 5; i++) {
            int v = cb2.pop();
            lock_guard<mutex> lk(cmtx);
            consumed.push_back(v);
            cout << "popped " << v << endl;
        }
    });

    producer.join();
    consumer.join();

    cout << "消费顺序: ";
    for (int v : consumed) cout << v << " ";
    cout << endl;
    cout << "(expected 1 2 3 4 5，顺序可能因调度略有差异)" << endl;

    return 0;
}
