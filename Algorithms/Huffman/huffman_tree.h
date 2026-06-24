#pragma once
#ifndef HUFFMAN_TREE_H
#define HUFFMAN_TREE_H

#include <string>
#include <vector>

/**
 * @brief 哈夫曼树节点结构体
 *
 * 用于构建哈夫曼树，每个节点包含：
 * - data: 字符或字节数据
 * - freq: 字符频率（权重）
 * - left/right: 左右子节点指针
 */
struct HuffmanNode {
    std::string data;    // 字符或字节
    int freq;           // 频率（权重）
    HuffmanNode* left;  // 左子树指针
    HuffmanNode* right; // 右子树指针

    /**
     * @brief 构造函数
     * @param d 字符数据
     * @param f 频率值
     */
    HuffmanNode(const std::string& d, int f) : data(d), freq(f), left(nullptr), right(nullptr) {}
};

/**
 * @brief 编码表项结构体
 *
 * 存储字符与对应哈夫曼编码的映射关系
 */
struct CodeTableItem {
    std::string ch;     // 字符
    std::string code;   // 对应的哈夫曼编码
};

/**
 * @brief 最小堆类（手动实现）
 *
 * 用于在构建哈夫曼树时高效获取频率最小的节点
 * 替代STL的priority_queue，符合实验要求
 */
class MinHeap {
private:
    std::vector<HuffmanNode*> heap;  // 堆存储容器

    /**
     * @brief 向上调整堆（插入时使用）
     * @param index 需要调整的节点索引
     */
    void heapifyUp(int index);

    /**
     * @brief 向下调整堆（删除时使用）
     * @param index 需要调整的节点索引
     */
    void heapifyDown(int index);

public:
    /**
     * @brief 插入节点到堆中
     * @param node 哈夫曼树节点指针
     */
    void push(HuffmanNode* node);

    /**
     * @brief 弹出堆顶节点（最小频率）
     * @return 堆顶节点指针
     */
    HuffmanNode* pop();

    /**
     * @brief 获取堆大小
     * @return 堆中元素数量
     */
    int size() const { return heap.size(); }

    /**
     * @brief 判断堆是否为空
     * @return true-空, false-非空
     */
    bool empty() const { return heap.empty(); }

    /**
     * @brief 清空堆
     */
    void clear() { heap.clear(); }
};

#endif // HUFFMAN_TREE_H