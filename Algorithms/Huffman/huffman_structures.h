#pragma once
#include <string>

// 哈夫曼树节点结构
struct HuffmanNode {
    std::string data;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(const std::string& d, int f)
        : data(d), freq(f), left(nullptr), right(nullptr) {}

    // 拷贝构造函数
    HuffmanNode(const HuffmanNode& other)
        : data(other.data), freq(other.freq), left(nullptr), right(nullptr) {}

    // 禁止赋值运算符
    HuffmanNode& operator=(const HuffmanNode&) = delete;
};

// 编码表项结构
struct CodeTableItem {
    std::string data;
    std::string code;
};