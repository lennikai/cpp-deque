#pragma once

#include <deque>

template<class T, class Comp>
std::deque<T> Merge(const std::deque<T>& half1, const std::deque<T>& half2, const Comp& comparator) {
    std::deque<T> res;
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < half1.size() && j < half2.size()) {
        if (comparator(half1[i], half2[j])) {
            res.push_back(half1[i]);
            ++i;
        } else {
            res.push_back(half2[j]);
            ++j;
        }
    }

    while (i < half1.size()) {
        res.push_back(half1[i]);
        ++i;
    }

    while (j < half2.size()) {
        res.push_back(half2[j]);
        ++j;
    }

    return res;
}

template<class T, class Comp>
std::deque<T> MergeSort(const std::deque<T>& src, const Comp& comparator) {
    if (src.size() <= 1) {
        return src;
    }

    const std::size_t mid = src.size() / 2;

    const std::deque<T> left_sorted =
        MergeSort(std::deque<T>(src.begin(), src.begin() + mid), comparator);

    const std::deque<T> right_sorted =
        MergeSort(std::deque<T>(src.begin() + mid, src.end()), comparator);

    return Merge(left_sorted, right_sorted, comparator);
}