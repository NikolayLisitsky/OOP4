#include "../include/romb.h"
#include <memory>

template <typename T>
Romb<T>::Romb() : d1(0), d2(0) {}

template <typename T>
Romb<T>::Romb(T diag1, T diag2) : d1(diag1), d2(diag2) {}

template <typename T>
Point<T> Romb<T>::centroid() const {
    return Point<T>{T(0), T(0)};
}

template <typename T>
double Romb<T>::area() const {
    return static_cast<double>(d1) * static_cast<double>(d2) / 2.0;
}

template <typename T>
std::unique_ptr<std::unique_ptr<Point<T>>[]> Romb<T>::getVertices(size_t& count) const {
    count = 4;
    T halfD1 = d1 / 2;
    T halfD2 = d2 / 2;
    auto verts = std::make_unique<std::unique_ptr<Point<T>>[]>(count);
    verts[0] = std::make_unique<Point<T>>( halfD1,  0);
    verts[1] = std::make_unique<Point<T>>( 0,  halfD2);
    verts[2] = std::make_unique<Point<T>>(-halfD1,  0);
    verts[3] = std::make_unique<Point<T>>( 0, -halfD2);
    return verts;
}

template <typename T>
bool Romb<T>::operator==(const Figure<T>& other) const {
    const Romb<T>* rh = dynamic_cast<const Romb<T>*>(&other);
    return rh && d1 == rh->d1 && d2 == rh->d2;
}

template <typename T>
std::unique_ptr<Figure<T>> Romb<T>::clone() const {
    return std::make_unique<Romb<T>>(*this);
}

template class Romb<int>;