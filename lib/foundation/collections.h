#ifndef FLUTTER_LIB_FOUNDATION_COLLECTIONS_H_
#define FLUTTER_LIB_FOUNDATION_COLLECTIONS_H_

#include <vector>
#include <set>
#include <map>
#include <functional>
#include <optional>
#include <algorithm>
#include <cassert>
#include <iostream>

namespace keels {
    template <typename T>
    int64_t defaultCompare(const T& a, const T& b) {
        if (a < b) {
            return -1;
        }
        if (a > b) {
            return 1;
        }
        return 0;
    }

    template <typename T>
    bool setEquals(const std::optional<std::set<T>>& a, const std::optional<std::set<T>>& b) {
        if (!a.has_value() && !b.has_value()) {
            return true; 
        }

        if (!a.has_value() || !b.has_value()) {
            return false; 
        }
        return *a == *b;
    }

    template<typename T>
    bool listEquals(const std::optional<std::vector<T>>& a, const std::optional<std::vector<T>>& b) {
        if (!a.has_value() && !b.has_value()) {
            return true; 
        }

        if (!a.has_value() || !b.has_value()) {
            return false; 
        }
        return *a == *b;
    }

    template<typename T, typename U>
    bool mapEquals(const std::optional<std::map<T, U>>& a, const std::optional<std::map<T, U>>& b) {
        if (!a.has_value() && !b.has_value()) {
            return true; 
        }

        if (!a.has_value() || !b.has_value()) {
            return false; 
        }
        return *a == *b;
    }

    template<typename T>
    int64_t binarySearch(const std::vector<T>& sortedList, const T& value, std::function<bool (const T&, const T&)> comp = std::less<T>()) {
        if (sortedList.empty()) {
            return -1;
        }

        int64_t min = 0, max = sortedList.size();
        while (min < max) {
            int64_t mid = min + ((max - min) >> 1);
            if (comp(sortedList[mid], value)) {
                min = mid + 1;
            } else if (comp(value, sortedList[mid])) {
                max = mid;
            } else {
                return mid;
            }
        }
        return -1;
    }

    template<typename T>
    void insertionSort(
        std::vector<T>& list, 
        std::function<int64_t (const T&, const T&)> compare = defaultCompare<T>, 
        int64_t start = 0, 
        int64_t end = -1
    ) {
        if (end == -1) {
            end = list.size();
        }

        if (start < 0 || start >= end || end > static_cast<int64_t>(list.size())) {
            // TODO replace with throw error
            std::cerr << "Invalid range for insertionSort" << std::endl;
            return;
        }
        for (int64_t pos = start + 1; pos < end; pos++) {
            int64_t min = start;
            int64_t max = pos;
            T element = list[pos];

            while (min < max) {
                int64_t mid = min + ((max - min) >> 1);
                int64_t comparison = compare(element, list[mid]);
                if (comparison < 0) {
                    max = mid;
                } else {
                    min = mid + 1;
                }
            }      
            std::copy_backward(list.begin() + min, list.begin() + pos, list.begin() + pos + 1);
            list[min] = element;
        }
    }


    template<typename T>
    void movingInsertionSort(
        std::vector<T>& list, 
        std::function<int64_t (const T&, const T&)> compare, 
        int64_t start, 
        int64_t end, 
        std::vector<T>& target, 
        int64_t targetOffset
    ) {
        int64_t length = end - start;
        if (length == 0) {
            return;
        }

        int64_t listLength = static_cast<int64_t>(list.size());
        int64_t targetLength = static_cast<int64_t>(target.size());
        if (start < 0 || start >= listLength || end > listLength || targetOffset < 0 || targetOffset + length > targetLength) {
            // TODO replace with throw error
            std::cerr << "Invalid range for movingInsertionSort" << std::endl;
            return;
        }

        target[targetOffset] = list[start];
        for (int64_t i = 1; i < length; i++) {
            T element = list[start + i];
            int64_t min = targetOffset;
            int64_t max = targetOffset + i;
            while (min < max) {
                int64_t mid = min + ((max - min) >> 1);
                if (compare(element, target[mid]) < 0) {
                    max = mid;
                } else {
                    min = mid + 1;
                }
            }
            std::copy_backward(target.begin() + min, target.begin() + targetOffset + i, target.begin() + targetOffset + i + 1);
            target[min] = element;
        }
    }

    template<typename T>
    void merge(
        std::function<int64_t (const T&, const T&)> compare, 
        std::vector<T>& firstList, 
        int64_t firstStart, 
        int64_t firstEnd, 
        std::vector<T>& secondList, 
        int64_t secondStart, 
        int64_t secondEnd, 
        std::vector<T>& target, 
        int64_t targetOffset
    ) {
        assert(firstStart < firstEnd);
        assert(secondStart < secondEnd);

        int64_t firstLength = static_cast<int64_t>(firstList.size());
        int64_t secondLength = static_cast<int64_t>(target.size());
        int64_t targetLength = static_cast<int64_t>(target.size());
        if (firstStart < 0 || firstEnd > firstLength || secondStart < 0 || secondEnd > secondLength || targetOffset < 0 || (targetOffset + (secondEnd - secondStart) + (firstEnd - firstStart)) > targetLength) {
            // TODO replace with throw error
            std::cerr << "Invalid range for merge" << std::endl;
            return;
        }

        int64_t cursor1 = firstStart;
        int64_t cursor2 = secondStart;

        T firstElement = firstList[cursor1++];
        T secondElement = secondList[cursor2++];
        while (true) {
            if (compare(firstElement, secondElement) <= 0) {
                target[targetOffset++] = firstElement;
                if (cursor1 == firstEnd) {
                    // Flushing second list after loop.
                    break;
                }
                firstElement = firstList[cursor1++];
            } else {
                target[targetOffset++] = secondElement;
                if (cursor2 != secondEnd) {
                    secondElement = secondList[cursor2++];
                    continue;
                }

                target[targetOffset++] = firstElement;                
                std::copy_backward(firstList.begin() + cursor1, firstList.begin() + firstEnd, target.begin() + targetOffset + (firstEnd - cursor1));
                return;
            }
        }

        target[targetOffset++] = secondElement;
        std::copy_backward(secondList.begin() + cursor2, secondList.begin() + secondEnd, target.begin() + targetOffset + (secondEnd - cursor2));

    }

    template<typename T>
    void mergeSortHandler(
        std::vector<T>& list, 
        std::function<int64_t (const T&, const T&)> compare, 
        int64_t start, 
        int64_t end, 
        std::vector<T>& target, 
        int64_t targetOffset
    ) {
        int64_t listLength = static_cast<int64_t>(list.size());
        int64_t targetLength = static_cast<int64_t>(target.size());
        if (start < 0 || end > listLength || targetOffset + (end - start) > targetLength) {
            // TODO replace with throw error
            std::cerr << "Invalid range for mergeSortHandler" << std::endl;
            return;
        }

        int64_t length = end - start;
        if (length < 32) {
            movingInsertionSort<T>(list, compare, start, end, target, targetOffset);
            return;
        }
        int64_t middle = start + (length >> 1);
        int64_t firstLength = middle - start;
        int64_t secondLength = end - middle;
        int64_t targetMiddle = targetOffset + firstLength;

        mergeSortHandler(list, compare, middle, end, target, targetMiddle);
        mergeSortHandler(list, compare, start, middle, list, middle);
        merge(
            compare, 
            list, 
            middle, 
            middle + firstLength, 
            target, 
            targetMiddle, 
            targetMiddle + secondLength, 
            target, 
            targetOffset
        );
    }

    template<typename T>
    void mergeSort(
        std::vector<T>& list, 
        int64_t start = 0, 
        int64_t end = -1, 
        std::function<int64_t(const T&, const T&)> compare = defaultCompare<T>
    ) {
        if (end == -1) {
            end = list.size();
        }

        if (start < 0 || end > static_cast<int64_t>(list.size())) {
            // TODO replace with throw error
            std::cerr << "Invalid range for mergeSort" << std::endl;
            return;
        }

        int64_t length = end - start;
        if (end - start < 2) {
            return;
        }
        if (length < 32)  {
            insertionSort<T>(list, compare, start, end);
            return;
        }
        int64_t middle = start + ((end - start) >> 1);
        int64_t firstLength = middle - start;
        int64_t secondLength = end - middle;

        std::vector<T> scratchSpace(secondLength, list[start]);
        mergeSortHandler<T>(list, compare, middle, end, scratchSpace, 0);
        int64_t firstTarget = end - firstLength;
        mergeSortHandler<T>(list, compare, start, middle, list, firstTarget);
        merge<T>(compare, list, firstTarget, end, scratchSpace, 0, secondLength, list, start);
    }
}

#endif // FLUTTER_LIB_FOUNDATION_COLLECTIONS_H_