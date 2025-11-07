#pragma once
#include <memory>
#include <cstddef>
#include <stdexcept>

template <typename T>
class Array {
    std::unique_ptr<T[]> data;
    size_t _size = 0;
    size_t _capacity = 0;

    void resize_if_needed();

public:
    Array();
    void push_back(const T& item);
    void push_back(T&& item);
    size_t size() const;
    T& operator[](size_t i);
    const T& operator[](size_t i) const;
    void remove(size_t index);
};