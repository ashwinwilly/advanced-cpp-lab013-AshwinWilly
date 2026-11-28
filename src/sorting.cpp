#include "project/sorting.h"

#include <algorithm>
#include <stdexcept>

std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int>& values) {
    std::vector<int> v2=values;
    if(v2.empty()) return v2;
    mergeSortRecursive(v2,0,v2.size()-1);
    return v2;
}

std::vector<int> SortingAlgorithms::quickSort(const std::vector<int>& values) {
    std::vector<int> v2=values;
    if(v2.empty()) return v2;
    quickSortRecursive(v2,0,v2.size()-1);
    return v2;

}

bool SortingAlgorithms::isSorted(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

void SortingAlgorithms::mergeSortRecursive(
    std::vector<int>& values,
    std::size_t left,
    std::size_t right) {

    if (left >= right) {
        return;
    }

    std::size_t mid = left + (right - left) / 2;

    mergeSortRecursive(values, left, mid);
    mergeSortRecursive(values, mid + 1, right);

    merge(values, left, mid, right);
}

void SortingAlgorithms::merge(
    std::vector<int>& values,
    std::size_t left,
    std::size_t mid,
    std::size_t right) {

    std::size_t i = left;
    std::size_t j = mid + 1;
    std::vector<int> temp;

    // Merge both sorted halves
    while (i <= mid && j <= right) {
        if (values[i] <= values[j]) {
            temp.push_back(values[i]);
            i++;
        } else {
            temp.push_back(values[j]);
            j++;
        }
    }

    // Append remaining left elements
    while (i <= mid) {
        temp.push_back(values[i]);
        i++;
    }

    // Append remaining right elements
    while (j <= right) {
        temp.push_back(values[j]);
        j++;
    }

    // Copy merged section back
    for (std::size_t i = left; i <= right; i++) {
        values[i] = temp[i - left];
    }
}
void SortingAlgorithms::quickSortRecursive(
    std::vector<int>& values, int low, int high) {

    if (low >= high) {
        return;
    }

    int pivot = partition(values, low, high);

    quickSortRecursive(values, low, pivot - 1);
    quickSortRecursive(values, pivot + 1, high);
}

int SortingAlgorithms::partition(std::vector<int>& values, int low, int high) {
    int pivot=values[high];
    int i=low-1;

    for(int j=low;j<high;j++){
        if(values[j]<=pivot){
            i++;
            std::swap(values[i],values[j]);

        }
    }
    std::swap(values[i+1], values[high]);
    return i+1;
}
