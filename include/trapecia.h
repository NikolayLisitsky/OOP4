#pragma once
#include "figure.h"
#include <memory>

template <typename T>
class Trapecia : public Figure<T> {
    T a, b, h;

public:
    Trapecia();
    Trapecia(T topBase, T bottomBase, T height);
    Point<T> centroid() const override;
    double area() const override;
    std::unique_ptr<std::unique_ptr<Point<T>>[]> getVertices(size_t& count) const override;
    bool operator==(const Figure<T>& other) const override;
    std::unique_ptr<Figure<T>> clone() const override;
};