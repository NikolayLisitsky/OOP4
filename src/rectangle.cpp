#include "../include/rectangle.h"
#include <memory>

template <typename T>
Rectangle<T>::Rectangle() : a(0), b(0) {}

template <typename T>
Rectangle<T>::Rectangle(T width, T height) : a(width), b(height) {}

template <typename T>
Point<T> Rectangle<T>::centroid() const {
    return Point<T>{T(0), T(0)};
}

template <typename T>
double Rectangle<T>::area() const {
    return static_cast<double>(a) * static_cast<double>(b);
}

template <typename T>
std::unique_ptr<std::unique_ptr<Point<T>>[]> Rectangle<T>::getVertices(size_t& count) const {
    count = 4;
    T halfW = a / 2;
    T halfH = b / 2;
    auto verts = std::make_unique<std::unique_ptr<Point<T>>[]>(count);
    verts[0] = std::make_unique<Point<T>>( halfW,  halfH);
    verts[1] = std::make_unique<Point<T>>(-halfW,  halfH);
    verts[2] = std::make_unique<Point<T>>(-halfW, -halfH);
    verts[3] = std::make_unique<Point<T>>( halfW, -halfH);
    return verts;
}

template <typename T>
bool Rectangle<T>::operator==(const Figure<T>& other) const {
    const Rectangle<T>* rect = dynamic_cast<const Rectangle<T>*>(&other);
    return rect && a == rect->a && b == rect->b;
}

template <typename T>
std::unique_ptr<Figure<T>> Rectangle<T>::clone() const {
    return std::make_unique<Rectangle<T>>(*this);
}

template class Rectangle<int>;