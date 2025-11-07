#pragma once
#include "figure.h"
#include <memory>

template <typename T>
class Romb : public Figure<T> {
    T d1, d2;

public:
    Romb();
    Romb(T diag1, T diag2);
    Point<T> centroid() const override;
    double area() const override;
    std::unique_ptr<std::unique_ptr<Point<T>>[]> getVertices(size_t& count) const override;
    bool operator==(const Figure<T>& other) const override;
    std::unique_ptr<Figure<T>> clone() const override;
};