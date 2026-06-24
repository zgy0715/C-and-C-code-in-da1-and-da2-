#include "huffman_compressor.h"
#include <fstream>
#include <iostream>
#include <bitset>
#include <stdexcept>
#include <algorithm>
#include <stack>
#include <cmath>

using namespace std;

/**
 * @brief 统计字节频率（适用于所有文件类型）
 * @param buffer 输入文件的字节缓冲区
 * @param freqList 输出参数，存储频率统计结果的节点列表
 * @details 遍历缓冲区中的每个字节，统计256种可能的字节值出现的频率
 */
void HuffmanCompressor::countByteFrequency(const string& buffer, vector<HuffmanNode*>& freqList) {
    int freq[256] = { 0 };  // 初始化256个字节值的频率数组

    // 遍历缓冲区中的每个字节，统计频率
    for (size_t i = 0; i < buffer.size(); ++i) {
        unsigned char byte = static_cast<unsigned char>(buffer[i]);
        freq[byte]++;
    }

    // 将频率统计结果转换为哈夫曼节点
    for (int i = 0; i < 256; ++i) {
        if (freq[i] > 0) {
            string str(1, static_cast<char>(i));  // 将字节值转换为字符串
            freqList.push_back(new HuffmanNode(str, freq[i]));  // 创建新节点
        }
    }
}

/**
 * @brief 统计字符频率（适用于GBK编码的中文文本）
 * @param buffer 输入文件的字节缓冲区
 * @param freqList 输出参数，存储频率统计结果的节点列表
 * @details 根据GBK编码规则识别中文字符，统计每个字符（可能为单字节或多字节）的频率
 */
void HuffmanCompressor::countCharFrequency(const string& buffer, vector<HuffmanNode*>& freqList) {
    unordered_map<string, int> freqMap;  // 使用哈希表存储字符频率
    const char* p = buffer.c_str();      // 获取缓冲区指针

    // 遍历缓冲区，按字符长度逐步处理
    while (p - buffer.c_str() < static_cast<long long>(buffer.size())) {
        size_t len = char_length(p, buffer);  // 获取当前字符的字节长度
        string ch(p, len);                    // 提取字符
        freqMap[ch]++;                        // 更新频率计数
        p += len;                             // 移动到下一个字符
    }

    // 将频率统计结果转换为哈夫曼节点
    for (const auto& pair : freqMap) {
        freqList.push_back(new HuffmanNode(pair.first, pair.second));
    }
}

/**
 * @brief 构建哈夫曼树
 * @param freqList 频率节点列表
 * @return 哈夫曼树的根节点
 * @details 使用最小堆构建哈夫曼树，频率较低的节点在底层
 */
HuffmanNode* HuffmanCompressor::buildHuffmanTree(vector<HuffmanNode*>& freqList) {
    minHeap.clear();  // 清空最小堆

    // 将所有频率节点加入最小堆
    for (auto node : freqList) {
        minHeap.push(node);
    }

    // 循环合并节点，直到堆中只剩一个节点（根节点）
    while (minHeap.size() > 1) {
        // 弹出两个频率最小的节点
        HuffmanNode* left = minHeap.pop();
        HuffmanNode* right = minHeap.pop();

        // 创建新的父节点，频率为左右子节点频率之和
        HuffmanNode* parent = new HuffmanNode("", left->freq + right->freq);
        parent->left = left;
        parent->right = right;

        // 将新节点加入堆中
        minHeap.push(parent);
    }

    // 返回哈夫曼树的根节点
    return minHeap.pop();
}

/**
 * @brief 生成哈夫曼编码表（使用迭代方法避免递归栈溢出）
 * @param root 哈夫曼树的根节点
 * @param code 当前路径的编码（递归参数，但在此迭代实现中未使用）
 * @details 使用栈模拟深度优先遍历，为每个叶子节点生成对应的哈夫曼编码
 */
void HuffmanCompressor::generateCodes(HuffmanNode* root, const string& code) {
    if (!root) return;  // 空树检查

    // 使用栈进行迭代遍历，避免递归深度过大
    stack<pair<HuffmanNode*, string>> stk;
    stk.push({ root, "" });  // 初始状态：根节点和空编码
    codeTable.clear();       // 清空编码表

    // 栈不为空时循环处理
    while (!stk.empty()) {
        // 获取栈顶元素并弹出
        auto topElem = stk.top();  // 先取栈顶元素
        stk.pop();                 // 再弹出

        HuffmanNode* node = topElem.first;     // 当前节点
        string currentCode = topElem.second;   // 当前编码路径

        // 如果是叶子节点（没有子节点），则记录编码
        if (!node->left && !node->right) {
            CodeTableItem item;
            item.data = node->data;      // 字符数据
            item.code = currentCode;     // 哈夫曼编码
            codeTable.push_back(item);   // 添加到编码表
        }
        else {
            // 如果有右子节点，将"1"路径入栈
            if (node->right) stk.push({ node->right, currentCode + "1" });
            // 如果有左子节点，将"0"路径入栈
            if (node->left) stk.push({ node->left, currentCode + "0" });
        }
    }

    // 构建快速查找表以提高编码效率
    buildCodeMap();
}

/**
 * @brief 构建编码快速查找表
 * @details 将编码表转换为哈希映射，便于快速查找字符对应的哈夫曼编码
 */
void HuffmanCompressor::buildCodeMap() {
    codeMap.clear();  // 清空现有映射

    // 遍历编码表，构建字符到编码的映射
    for (const auto& item : codeTable) {
        codeMap[item.data] = item.code;
    }
}

/**
 * @brief 转义特殊字符
 * @param str 原始字符串
 * @return 转义后的字符串
 * @details 对特殊字符（如换行符、制表符等）进行转义，以便在文件中安全存储
 */
string HuffmanCompressor::escape(const string& str) {
    string result;

    // 遍历字符串中的每个字符
    for (char c : str) {
        switch (c) {
        case '\\': result += "\\\\"; break;  // 反斜杠转义
        case '\n': result += "\\n"; break;   // 换行符转义
        case '\r': result += "\\r"; break;   // 回车符转义
        case '\t': result += "\\t"; break;   // 制表符转义
        case ':': result += "\\:"; break;    // 冒号转义（编码表分隔符）
        default:
            // 处理非ASCII字符（如中文字符）
            if (static_cast<unsigned char>(c) >= 0x80) {
                result += byteToHexEscape(static_cast<unsigned char>(c));
            }
            else {
                result += c;  // ASCII字符直接保留
            }
            break;
        }
    }
    return result;
}

/**
 * @brief 反转义特殊字符
 * @param str 转义后的字符串
 * @return 原始字符串
 * @details 将转义字符恢复为原始字符
 */
string HuffmanCompressor::unescape(const string& str) {
    string result;

    // 遍历字符串，处理转义序列
    for (size_t i = 0; i < str.size(); ++i) {
        // 检测到转义字符
        if (str[i] == '\\' && i + 1 < str.size()) {
            switch (str[i + 1]) {
            case '\\': result += '\\'; i++; break;  // 反斜杠
            case 'n': result += '\n'; i++; break;   // 换行符
            case 'r': result += '\r'; i++; break;   // 回车符
            case 't': result += '\t'; i++; break;   // 制表符
            case ':': result += ':'; i++; break;    // 冒号
            case 'x':  // 十六进制转义序列（如\xD6）
                if (i + 3 < str.size()) {
                    string hexStr = str.substr(i, 4);  // 提取4字符转义序列
                    result += static_cast<char>(hexEscapeToByte(hexStr));
                    i += 3;  // 跳过已处理的字符
                }
                else {
                    result += str[i];  // 格式错误，保留原字符
                }
                break;
            default:
                result += str[i];  // 未知转义序列，保留原字符
                break;
            }
        }
        else {
            result += str[i];  // 普通字符直接保留
        }
    }
    return result;
}

/**
 * @brief 获取字符的哈夫曼编码
 * @param data 要查询的字符数据
 * @return 对应的哈夫曼编码，如果未找到则返回空字符串
 */
string HuffmanCompressor::getCode(const string& data) {
    auto it = codeMap.find(data);
    return it != codeMap.end() ? it->second : "";
}

/**
 * @brief 写入压缩文件
 * @param filename 输出文件名
 * @param encodedText 编码后的比特流（01字符串）
 * @param originalSize 原始编码长度（比特数）
 * @details 将编码表、编码长度和压缩数据写入二进制文件
 */
void HuffmanCompressor::writeCompressedFile(const string& filename, const string& encodedText, size_t originalSize) {
    ofstream outFile(filename, ios::binary);
    if (!outFile) throw runtime_error("无法打开输出文件: " + filename);

    // 1. 写入编码表（每行格式：转义字符:编码）
    for (const auto& item : codeTable) {
        string escapedData = escape(item.data);  // 转义字符数据
        string line = escapedData + ":" + item.code + "\n";
        outFile.write(line.c_str(), line.size());
    }

    // 2. 写入编码表结束标记
    string endHeader = "END_HEADER\n";
    outFile.write(endHeader.c_str(), endHeader.size());

    // 3. 写入原始编码长度（比特数）
    string sizeStr = to_string(originalSize) + "\n";
    outFile.write(sizeStr.c_str(), sizeStr.size());

    // 4. 将01字符串转换为字节流
    string byteStream;
    char buffer = 0;        // 当前字节缓冲区
    int bitsInBuffer = 0;   // 缓冲区中已存储的比特数

    // 遍历01字符串，每8位组成一个字节
    for (char bit : encodedText) {
        buffer = (buffer << 1) | (bit == '1');  // 左移并添加新比特
        ++bitsInBuffer;

        // 缓冲区满（8位），写入字节流
        if (bitsInBuffer == 8) {
            byteStream += buffer;
            buffer = 0;
            bitsInBuffer = 0;
        }
    }

    // 处理剩余的比特（不足8位）
    if (bitsInBuffer > 0) {
        buffer <<= (8 - bitsInBuffer);  // 左移对齐
        byteStream += buffer;
    }

    // 5. 写入压缩数据
    outFile.write(byteStream.c_str(), byteStream.size());
    outFile.close();
}

/**
 * @brief 递归删除哈夫曼树
 * @param root 要删除的树的根节点
 * @details 后序遍历删除所有节点，避免内存泄漏
 */
void HuffmanCompressor::deleteTree(HuffmanNode* root) {
    if (root) {
        deleteTree(root->left);   // 递归删除左子树
        deleteTree(root->right);  // 递归删除右子树
        delete root;              // 删除当前节点
    }
}

/**
 * @brief 重建哈夫曼树（用于解压缩）
 * @return 重建的哈夫曼树的根节点
 * @details 根据编码表重建哈夫曼树结构，用于解码过程
 */
HuffmanNode* HuffmanCompressor::rebuildHuffmanTree() {
    HuffmanNode* root = new HuffmanNode("", 0);  // 创建根节点

    // 遍历编码表中的每个条目
    for (const auto& item : codeTable) {
        HuffmanNode* current = root;     // 从根节点开始
        const string& code = item.code;  // 当前字符的编码

        // 根据编码路径构建树结构
        for (char bit : code) {
            if (bit == '0') {
                // 向左路径
                if (!current->left) current->left = new HuffmanNode("", 0);
                current = current->left;
            }
            else {
                // 向右路径
                if (!current->right) current->right = new HuffmanNode("", 0);
                current = current->right;
            }
        }

        // 在路径终点设置字符数据
        current->data = item.data;
    }
    return root;
}

/**
 * @brief 解码字节流
 * @param byteStream 压缩的字节流
 * @param originalLength 原始编码长度（比特数）
 * @param root 哈夫曼树的根节点
 * @return 解码后的原始文本
 * @details 将字节流转换为比特流，然后根据哈夫曼树进行解码
 */
string HuffmanCompressor::decodeText(const string& byteStream, size_t originalLength, HuffmanNode* root) {
    // 1. 将字节流转换为01比特流
    string bitStream;
    for (unsigned char c : byteStream) {
        bitStream += bitset<8>(c).to_string();  // 每个字节转换为8位二进制字符串
    }

    // 2. 截取有效比特（可能最后一个字节未满8位）
    if (bitStream.size() > originalLength) {
        bitStream = bitStream.substr(0, originalLength);
    }

    // 3. 使用哈夫曼树解码比特流
    string result;
    HuffmanNode* current = root;  // 从根节点开始

    for (char bit : bitStream) {
        // 根据当前比特选择路径
        if (bit == '0') current = current->left;
        else current = current->right;

        // 检查路径是否有效
        if (!current) throw runtime_error("无效的哈夫曼编码，解码错误");

        // 到达叶子节点，找到对应字符
        if (current->left == nullptr && current->right == nullptr) {
            result += current->data;  // 添加解码字符
            current = root;           // 重置到根节点，继续解码下一个字符
        }
    }
    return result;
}

/**
 * @brief 获取文件大小
 * @param filename 文件名
 * @return 文件大小（字节数）
 */
size_t HuffmanCompressor::getFileSize(const string& filename) {
    ifstream file(filename, ios::binary | ios::ate);  // 以二进制模式打开，定位到文件末尾
    if (!file) throw runtime_error("无法获取文件大小: " + filename);
    return static_cast<size_t>(file.tellg());  // 获取文件大小
}

/**
 * @brief 计算压缩率
 * @param originalSize 原始文件大小
 * @param compressedSize 压缩后文件大小
 * @return 压缩率百分比（保留两位小数）
 */
double HuffmanCompressor::calculateCompressionRatio(size_t originalSize, size_t compressedSize) {
    if (originalSize == 0 || compressedSize >= originalSize) {
        return 0.0;  // 无效压缩或压缩后文件更大
    }
    // 计算压缩率：(原始大小-压缩大小)/原始大小 * 100%
    return round(((double)(originalSize - compressedSize) / originalSize) * 10000) / 100.0;
}

/**
 * @brief 检查文件是否存在
 * @param filename 文件名
 * @return 文件是否存在
 */
bool HuffmanCompressor::fileExists(const string& filename) {
    ifstream file(filename);
    return file.good();
}

/**
 * @brief 压缩主函数
 * @param inputFile 输入文件名
 * @param outputFile 输出文件名
 * @param useByteFrequency 是否使用字节频率模式（true：字节模式，false：字符模式）
 * @details 完整的哈夫曼压缩流程：读取文件、统计频率、构建哈夫曼树、生成编码、压缩数据、写入文件
 */
void HuffmanCompressor::compress(const string& inputFile, const string& outputFile, bool useByteFrequency) {
    // 1. 输入验证和文件读取
    if (!fileExists(inputFile)) {
        throw runtime_error("输入文件不存在: " + inputFile);
    }

    size_t originalFileSize = getFileSize(inputFile);
    if (originalFileSize == 0) throw runtime_error("原始文件为空或无法访问: " + inputFile);

    // 读取整个文件到内存缓冲区
    ifstream file(inputFile, ios::binary);
    if (!file) throw runtime_error("无法打开输入文件: " + inputFile);
    file.seekg(0, ios::end);
    size_t fileSize = static_cast<size_t>(file.tellg());
    file.seekg(0, ios::beg);
    string buffer(fileSize, '\0');
    file.read(&buffer[0], fileSize);
    file.close();

    // 2. 初始化数据结构
    codeTable.clear();
    codeMap.clear();

    // 3. 统计频率
    vector<HuffmanNode*> freqList;
    if (useByteFrequency) {
        countByteFrequency(buffer, freqList);  // 字节频率统计
    }
    else {
        countCharFrequency(buffer, freqList);  // 字符频率统计
    }

    // 4. 构建哈夫曼树和编码表
    HuffmanNode* root = buildHuffmanTree(freqList);
    generateCodes(root, "");

    // 5. 编码原始数据
    string encodedText;
    if (useByteFrequency) {
        // 字节模式：逐个字节编码
        for (char c : buffer) {
            encodedText += getCode(string(1, c));
        }
    }
    else {
        // 字符模式：按字符长度编码
        const char* p = buffer.c_str();
        while (p - buffer.c_str() < static_cast<long long>(buffer.size())) {
            size_t len = char_length(p, buffer);
            encodedText += getCode(string(p, len));
            p += len;
        }
    }

    // 6. 写入压缩文件
    writeCompressedFile(outputFile, encodedText, encodedText.length());

    // 7. 计算和显示压缩结果
    size_t compressedFileSize = getFileSize(outputFile);
    double compressionRatio = calculateCompressionRatio(originalFileSize, compressedFileSize);

    // 8. 清理内存
    deleteTree(root);
    freqList.clear();  // 注意：节点已在deleteTree中释放，这里只需清空向量

    // 9. 输出压缩信息
    cout << "压缩完成: " << inputFile << " -> " << outputFile << endl;
    cout << "原始大小: " << originalFileSize << " 字节" << endl;
    cout << "压缩后大小: " << compressedFileSize << " 字节" << endl;
    cout << "编码后比特流长度: " << encodedText.length() << " 位" << endl;
    if (compressedFileSize < originalFileSize) {
        cout << "压缩率: " << compressionRatio << "%" << endl;
        cout << "节省空间: " << (originalFileSize - compressedFileSize) << " 字节" << endl;
    }
    else {
        cout << "压缩率: 0.00%（文件太小，编码表反而使压缩文件变大）" << endl;
        cout << "节省空间: 0 字节（压缩后文件更大）" << endl;
    }
    cout << "注意：压缩文件是二进制格式，不要用文本编辑器直接打开！" << endl;
    cout << "----------------------------------------" << endl;
}

/**
 * @brief 解压缩主函数
 * @param inputFile 输入压缩文件名
 * @param outputFile 输出解压文件名
 * @details 完整的哈夫曼解压缩流程：读取压缩文件、解析编码表、重建哈夫曼树、解码数据、写入文件
 */
void HuffmanCompressor::decompress(const string& inputFile, const string& outputFile) {
    // 1. 输入验证和文件读取
    if (!fileExists(inputFile)) {
        throw runtime_error("输入文件不存在: " + inputFile);
    }

    // 读取整个压缩文件到内存
    ifstream file(inputFile, ios::binary);
    if (!file) throw runtime_error("无法打开输入文件: " + inputFile);
    file.seekg(0, ios::end);
    size_t fileSize = static_cast<size_t>(file.tellg());
    file.seekg(0, ios::beg);
    string buffer(fileSize, '\0');
    file.read(&buffer[0], fileSize);
    file.close();

    // 2. 初始化数据结构
    size_t pos = 0;
    codeTable.clear();
    codeMap.clear();

    // 3. 解析编码表
    while (pos < buffer.size()) {
        // 读取一行
        size_t lineEnd = buffer.find('\n', pos);
        if (lineEnd == string::npos) break;

        string line = buffer.substr(pos, lineEnd - pos);
        pos = lineEnd + 1;
        line = trimTrailingCR(line);  // 去除可能的回车符

        // 检查编码表结束标记
        if (line == "END_HEADER") break;

        // 解析"字符:编码"格式
        size_t colonPos = line.find(':');
        if (colonPos == string::npos || colonPos == 0 || colonPos == line.size() - 1) {
            continue;  // 格式错误，跳过
        }

        string escapedData = line.substr(0, colonPos);  // 转义后的字符数据
        string code = line.substr(colonPos + 1);        // 哈夫曼编码

        // 反转义得到原始字符数据
        CodeTableItem item;
        item.data = unescape(escapedData);
        item.code = code;
        codeTable.push_back(item);
    }

    // 4. 解析原始编码长度
    size_t sizeEnd = buffer.find('\n', pos);
    if (sizeEnd == string::npos) throw runtime_error("压缩文件格式错误：缺少编码长度");
    string sizeStr = buffer.substr(pos, sizeEnd - pos);
    sizeStr = trimTrailingCR(sizeStr);
    size_t originalLength = 0;
    try {
        originalLength = stoul(sizeStr);  // 转换为无符号长整型
    }
    catch (...) {
        throw runtime_error("压缩文件格式错误：编码长度无效");
    }
    pos = sizeEnd + 1;

    // 5. 提取压缩数据
    if (pos >= buffer.size()) throw runtime_error("压缩文件格式错误：无压缩数据");
    string byteStream = buffer.substr(pos);

    // 6. 重建哈夫曼树并解码
    HuffmanNode* root = rebuildHuffmanTree();
    string decodedText = decodeText(byteStream, originalLength, root);

    // 7. 写入解压文件
    ofstream outFile(outputFile, ios::binary);
    if (!outFile) throw runtime_error("无法打开输出文件: " + outputFile);
    outFile.write(decodedText.c_str(), decodedText.size());
    outFile.close();

    // 8. 验证和清理
    size_t decompressedSize = getFileSize(outputFile);
    deleteTree(root);

    // 9. 输出解压信息
    cout << "解压缩完成: " << inputFile << " -> " << outputFile << endl;
    cout << "解压后大小: " << decompressedSize << " 字节" << endl;
    cout << "验证结果: " << (decompressedSize == decodedText.size() ? "正确" : "错误") << endl;
    cout << "----------------------------------------" << endl;
}