#pragma once
#include <type_traits>

template <typename T>
struct Point {
    static_assert(std::is_same_v<T, int>, "Only int is supported");

    T x, y;

    Point();
    Point(T x, T y);
    bool operator==(const Point& other) const;
};