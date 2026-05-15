/*
 * 题目：实现线程安全的 shared_ptr — 参考答案
 *
 * 设计要点：
 *   - count_ 存放在堆上（new atomic<int>），多个 SharedPtr 实例共享同一个 count_
 *   - 拷贝时先加计数再复制指针，析构时先减计数再判断释放
 *   - 赋值运算符：先 release 旧资源，再接管新资源（注意自赋值保护）
 *
 * 面试追问：
 * Q1：为什么不用 mutex 而用 atomic？
 * A1：atomic 是无锁操作，依赖 CPU 原子指令（CAS/fetch_add），
 *     性能优于 mutex。对于简单整数计数器，atomic 是标准选择。
 *     但注意：atomic 只保证计数的线程安全，不保证指针本身的线程安全
 *     （多线程同时读写同一个 shared_ptr 对象还是需要外部锁）。
 *
 * Q2：std::shared_ptr 还有哪些细节？
 * A2：
 *   - make_shared：将对象和控制块一次分配，减少内存碎片
 *   - weak_ptr：不增加引用计数，用于打破循环引用
 *   - enable_shared_from_this：在成员函数中安全获取 this 的 shared_ptr
 *
 * Q3：循环引用如何导致内存泄漏？如何解决？
 * A3：A 持有 B 的 shared_ptr，B 持有 A 的 shared_ptr，
 *     两者引用计数都不为 0，永远不释放。
 *     解决：将其中一个改为 weak_ptr。
 */

#include <iostream>
#include <atomic>
using namespace std;

template<typename T>
class SharedPtr {
public:
    explicit SharedPtr(T* ptr = nullptr)
        : ptr_(ptr), count_(ptr ? new atomic<int>(1) : nullptr) {}

    SharedPtr(const SharedPtr<T>& other)
        : ptr_(other.ptr_), count_(other.count_) {
        if (count_) ++(*count_);
    }

    SharedPtr<T>& operator=(const SharedPtr<T>& other) {
        if (this == &other) return *this;
        release();
        ptr_   = other.ptr_;
        count_ = other.count_;
        if (count_) ++(*count_);
        return *this;
    }

    ~SharedPtr() { release(); }

    T& operator*()  const { return *ptr_; }
    T* operator->() const { return ptr_;  }
    T* get()        const { return ptr_;  }
    int use_count() const { return count_ ? count_->load() : 0; }

private:
    T*            ptr_;
    atomic<int>*  count_;

    void release() {
        if (count_ && --(*count_) == 0) {
            delete ptr_;
            delete count_;
        }
        ptr_   = nullptr;
        count_ = nullptr;
    }
};

struct Widget {
    int id;
    Widget(int i) : id(i) { cout << "Widget " << id << " 构造" << endl; }
    ~Widget()              { cout << "Widget " << id << " 析构" << endl; }
    void hello()           { cout << "Widget " << id << " hello()" << endl; }
};

int main() {
    cout << "=== Test1 ===" << endl;
    {
        SharedPtr<Widget> sp(new Widget(1));
        cout << "use_count=" << sp.use_count() << "  (expected 1)" << endl;
        sp->hello();
    }

    cout << "\n=== Test2 ===" << endl;
    {
        SharedPtr<Widget> sp1(new Widget(2));
        {
            SharedPtr<Widget> sp2(sp1);
            cout << "sp1=" << sp1.use_count() << " sp2=" << sp2.use_count()
                 << "  (expected 2 2)" << endl;
        }
        cout << "sp1=" << sp1.use_count() << "  (expected 1)" << endl;
    }

    cout << "\n=== Test3 ===" << endl;
    {
        SharedPtr<Widget> sp1(new Widget(3));
        SharedPtr<Widget> sp2(new Widget(4));
        sp1 = sp2;
        cout << "sp1=" << sp1.use_count() << " sp2=" << sp2.use_count()
             << "  (expected 2 2)" << endl;
    }

    cout << "\n=== Test4 自赋值 ===" << endl;
    {
        SharedPtr<Widget> sp(new Widget(5));
        sp = sp;
        cout << "use_count=" << sp.use_count() << "  (expected 1)" << endl;
    }

    return 0;
}
