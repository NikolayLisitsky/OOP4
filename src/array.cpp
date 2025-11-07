#include "../include/array.h"
#include "../include/figure.h"
#include "../include/rectangle.h"
#include "../include/romb.h"
#include "../include/trapecia.h"
#include <memory>


template <typename T>
void Array<T>::resize_if_needed() {
    if (_size >= _capacity) {
        size_t new_cap = (_capacity == 0) ? 1 : _capacity * 2;
        auto new_data = std::make_unique<T[]>(new_cap);
        for (size_t i = 0; i < _size; ++i) {
            new_data[i] = std::move(data[i]);
        }
        data = std::move(new_data);
        _capacity = new_cap;
    }
}

template <typename T>
Array<T>::Array() = default;

template <typename T>
void Array<T>::push_back(const T& item) {
    resize_if_needed();
    data[_size] = item;
    ++_size;
}

template <typename T>
void Array<T>::push_back(T&& item) {
    resize_if_needed();
    data[_size] = std::move(item);
    ++_size;
}

template <typename T>
size_t Array<T>::size() const {
    return _size;
}

template <typename T>
T& Array<T>::operator[](size_t i) {
    if (i >= _size) throw std::out_of_range("Array index out of range");
    return data[i];
}

template <typename T>
const T& Array<T>::operator[](size_t i) const {
    if (i >= _size) throw std::out_of_range("Array index out of range");
    return data[i];
}

template <typename T>
void Array<T>::remove(size_t index) {
    if (index >= _size) throw std::out_of_range("Invalid index");
    for (size_t i = index; i < _size - 1; ++i) {
        data[i] = std::move(data[i + 1]);
    }
    --_size;
}

// Явная инстанциация
template class Array<int>;
template class Array<Rectangle<int>>;
template class Array<Romb<int>>;
template class Array<Trapecia<int>>;
template class Array<std::shared_ptr<Figure<int>>>;