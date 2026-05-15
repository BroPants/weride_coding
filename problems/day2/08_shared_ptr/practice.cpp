/*
 * 题目：实现线程安全的 shared_ptr（文远知行技术面真题）
 *
 * 要求：
 *   1. 支持裸指针构造
 *   2. 支持拷贝构造和拷贝赋值（引用计数 +1）
 *   3. 析构时引用计数 -1，降为 0 时释放资源
 *   4. 线程安全：引用计数的增减必须是原子操作
 *   5. 支持 operator*  和 operator->
 *   6. 支持 use_count() 查询当前引用数
 *
 * 核心考点：
 *   - RAII 思想：资源获取即初始化，析构保证释放
 *   - atomic<int> 保证线程安全（无锁）
 *   - 自赋值保护（if (this != &other)）
 *   - 控制块（ControlBlock）设计模式
 *
 * 模板参数 T：管理任意类型指针
 */

#include <iostream>
#include <atomic>
#include <stdexcept>
using namespace std;

template<typename T>
class SharedPtr {
public:
    // TODO: 构造函数（接受裸指针，默认 nullptr）
    explicit SharedPtr(T* ptr = nullptr) {}

    // TODO: 拷贝构造函数
    SharedPtr(const SharedPtr<T>& other) {}

    // TODO: 拷贝赋值运算符
    SharedPtr<T>& operator=(const SharedPtr<T>& other) {
        return *this;
    }

    // TODO: 析构函数
    ~SharedPtr() {}

    // TODO: 解引用
    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }

    // TODO: 获取引用计数
    int use_count() const { return 0; }

    // TODO: 获取裸指针
    T* get() const { return ptr_; }

private:
    T*             ptr_;    // 管理的原始指针
    atomic<int>*   count_;  // 引用计数（堆上分配）

    // TODO: 辅助函数：释放资源（引用计数-1，为0时 delete）
    void release() {}
};

// ==================== 测试 ====================
struct Widget {
    int id;
    Widget(int i) : id(i) { cout << "Widget " << id << " 构造" << endl; }
    ~Widget()              { cout << "Widget " << id << " 析构" << endl; }
    void hello()           { cout << "Widget " << id << " hello()" << endl; }
};

int main() {
    // 测试1：基本构造和析构
    cout << "=== Test1: 基本生命周期 ===" << endl;
    {
        SharedPtr<Widget> sp(new Widget(1));
        cout << "use_count = " << sp.use_count() << "  (expected 1)" << endl;
        sp->hello();
    }
    cout << "(Widget 1 应已析构)" << endl;

    // 测试2：拷贝构造
    cout << "\n=== Test2: 拷贝构造 ===" << endl;
    {
        SharedPtr<Widget> sp1(new Widget(2));
        {
            SharedPtr<Widget> sp2(sp1);
            cout << "sp1 use_count = " << sp1.use_count() << "  (expected 2)" << endl;
            cout << "sp2 use_count = " << sp2.use_count() << "  (expected 2)" << endl;
        }
        cout << "sp1 use_count = " << sp1.use_count() << "  (expected 1, sp2已销毁)" << endl;
    }
    cout << "(Widget 2 应已析构)" << endl;

    // 测试3：赋值操作符
    cout << "\n=== Test3: 赋值操作符 ===" << endl;
    {
        SharedPtr<Widget> sp1(new Widget(3));
        SharedPtr<Widget> sp2(new Widget(4));
        cout << "赋值前 sp1 use_count=" << sp1.use_count()
             << " sp2 use_count=" << sp2.use_count() << endl;
        sp1 = sp2;  // Widget 3 应被析构
        cout << "赋值后 sp1 use_count=" << sp1.use_count()
             << " sp2 use_count=" << sp2.use_count()
             << "  (两者都 expected 2)" << endl;
    }

    // 测试4：自赋值
    cout << "\n=== Test4: 自赋值 ===" << endl;
    {
        SharedPtr<Widget> sp(new Widget(5));
        sp = sp;  // 不应崩溃，不应双重释放
        cout << "自赋值后 use_count=" << sp.use_count() << "  (expected 1)" << endl;
    }

    return 0;
}
