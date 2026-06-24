#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include "huffman_structures.h"
#include "min_heap.h"
#include "huffman_tool.h"

// 哈夫曼压缩解压缩核心类
class HuffmanCompressor {
private:
    MinHeap minHeap;
    std::vector<CodeTableItem> codeTable;
    std::unordered_map<std::string, std::string> codeMap; // 快速查找表

    // 转义函数：处理特殊字符
    std::string escape(const std::string& str);
    // 反转义函数：还原特殊字符
    std::string unescape(const std::string& str);

    // 递归删除哈夫曼树
    void deleteTree(HuffmanNode* root);
    // 重建哈夫曼树（解压缩时）
    HuffmanNode* rebuildHuffmanTree();
    // 解码字节流
    std::string decodeText(const std::string& byteStream, size_t originalLength, HuffmanNode* root);
    // 写入压缩文件（二进制模式）
    void writeCompressedFile(const std::string& filename, const std::string& encodedText, size_t originalSize);
    // 构建快速查找表
    void buildCodeMap();

public:
    HuffmanCompressor() = default;
    ~HuffmanCompressor() = default;

    // 禁止拷贝和赋值
    HuffmanCompressor(const HuffmanCompressor&) = delete;
    HuffmanCompressor& operator=(const HuffmanCompressor&) = delete;

    // 统计字节频率（支持所有文件类型）
    void countByteFrequency(const std::string& buffer, std::vector<HuffmanNode*>& freqList);
    // 统计GBK字符频率（仅支持GBK编码文本）
    void countCharFrequency(const std::string& buffer, std::vector<HuffmanNode*>& freqList);
    // 构建哈夫曼树
    HuffmanNode* buildHuffmanTree(std::vector<HuffmanNode*>& freqList);
    // 生成编码表（迭代版本，避免栈溢出）
    void generateCodes(HuffmanNode* root, const std::string& code);
    // 获取哈夫曼编码（使用快速查找表）
    std::string getCode(const std::string& data);
    // 获取文件大小
    size_t getFileSize(const std::string& filename);
    // 计算压缩率
    double calculateCompressionRatio(size_t originalSize, size_t compressedSize);
    // 检查文件是否存在
    bool fileExists(const std::string& filename);

    // 压缩主函数
    void compress(const std::string& inputFile, const std::string& outputFile, bool useByteFrequency = true);
    // 解压缩主函数
    void decompress(const std::string& inputFile, const std::string& outputFile);
};