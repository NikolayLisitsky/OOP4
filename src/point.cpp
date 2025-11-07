#include "../include/point.h"

template <typename T>
Point<T>::Point() : x(0), y(0) {}

template <typename T>
Point<T>::Point(T x, T y) : x(x), y(y) {}

template <typename T>
bool Point<T>::operator==(const Point& other) const {
    return x == other.x && y == other.y;
}

// Явная инстанциация
template struct Point<int>;