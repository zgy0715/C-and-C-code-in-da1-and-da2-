#include "huffman_tree.h"
#include <algorithm>

/**
 * @brief 向上调整堆（维护最小堆性质）
 *
 * 当插入新节点时，从该节点开始向上与父节点比较，
 * 如果比父节点小则交换，直到满足最小堆性质
 */
void MinHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        // 如果当前节点频率大于等于父节点，堆性质满足，退出循环
        if (heap[index]->freq >= heap[parent]->freq) break;

        // 否则交换当前节点与父节点
        std::swap(heap[index], heap[parent]);
        index = parent;  // 继续向上检查
    }
}

/**
 * @brief 向下调整堆（维护最小堆性质）
 *
 * 当删除堆顶节点时，将最后一个节点移到堆顶，
 * 然后向下调整，与较小的子节点交换，直到满足最小堆性质
 */
void MinHeap::heapifyDown(int index) {
    int size = heap.size();
    while (true) {
        int left = 2 * index + 1;   // 左子节点索引
        int right = 2 * index + 2;  // 右子节点索引
        int smallest = index;       // 假设当前节点最小

        // 检查左子节点是否存在且是否比当前节点小
        if (left < size && heap[left]->freq < heap[smallest]->freq)
            smallest = left;

        // 检查右子节点是否存在且是否比当前节点小
        if (right < size && heap[right]->freq < heap[smallest]->freq)
            smallest = right;

        // 如果当前节点已经是最小的，堆性质满足，退出循环
        if (smallest == index) break;

        // 否则与最小的子节点交换
        std::swap(heap[index], heap[smallest]);
        index = smallest;  // 继续向下检查
    }
}

/**
 * @brief 插入节点到最小堆
 *
 * 将新节点插入到堆的末尾，然后向上调整维护堆性质
 */
void MinHeap::push(HuffmanNode* node) {
    heap.push_back(node);          // 插入到末尾
    heapifyUp(heap.size() - 1);    // 向上调整
}

/**
 * @brief 弹出堆顶节点（最小频率节点）
 *
 * 将堆顶节点与最后一个节点交换，弹出原堆顶，
 * 然后从新的堆顶开始向下调整维护堆性质
 */
HuffmanNode* MinHeap::pop() {
    if (heap.empty()) return nullptr;

    HuffmanNode* minNode = heap[0];  // 保存堆顶节点
    heap[0] = heap.back();           // 将最后一个节点移到堆顶
    heap.pop_back();                 // 删除最后一个节点

    // 如果堆非空，向下调整堆
    if (!heap.empty()) heapifyDown(0);

    return minNode;  // 返回原堆顶节点
}