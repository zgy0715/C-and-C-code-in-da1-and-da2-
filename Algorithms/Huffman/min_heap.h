#pragma once
#include <vector>
#include "huffman_structures.h"

// 最小堆类（用于构建哈夫曼树）
class MinHeap {
private:
    std::vector<HuffmanNode*> heap;

    void heapifyUp(size_t index);
    void heapifyDown(size_t index);

public:
    MinHeap() = default;
    ~MinHeap();

    // 禁止拷贝和赋值
    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    void push(HuffmanNode* node);
    HuffmanNode* pop();
    size_t size() const;
    bool empty() const;
    void clear();
};