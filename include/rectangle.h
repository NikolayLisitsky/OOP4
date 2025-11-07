#pragma once
#include "figure.h"
#include <memory>

template <typename T>
class Rectangle : public Figure<T> {
    T a, b;

public:
    Rectangle();
    Rectangle(T width, T height);
    Point<T> centroid() const override;
    double area() const override;
    std::unique_ptr<std::unique_ptr<Point<T>>[]> getVertices(size_t& count) const override;
    bool operator==(const Figure<T>& other) const override;
    std::unique_ptr<Figure<T>> clone() const override;
};