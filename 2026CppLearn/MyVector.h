#pragma once

template<typename T>
class Vector {
public:
	// 构造/析构
	Vector();                              // 默认构造
	explicit Vector(size_t n);             // 构造 n 个默认元素
	Vector(const Vector& other);           // 拷贝构造
	Vector(Vector&& other) noexcept;       // 移动构造
	Vector& operator=(const Vector& other); // 拷贝赋值
	Vector& operator=(Vector&& other) noexcept; // 移动赋值
	~Vector();                             // 析构

	// 容量
	size_t size() const;
	size_t capacity() const;
	bool empty() const;
	void reserve(size_t new_cap);          // 预分配

	// 访问
	T& operator[](size_t i);
	const T& operator[](size_t i) const;   // const 重载
	T& front();
	const T& front() const;
	T& back();
	const T& back() const;

	// 修改
	void push_back(const T& value);
	void push_back(T&& value);             // 右值版本
	template<typename... Args>
	T& emplace_back(Args&&... args);       // 完美转发
	void pop_back();
	void clear();

	// 迭代器
	T* begin();
	const T* begin() const;
	T* end();
	const T* end() const;
};