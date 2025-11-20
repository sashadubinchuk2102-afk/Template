#pragma once
#include <iostream>
#include <cstring>

template <class T>
class Array
{
private:
    T* data;
    int size;
    int count;
    int grow;

public:
    Array(int size = 0, int grow = 1);
    Array(const Array<T>& other);
    ~Array();

    int GetSize() const { return size; }
    int GetUpperBound() const { return count - 1; }
    bool IsEmpty() const { return count == 0; }

    void SetSize(int newSize, int grow = 1);
    void FreeExtra();
    void RemoveAll();

    T GetAt(int index) const;
    void SetAt(int index, const T& value);

    T& operator[](int index);

    void Add(const T& value);
    void Append(const Array<T>& other);

    Array<T>& operator=(const Array<T>& other);

    T* GetData() const { return data; }

    void InsertAt(int index, const T& value);
    void RemoveAt(int index);
};

template <class T>
Array<T>::Array(int size, int grow)
{
    this->size = size;
    this->grow = grow;
    count = 0;

    data = (size > 0) ? new T[size] : nullptr;
}

template <class T>
Array<T>::Array(const Array<T>& other)
{
    size = other.size;
    count = other.count;
    grow = other.grow;

    if (size > 0)
    {
        data = new T[size];
        for (int i = 0; i < count; i++)
            data[i] = other.data[i];
    }
    else data = nullptr;
}

template <class T>
Array<T>::~Array()
{
    delete[] data;
}

template <class T>
void Array<T>::SetSize(int newSize, int grow)
{
    this->grow = grow;

    if (newSize == size) return;

    T* newData = (newSize > 0) ? new T[newSize] : nullptr;

    int newCount = (newSize < count) ? newSize : count;

    for (int i = 0; i < newCount; i++)
        newData[i] = data[i];

    delete[] data;

    data = newData;
    size = newSize;
    count = newCount;
}

template <class T>
void Array<T>::FreeExtra()
{
    if (count < size)
        SetSize(count, grow);
}

template <class T>
void Array<T>::RemoveAll()
{
    delete[] data;
    data = nullptr;
    size = count = 0;
}

template <class T>
T Array<T>::GetAt(int index) const
{
    return data[index];
}

template <class T>
void Array<T>::SetAt(int index, const T& value)
{
    data[index] = value;
}

template <class T>
T& Array<T>::operator[](int index)
{
    return data[index];
}

template <class T>
void Array<T>::Add(const T& value)
{
    if (count == size)
        SetSize(size + grow, grow);

    data[count++] = value;
}

template <class T>
void Array<T>::Append(const Array<T>& other)
{
    for (int i = 0; i < other.count; i++)
        Add(other.data[i]);
}

template <class T>
Array<T>& Array<T>::operator=(const Array<T>& other)
{
    if (this == &other) return *this;

    SetSize(other.size, other.grow);
    count = other.count;

    for (int i = 0; i < count; i++)
        data[i] = other.data[i];

    return *this;
}

template <class T>
void Array<T>::InsertAt(int index, const T& value)
{
    Add(T());

    for (int i = count - 1; i > index; i--)
        data[i] = data[i - 1];

    data[index] = value;
}

template <class T>
void Array<T>::RemoveAt(int index)
{
    for (int i = index; i < count - 1; i++)
        data[i] = data[i + 1];

    count--;
}
