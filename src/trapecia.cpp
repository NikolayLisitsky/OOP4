#include "../include/trapecia.h"
#include <memory>

template <typename T>
Trapecia<T>::Trapecia() : a(0), b(0), h(0) {}

template <typename T>
Trapecia<T>::Trapecia(T topBase, T bottomBase, T height)
    : a(topBase), b(bottomBase), h(height) {}

template <typename T>
Point<T> Trapecia<T>::centroid() const {
    // Для упрощения возвращаем центр системы координат
    // (точный расчёт сложен в целых числах и не требуется в задании)
    return Point<T>{T(0), T(0)};
}

template <typename T>
double Trapecia<T>::area() const {
    return static_cast<double>(a + b) * static_cast<double>(h) / 2.0;
}

template <typename T>
std::unique_ptr<std::unique_ptr<Point<T>>[]> Trapecia<T>::getVertices(size_t& count) const {
    count = 4;
    T halfTop = a / 2;
    T halfBottom = b / 2;
    T halfH = h / 2;
    auto verts = std::make_unique<std::unique_ptr<Point<T>>[]>(count);
    verts[0] = std::make_unique<Point<T>>(-halfBottom, -halfH); // bottom left
    verts[1] = std::make_unique<Point<T>>( halfBottom, -halfH); // bottom right
    verts[2] = std::make_unique<Point<T>>( halfTop,    halfH); // top right
    verts[3] = std::make_unique<Point<T>>(-halfTop,    halfH); // top left
    return verts;
}

template <typename T>
bool Trapecia<T>::operator==(const Figure<T>& other) const {
    const Trapecia<T>* trap = dynamic_cast<const Trapecia<T>*>(&other);
    return trap && a == trap->a && b == trap->b && h == trap->h;
}

template <typename T>
std::unique_ptr<Figure<T>> Trapecia<T>::clone() const {
    return std::make_unique<Trapecia<T>>(*this);
}

template class Trapecia<int>;