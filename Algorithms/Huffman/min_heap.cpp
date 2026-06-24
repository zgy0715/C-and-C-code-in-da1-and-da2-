#include "min_heap.h"
#include <algorithm>
#include <stdexcept>

MinHeap::~MinHeap() {
    clear();
}

void MinHeap::heapifyUp(size_t index) {
    if (index == 0) return;
    size_t parent = (index - 1) / 2;
    if (heap[parent]->freq > heap[index]->freq) {
        std::swap(heap[parent], heap[index]);
        heapifyUp(parent);
    }
}

void MinHeap::heapifyDown(size_t index) {
    size_t left = 2 * index + 1;
    size_t right = 2 * index + 2;
    size_t smallest = index;

    if (left < heap.size() && heap[left]->freq < heap[smallest]->freq)
        smallest = left;
    if (right < heap.size() && heap[right]->freq < heap[smallest]->freq)
        smallest = right;

    if (smallest != index) {
        std::swap(heap[index], heap[smallest]);
        heapifyDown(smallest);
    }
}

void MinHeap::push(HuffmanNode* node) {
    if (!node) throw std::invalid_argument("Cannot push null node");
    heap.push_back(node);
    heapifyUp(heap.size() - 1);
}

HuffmanNode* MinHeap::pop() {
    if (heap.empty()) {
        throw std::runtime_error("Cannot pop from empty heap");
    }
    HuffmanNode* minNode = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) heapifyDown(0);
    return minNode;
}

size_t MinHeap::size() const {
    return heap.size();
}

bool MinHeap::empty() const {
    return heap.empty();
}

void MinHeap::clear() {
    for (auto node : heap) delete node;
    heap.clear();
}