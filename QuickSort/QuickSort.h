#pragma once

#include <utility>
#include <cstddef>

const int THRESHOLD = 16;

template<typename T, typename Compare>
T& medianOfThree(T* a, T* b, T* c, Compare comp)
{
    if (comp(*a, *b)) {
        if (comp(*b, *c)) return *b;
        return comp(*a, *c) ? *c : *a;
    }
    else {
        if (comp(*a, *c)) return *a;
        return comp(*b, *c) ? *c : *b;
    }
}

template<typename T, typename Compare>
T* partition(T* first, T* last, Compare comp)
{
    T* middle = first + (last - first) / 2;
    T* lastElem = last - 1;

    T& pivotRef = medianOfThree(first, middle, lastElem, comp);
    T pivot = std::move(pivotRef);

    T* left = first;
    T* right = lastElem;

    while (true)
    {
        while (comp(*left, pivot)) ++left;
        while (comp(pivot, *right)) --right;

        if (left >= right)
            return right;

        T tmp = std::move(*left);
        *left = std::move(*right);
        *right = std::move(tmp);

        ++left;
        --right;
    }
}

template<typename T, typename Compare>
void insertionSort(T* first, T* last, Compare comp)
{
    for (T* i = first + 1; i < last; ++i)
    {
        T temp = std::move(*i);
        T* j = i;

        while (j > first && comp(temp, *(j - 1)))
        {
            *j = std::move(*(j - 1));
            --j;
        }

        *j = std::move(temp);
    }
}

template<typename T, typename Compare>
void quickSort(T* first, T* last, Compare comp)
{
    while (last - first >= THRESHOLD)
    {
        T* pivot = partition(first, last, comp);

        std::ptrdiff_t leftSize = pivot - first + 1;
        std::ptrdiff_t rightSize = last - pivot - 1;

        if (leftSize < rightSize)
        {
            quickSort(first, pivot + 1, comp);
            first = pivot + 1;
        }
        else
        {
            quickSort(pivot + 1, last, comp);
            last = pivot + 1;
        }
    }

    insertionSort(first, last, comp);
}

template<typename T, typename Compare>
void sort(T* first, T* last, Compare comp)
{
    if (last - first <= 1)
        return;

    quickSort(first, last, comp);
}
