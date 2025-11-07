#pragma once
#include "point.h"
#include <memory>

template <typename T>
class Figure {
    static_assert(std::is_same_v<T, int>, "Only int is supported");

public:
    virtual ~Figure() = default;
    virtual Point<T> centroid() const = 0;
    virtual double area() const = 0;
    virtual std::unique_ptr<std::unique_ptr<Point<T>>[]> getVertices(size_t& count) const = 0;
    virtual bool operator==(const Figure<T>& other) const = 0;
    virtual std::unique_ptr<Figure<T>> clone() const = 0;
    virtual operator double() const { return area(); }
};