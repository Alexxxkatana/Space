#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <cstddef> // std::size_t

template <typename T>
class DynamicArray {
public:
    DynamicArray();
    ~DynamicArray();

    DynamicArray(const DynamicArray& other);
    DynamicArray& operator=(const DynamicArray& other);

    void pushBack(const T& value);
    void popBack();
    std::size_t getSize() const;
    bool isEmpty() const;

    T& operator[](std::size_t index);
    const T& operator[](std::size_t index) const;

    void clear();

private:
    T* data;
    std::size_t size;
    std::size_t capacity;

    void growIfNeeded(std::size_t minCapacity);
};

template <typename T>
DynamicArray<T>::DynamicArray()
    : data(nullptr), size(0), capacity(0) {
}

template <typename T>
DynamicArray<T>::~DynamicArray() {
    delete[] data;
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& other)
    : data(nullptr), size(0), capacity(0) {
    if (other.size > 0) {
        capacity = other.capacity;
        data = new T[capacity];
        size = other.size;
        for (std::size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray& other) {
    if (this != &other) {
        delete[] data;
        capacity = other.capacity;
        data = new T[capacity];
        size = other.size;
        for (std::size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }
    return *this;
}

template <typename T>
void DynamicArray<T>::growIfNeeded(std::size_t minCapacity) {
    if (minCapacity <= capacity) {
        return;
    }
    const std::size_t INITIAL_CAPACITY = 4;
    std::size_t newCapacity = (capacity == 0) ? INITIAL_CAPACITY : capacity * 2;
    if (newCapacity < minCapacity) {
        newCapacity = minCapacity;
    }

    T* newData = new T[newCapacity];
    for (std::size_t i = 0; i < size; ++i) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
}

template <typename T>
void DynamicArray<T>::pushBack(const T& value) {
    growIfNeeded(size + 1);
    data[size] = value;
    ++size;
}

template <typename T>
void DynamicArray<T>::popBack() {
    if (size > 0) {
        --size;
    }
}

template <typename T>
std::size_t DynamicArray<T>::getSize() const {
    return size;
}

template <typename T>
bool DynamicArray<T>::isEmpty() const {
    return size == 0;
}

template <typename T>
T& DynamicArray<T>::operator[](std::size_t index) {
    return data[index];
}

template <typename T>
const T& DynamicArray<T>::operator[](std::size_t index) const {
    return data[index];
}

template <typename T>
void DynamicArray<T>::clear() {
    size = 0;
}

#endif // DYNAMICARRAY_H