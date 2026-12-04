#pragma once
using namespace std;
template <typename T>
PriorityQueue<T>::PriorityQueue() {
    heap = {};
}

template <typename T>
PriorityQueue<T>::~PriorityQueue() {}

template <typename T>
void PriorityQueue<T>::sift_down(int i) {
    int n = heap.size();
    while (2 * i + 1 < n) {
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        int m = i;
        if (l < n && heap[l].second > heap[m].second) {
            m = l;
        }
        if (r < n && heap[r].second > heap[m].second) {
            m = r;
        }
        if (m != i) {
            swap(heap[i], heap[m]);
            i = m;
        } else {
            return;
        }
    }
}

template <typename T>
void PriorityQueue<T>::sift_up(int i) {
    while (i > 0 && heap[i].second > heap[(i - 1) / 2].second) {
        swap(heap[i], heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

template <typename T>
void PriorityQueue<T>::insert(T data, int priority) {
    heap.push_back({data, priority});
    sift_up(heap.size() - 1);
}

template <typename T>
T PriorityQueue<T>::extract() {
    if (heap.empty()) {
        throw "Empty queue";
    }
    T mx = heap[0].first;
    swap(heap[0], heap[heap.size() - 1]);
    heap.pop_back();
    sift_down(0);
    return mx;
}

template <typename T>
void PriorityQueue<T>::delete_max() {
    if (heap.empty()) {
        throw "Empty queue";
    }
    swap(heap[0], heap[heap.size() - 1]);
    heap.pop_back();
    sift_down(0);
}

template <typename T>
T PriorityQueue<T>::get_max() {
    if (heap.empty()) {
        throw "Empty queue";
    }
    return heap[0].first;
}