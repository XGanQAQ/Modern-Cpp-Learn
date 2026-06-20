#include <cassert>
#include <memory>
#include <string>
#include <iostream>
#include <MyVector.h>

// === 测试 1：基础功能（值语义、RAII）===
void test_basic() {
    Vector<int> v;
    assert(v.empty());
    assert(v.size() == 0);

    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    assert(v.size() == 3);
    assert(v[0] == 1);
    assert(v[1] == 2);
    assert(v[2] == 3);

    v.pop_back();
    assert(v.size() == 2);
    assert(v.back() == 2);
    assert(v.front() == 1);

    v.clear();
    assert(v.empty());
    std::cout << "test_basic PASSED\n";
}

// === 测试 2：const 正确性 ===
void test_const() {
    Vector<int> v;
    v.push_back(10);
    v.push_back(20);

    const Vector<int>& cv = v;
    assert(cv[0] == 10);
    assert(cv[1] == 20);
    assert(cv.size() == 2);
    assert(!cv.empty());
    assert(*cv.begin() == 10);
    std::cout << "test_const PASSED\n";
}

// === 测试 3：拷贝构造（值语义）===
void test_copy() {
    Vector<std::string> a;
    a.push_back("hello");
    a.push_back("world");

    Vector<std::string> b = a;   // 拷贝构造
    assert(b.size() == 2);
    assert(b[0] == "hello");

    b[0] = "modified";
    assert(a[0] == "hello");      // a 不受影响——值语义！
    assert(b[0] == "modified");

    std::cout << "test_copy PASSED\n";
}

// === 测试 4：移动语义 ===
void test_move() {
    Vector<std::string> a;
    a.push_back("unique");

    Vector<std::string> b = std::move(a);  // 移动构造
    assert(b.size() == 1);
    assert(b[0] == "unique");
    // a 应处于"空壳"状态
    assert(a.empty());

    b = Vector<std::string>();  // 临时对象 → 移动赋值
    assert(b.empty());
    std::cout << "test_move PASSED\n";
}

// === 测试 5：迭代器 + lambda（STL 兼容）===
void test_iterator() {
    Vector<int> v;
    for (int i = 0; i < 5; ++i) v.push_back(i);

    // lambda + std::find_if
    auto it = std::find_if(v.begin(), v.end(),
        [](int x) { return x == 3; });
    assert(*it == 3);

    // range-based for（需要 begin/end）
    int sum = 0;
    for (int x : v) sum += x;
    assert(sum == 10);

    std::cout << "test_iterator PASSED\n";
}

// === 测试 6：reserve + 扩容 ===
void test_reserve() {
    Vector<int> v;
    v.reserve(100);
    assert(v.capacity() >= 100);
    assert(v.empty());

    for (int i = 0; i < 50; ++i) v.push_back(i);
    assert(v.size() == 50);
    std::cout << "test_reserve PASSED\n";
}

// === 测试 7：emplace_back + 完美转发 ===
struct Point {
    int x, y;
    Point(int a, int b) : x(a), y(b) {}
};

void test_emplace() {
    Vector<Point> points;
    points.emplace_back(3, 4);
    points.emplace_back(5, 6);
    assert(points[0].x == 3);
    assert(points[1].y == 6);
    assert(points.size() == 2);
    std::cout << "test_emplace PASSED\n";
}

int main() {
    test_basic();
    test_const();
    test_copy();
    test_move();
    test_iterator();
    test_reserve();
    test_emplace();
    std::cout << "\n=== ALL TESTS PASSED ===\n";
    return 0;
}