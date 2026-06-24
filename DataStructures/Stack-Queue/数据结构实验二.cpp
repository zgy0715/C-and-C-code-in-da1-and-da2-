#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <bitset>
#include <cstdint>
#include <cstring>
#include <cerrno>
#include <io.h>       // 用于 _setmode
#include <fcntl.h>    // 用于 _O_U16TEXT/_O_U8TEXT

using namespace std;

// -------------------------- 工具函数：设置控制台UTF-8编码（解决中文乱码） --------------------------
void setConsoleUTF8() {
    // 设置标准输出为UTF-8
    _setmode(_fileno(stdout), _O_U8TEXT);
    // 设置标准错误输出为UTF-8
    _setmode(_fileno(stderr), _O_U8TEXT);
}

// -------------------------- 哈夫曼树节点结构体 --------------------------
struct HuffmanNode {
    uint32_t weight;   // 频率（权值）
    string data;       // 存储字节（1字节）或字符（1-2字节GBK）
    HuffmanNode* left; // 左子树（0）
    HuffmanNode* right;// 右子树（1）
    bool isLeaf;       // 是否为叶子节点

    HuffmanNode(uint32_t w, const string& d, bool leaf = true)
        : weight(w), data(d), left(nullptr), right(nullptr), isLeaf(leaf) {}
};

// -------------------------- 最小堆（优先队列替代） --------------------------
class MinHeap {
private:
    vector<HuffmanNode*> heap; // 堆存储（动态数组）
    size_t size;               // 堆当前大小

    // 向下堆化（调整堆结构）
    void heapify(size_t idx) {
        size_t smallest = idx;
        size_t left = 2 * idx + 1;  // 左子节点索引
        size_t right = 2 * idx + 2; // 右子节点索引

        if (left < size && heap[left]->weight < heap[smallest]->weight)
            smallest = left;
        if (right < size && heap[right]->weight < heap[smallest]->weight)
            smallest = right;

        if (smallest != idx) {
            swap(heap[idx], heap[smallest]);
            heapify(smallest);
        }
    }

    // 向上堆化（插入新节点后调整）
    void siftUp(size_t idx) {
        while (idx > 0) {
            size_t parent = (idx - 1) / 2; // 父节点索引
            if (heap[idx]->weight >= heap[parent]->weight)
                break;
            swap(heap[idx], heap[parent]);
            idx = parent;
        }
    }

public:
    MinHeap() : size(0) {}

    ~MinHeap() {
        heap.clear(); // 节点内存由哈夫曼树统一释放
    }

    // 插入节点
    void insert(HuffmanNode* node) {
        heap.push_back(node);
        size++;
        siftUp(size - 1);
    }

    // 提取最小权值节点
    HuffmanNode* extractMin() {
        if (size == 0) return nullptr;

        HuffmanNode* minNode = heap[0];
        heap[0] = heap[size - 1];
        heap.pop_back();
        size--;

        if (size > 0) heapify(0);
        return minNode;
    }

    // 获取堆大小
    size_t getSize() const { return size; }
};

// -------------------------- 字节频率表（数组实现，O(1)查找） --------------------------
struct ByteFreq {
    string data;  // 1字节数据（索引对应字节值）
    uint32_t freq;

    ByteFreq() : freq(0) { data.resize(1); }
};

class ByteFreqTable {
private:
    ByteFreq table[256]; // 0-255对应unsigned char所有可能值

public:
    ByteFreqTable() {
        // 初始化每个字节的data
        for (int i = 0; i < 256; ++i) {
            table[i].data[0] = static_cast<char>(i);
            table[i].freq = 0;
        }
    }

    // 更新字节频率
    void update(unsigned char byte) { table[byte].freq++; }

    // 获取字节频率
    uint32_t getFreq(unsigned char byte) const { return table[byte].freq; }

    // 新增公共接口：获取指定字节的data（修复私有成员访问错误）
    string getData(unsigned char byte) const {
        return table[byte].data;
    }

    // 获取所有非零频率节点（用于构建哈夫曼树）
    vector<HuffmanNode*> getNodes() const {
        vector<HuffmanNode*> nodes;
        for (int i = 0; i < 256; ++i) {
            if (table[i].freq > 0) {
                nodes.push_back(new HuffmanNode(table[i].freq, table[i].data));
            }
        }
        return nodes;
    }

    void clear() {
        for (int i = 0; i < 256; ++i) table[i].freq = 0;
    }
};

// -------------------------- 字符频率表（链表实现，支持GBK） --------------------------
struct CharFreqNode {
    string data;       // 1-2字节GBK字符
    uint32_t freq;     // 频率
    CharFreqNode* next;// 下一个节点

    CharFreqNode(const string& d, uint32_t f) : data(d), freq(f), next(nullptr) {}
};

class CharFreqTable {
private:
    CharFreqNode* head; // 链表头

public:
    CharFreqTable() : head(nullptr) {}

    ~CharFreqTable() {
        // 释放链表内存
        CharFreqNode* curr = head;
        while (curr) {
            CharFreqNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = nullptr;
    }

    // 更新字符频率
    void update(const string& data) {
        CharFreqNode* curr = head;
        CharFreqNode* prev = nullptr;

        // 查找字符是否已存在
        while (curr) {
            if (curr->data == data) {
                curr->freq++;
                return;
            }
            prev = curr;
            curr = curr->next;
        }

        // 不存在则插入头部
        CharFreqNode* newNode = new CharFreqNode(data, 1);
        newNode->next = head;
        head = newNode;
    }

    // 获取所有非零频率节点
    vector<HuffmanNode*> getNodes() const {
        vector<HuffmanNode*> nodes;
        CharFreqNode* curr = head;
        while (curr) {
            nodes.push_back(new HuffmanNode(curr->freq, curr->data));
            curr = curr->next;
        }
        return nodes;
    }

    void clear() {
        CharFreqNode* curr = head;
        while (curr) {
            CharFreqNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = nullptr;
    }

    // 供压缩时遍历编码表使用
    CharFreqNode* getHead() const { return head; }
};

// -------------------------- 字符编码表（链表实现，解压缩通用） --------------------------
struct CodeTableNode {
    string data;       // 字节/字符
    string code;       // 哈夫曼编码（01字符串）
    CodeTableNode* next;// 下一个节点

    CodeTableNode(const string& d, const string& c) : data(d), code(c), next(nullptr) {}
};

class CharCodeTable {
public:
    CodeTableNode* head;

    CharCodeTable() : head(nullptr) {}

    ~CharCodeTable() {
        CodeTableNode* curr = head;
        while (curr) {
            CodeTableNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = nullptr;
    }

    // 插入编码对
    void insert(const string& data, const string& code) {
        CodeTableNode* newNode = new CodeTableNode(data, code);
        newNode->next = head;
        head = newNode;
    }

    // 根据数据查找编码（压缩用）
    string getCode(const string& data) const {
        CodeTableNode* curr = head;
        while (curr) {
            if (curr->data == data) return curr->code;
            curr = curr->next;
        }
        return ""; // 理论上不会走到这里
    }

    // 根据编码查找数据（解压缩用）
    string getData(const string& code) const {
        CodeTableNode* curr = head;
        while (curr) {
            if (curr->code == code) return curr->data;
            curr = curr->next;
        }
        return "";
    }
};

// -------------------------- 工具函数 --------------------------
// 判断GBK字符长度（1字节ASCII / 2字节中文）
int char_length(const char* s) {
    unsigned char c = static_cast<unsigned char>(*s);
    // GBK中文：首字节0x81-0xFE，次字节0x40-0xFE
    if (c >= 0x81 && c <= 0xFE) return 2;
    return 1;
}

// 转义特殊字符（编码表存储用）
string escape(const string& str) {
    string result;
    for (char c : str) {
        switch (c) {
        case '\\': result += "\\\\"; break;
        case '\n': result += "\\n";  break;
        case '\r': result += "\\r";  break;
        case '\t': result += "\\t";  break;
        case ':':  result += "\\:";  break;
        default:   result += c;      break;
        }
    }
    return result;
}

// 还原转义字符（编码表读取用）
string unescape(const string& str) {
    string result;
    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == '\\' && i + 1 < str.size()) {
            switch (str[i + 1]) {
            case '\\': result += '\\'; ++i; break;
            case 'n': result += '\n'; ++i; break;
            case 'r': result += '\r'; ++i; break;
            case 't': result += '\t'; ++i; break;
            case ':': result += ':';  ++i; break;
            default:
                result += '\\';
                result += str[++i];
                break;
            }
        }
        else {
            result += str[i];
        }
    }
    return result;
}

// 释放哈夫曼树内存
void freeHuffmanTree(HuffmanNode* root) {
    if (!root) return;
    freeHuffmanTree(root->left);
    freeHuffmanTree(root->right);
    delete root;
}

// -------------------------- 哈夫曼树构建与编码生成 --------------------------
// 构建哈夫曼树
HuffmanNode* buildHuffmanTree(vector<HuffmanNode*> nodes) {
    MinHeap heap;
    for (HuffmanNode* node : nodes) heap.insert(node);

    // 特殊情况：只有一个节点（创建虚拟根）
    if (heap.getSize() == 1) {
        HuffmanNode* single = heap.extractMin();
        HuffmanNode* root = new HuffmanNode(single->weight, "", false);
        root->left = single;
        root->right = nullptr;
        return root;
    }

    // 合并节点直到堆中只剩根
    while (heap.getSize() > 1) {
        HuffmanNode* left = heap.extractMin();
        HuffmanNode* right = heap.extractMin();

        HuffmanNode* parent = new HuffmanNode(left->weight + right->weight, "", false);
        parent->left = left;
        parent->right = right;

        heap.insert(parent);
    }

    return heap.extractMin();
}

// 生成字节编码表（数组存储）
void generateByteCodeTable(HuffmanNode* root, string code, string codeTable[256]) {
    if (!root) return;
    if (root->isLeaf) {
        unsigned char byte = static_cast<unsigned char>(root->data[0]);
        codeTable[byte] = code;
        return;
    }
    generateByteCodeTable(root->left, code + "0", codeTable);
    generateByteCodeTable(root->right, code + "1", codeTable);
}

// 生成字符编码表（链表存储）
void generateCharCodeTable(HuffmanNode* root, string code, CharCodeTable& codeTable) {
    if (!root) return;
    if (root->isLeaf) {
        codeTable.insert(root->data, code);
        return;
    }
    generateCharCodeTable(root->left, code + "0", codeTable);
    generateCharCodeTable(root->right, code + "1", codeTable);
}

// -------------------------- 压缩功能 --------------------------
// 字节模式压缩（支持所有文件）
bool huffmanCompressByByte(const string& inputFile, const string& outputFile) {
    try {
        // 1. 读取原始文件（用vector<char>作为缓冲区，VS2022安全）
        ifstream inFile(inputFile, ios::binary);
        if (!inFile) {
            char errMsg[256];
            strerror_s(errMsg, sizeof(errMsg), errno); // 安全版本
            wcerr << L"错误：无法打开输入文件 " << inputFile.c_str() << L" (" << errMsg << L")" << endl;
            return false;
        }

        // 读取文件大小和内容
        inFile.seekg(0, ios::end);
        size_t fileSize = inFile.tellg();
        inFile.seekg(0, ios::beg);
        vector<char> buffer(fileSize); // 替换string为vector<char>
        inFile.read(buffer.data(), fileSize);
        inFile.close();

        if (fileSize == 0) {
            wcerr << L"错误：输入文件为空！" << endl;
            return false;
        }

        // 2. 统计字节频率
        ByteFreqTable freqTable;
        const char* p = buffer.data();
        for (size_t i = 0; i < fileSize; ++i) {
            unsigned char byte = static_cast<unsigned char>(p[i]);
            freqTable.update(byte);
        }

        // 3. 构建哈夫曼树
        vector<HuffmanNode*> nodes = freqTable.getNodes();
        HuffmanNode* root = buildHuffmanTree(nodes);

        // 4. 生成编码表
        string codeTable[256] = { "" };
        generateByteCodeTable(root, "", codeTable);

        // 5. 生成01编码字符串
        string encodeTxt;
        for (size_t i = 0; i < fileSize; ++i) {
            unsigned char byte = static_cast<unsigned char>(p[i]);
            encodeTxt += codeTable[byte];
        }
        uint32_t originalBitLength = static_cast<uint32_t>(encodeTxt.size());

        // 6. 01字符串转字节流（8bit=1字节）
        vector<char> byteStream; // 替换string为vector<char>
        char byteBuffer = 0;
        int bitsInBuffer = 0;
        for (char bit : encodeTxt) {
            byteBuffer = (byteBuffer << 1) | (bit == '1');
            if (++bitsInBuffer == 8) {
                byteStream.push_back(byteBuffer);
                byteBuffer = 0;
                bitsInBuffer = 0;
            }
        }
        // 补零凑整最后一个字节
        if (bitsInBuffer > 0) {
            byteBuffer <<= (8 - bitsInBuffer);
            byteStream.push_back(byteBuffer);
        }

        // 7. 写入压缩文件
        ofstream outFile(outputFile, ios::binary);
        if (!outFile) {
            char errMsg[256];
            strerror_s(errMsg, sizeof(errMsg), errno);
            wcerr << L"错误：无法打开输出文件 " << outputFile.c_str() << L" (" << errMsg << L")" << endl;
            freeHuffmanTree(root);
            return false;
        }

        // 7.1 写入编码表（修复：通过公共接口getData获取data，不直接访问私有成员）
        for (int i = 0; i < 256; ++i) {
            if (freqTable.getFreq(static_cast<unsigned char>(i)) > 0) {
                string data = freqTable.getData(static_cast<unsigned char>(i)); // 修复点
                string code = codeTable[i];
                outFile << escape(data) << ":" << escape(code) << "\n";
            }
        }
        outFile << "END_HEADER\n"; // 编码表结束标记

        // 7.2 写入原始01字符串长度（4字节）
        outFile.write(reinterpret_cast<const char*>(&originalBitLength), sizeof(uint32_t));

        // 7.3 写入压缩数据
        outFile.write(byteStream.data(), byteStream.size());

        // 关键修复：关闭文件前获取压缩文件大小
        size_t compressSize = outFile.tellp();
        outFile.close();

        // 输出压缩信息（用wcout避免中文乱码）
        double compressRatio = (1.0 - (double)compressSize / fileSize) * 100;
        wcout << L"字节模式压缩完成！" << endl;
        wcout << L"原始大小：" << fileSize << L" 字节" << endl;
        wcout << L"压缩大小：" << compressSize << L" 字节" << endl;
        wcout << L"压缩率：" << fixed << compressRatio << L"%" << endl;

        freeHuffmanTree(root);
        return true;
    }
    catch (const exception& e) {
        wcerr << L"压缩失败：" << e.what() << endl;
        return false;
    }
}

// 字符模式压缩（仅支持GBK编码文本文件）
bool huffmanCompressByChar(const string& inputFile, const string& outputFile) {
    try {
        // 1. 读取原始文件（二进制模式保持GBK编码）
        ifstream inFile(inputFile, ios::binary);
        if (!inFile) {
            char errMsg[256];
            strerror_s(errMsg, sizeof(errMsg), errno);
            wcerr << L"错误：无法打开输入文件 " << inputFile.c_str() << L" (" << errMsg << L")" << endl;
            return false;
        }

        inFile.seekg(0, ios::end);
        size_t fileSize = inFile.tellg();
        inFile.seekg(0, ios::beg);
        vector<char> buffer(fileSize); // 替换string为vector<char>
        inFile.read(buffer.data(), fileSize);
        inFile.close();

        if (fileSize == 0) {
            wcerr << L"错误：输入文件为空！" << endl;
            return false;
        }

        // 2. 统计GBK字符频率
        CharFreqTable freqTable;
        const char* p = buffer.data();
        size_t pos = 0;
        while (pos < fileSize) {
            int len = char_length(p + pos);
            // 避免文件末尾不完整字符
            if (pos + len > fileSize) len = 1;
            string ch(p + pos, len);
            freqTable.update(ch);
            pos += len;
        }

        // 3. 构建哈夫曼树
        vector<HuffmanNode*> nodes = freqTable.getNodes();
        if (nodes.empty()) {
            wcerr << L"错误：无有效字符可压缩！" << endl;
            return false;
        }
        HuffmanNode* root = buildHuffmanTree(nodes);

        // 4. 生成编码表
        CharCodeTable codeTable;
        generateCharCodeTable(root, "", codeTable);

        // 5. 生成01编码字符串
        string encodeTxt;
        pos = 0;
        while (pos < fileSize) {
            int len = char_length(p + pos);
            if (pos + len > fileSize) len = 1;
            string ch(p + pos, len);
            encodeTxt += codeTable.getCode(ch);
            pos += len;
        }
        uint32_t originalBitLength = static_cast<uint32_t>(encodeTxt.size());

        // 6. 01字符串转字节流
        vector<char> byteStream; // 替换string为vector<char>
        char byteBuffer = 0;
        int bitsInBuffer = 0;
        for (char bit : encodeTxt) {
            byteBuffer = (byteBuffer << 1) | (bit == '1');
            if (++bitsInBuffer == 8) {
                byteStream.push_back(byteBuffer);
                byteBuffer = 0;
                bitsInBuffer = 0;
            }
        }
        if (bitsInBuffer > 0) {
            byteBuffer <<= (8 - bitsInBuffer);
            byteStream.push_back(byteBuffer);
        }

        // 7. 写入压缩文件
        ofstream outFile(outputFile, ios::binary);
        if (!outFile) {
            char errMsg[256];
            strerror_s(errMsg, sizeof(errMsg), errno);
            wcerr << L"错误：无法打开输出文件 " << outputFile.c_str() << L" (" << errMsg << L")" << endl;
            freeHuffmanTree(root);
            return false;
        }

        // 7.1 写入编码表
        CharFreqNode* curr = freqTable.getHead();
        while (curr) {
            string data = curr->data;
            string code = codeTable.getCode(data);
            outFile << escape(data) << ":" << escape(code) << "\n";
            curr = curr->next;
        }
        outFile << "END_HEADER\n";

        // 7.2 写入原始01字符串长度
        outFile.write(reinterpret_cast<const char*>(&originalBitLength), sizeof(uint32_t));

        // 7.3 写入压缩数据
        outFile.write(byteStream.data(), byteStream.size());

        // 关键修复：关闭前获取文件大小
        size_t compressSize = outFile.tellp();
        outFile.close();

        // 输出压缩信息
        double compressRatio = (1.0 - (double)compressSize / fileSize) * 100;
        wcout << L"字符模式（GBK）压缩完成！" << endl;
        wcout << L"原始大小：" << fileSize << L" 字节" << endl;
        wcout << L"压缩大小：" << compressSize << L" 字节" << endl;
        wcout << L"压缩率：" << fixed << compressRatio << L"%" << endl;

        freeHuffmanTree(root);
        return true;
    }
    catch (const exception& e) {
        wcerr << L"压缩失败：" << e.what() << endl;
        return false;
    }
}

// -------------------------- 解压缩功能 --------------------------
// 从压缩文件读取编码表和原始Bit长度
bool readCodeTable(ifstream& inFile, CharCodeTable& codeTable, uint32_t& originalBitLength) {
    string line;
    while (getline(inFile, line)) {
        if (line == "END_HEADER") break; // 编码表结束
        size_t colonPos = line.find(':');
        if (colonPos == string::npos) {
            wcerr << L"错误：编码表格式无效 - " << line.c_str() << endl;
            return false;
        }
        string escData = line.substr(0, colonPos);
        string escCode = line.substr(colonPos + 1);
        codeTable.insert(unescape(escData), unescape(escCode));
    }

    // 读取原始01字符串长度（4字节）
    inFile.read(reinterpret_cast<char*>(&originalBitLength), sizeof(uint32_t));
    if (!inFile) {
        wcerr << L"错误：读取原始Bit长度失败！" << endl;
        return false;
    }
    return true;
}

// 字节流转01字符串（截取真实长度）
string toBitStream(const vector<char>& byteStream, uint32_t originalLength) {
    string result;
    for (char c : byteStream) {
        result += bitset<8>(static_cast<unsigned char>(c)).to_string();
    }
    return result.substr(0, originalLength);
}

// 根据编码表重建哈夫曼树
HuffmanNode* rebuildHuffmanTree(CharCodeTable& codeTable) {
    HuffmanNode* root = new HuffmanNode(0, "", false);
    CodeTableNode* curr = codeTable.head;

    while (curr) {
        string data = curr->data;
        string code = curr->code;
        HuffmanNode* node = root;

        // 按编码路径创建节点
        for (char bit : code) {
            if (bit == '0') {
                if (!node->left) node->left = new HuffmanNode(0, "", false);
                node = node->left;
            }
            else {
                if (!node->right) node->right = new HuffmanNode(0, "", false);
                node = node->right;
            }
        }

        // 标记叶子节点并设置数据
        node->isLeaf = true;
        node->data = data;
        curr = curr->next;
    }
    return root;
}

// 通用解压缩函数（自动适配字节/字符模式）
bool huffmanDecompress(const string& inputFile, const string& outputFile) {
    try {
        // 1. 打开压缩文件
        ifstream inFile(inputFile, ios::binary);
        if (!inFile) {
            char errMsg[256];
            strerror_s(errMsg, sizeof(errMsg), errno);
            wcerr << L"错误：无法打开输入文件 " << inputFile.c_str() << L" (" << errMsg << L")" << endl;
            return false;
        }

        // 2. 读取编码表和原始Bit长度
        CharCodeTable codeTable;
        uint32_t originalBitLength = 0;
        if (!readCodeTable(inFile, codeTable, originalBitLength)) {
            inFile.close();
            return false;
        }

        // 3. 读取压缩数据（字节流）
        size_t currPos = inFile.tellg();
        inFile.seekg(0, ios::end);
        size_t fileTotalSize = inFile.tellg();
        inFile.seekg(currPos, ios::beg);
        size_t byteStreamSize = fileTotalSize - currPos;

        vector<char> byteStream(byteStreamSize); // 替换string为vector<char>
        inFile.read(byteStream.data(), byteStreamSize);
        inFile.close();

        // 4. 字节流转01字符串
        string bitStream = toBitStream(byteStream, originalBitLength);
        if (bitStream.empty()) {
            wcerr << L"错误：无有效压缩数据！" << endl;
            return false;
        }

        // 5. 重建哈夫曼树
        HuffmanNode* root = rebuildHuffmanTree(codeTable);
        if (!root) {
            wcerr << L"错误：重建哈夫曼树失败！" << endl;
            return false;
        }

        // 6. 解码01字符串（增加异常处理）
        string outputBuffer;
        HuffmanNode* currNode = root;
        for (char bit : bitStream) {
            // 按bit移动节点
            currNode = (bit == '0') ? currNode->left : currNode->right;

            // 检查节点是否为空（无效编码）
            if (!currNode) {
                wcerr << L"错误：无效的压缩编码！" << endl;
                freeHuffmanTree(root);
                return false;
            }

            // 到达叶子节点，解码完成
            if (currNode->isLeaf) {
                outputBuffer += currNode->data;
                currNode = root; // 回到根节点继续解码
            }
        }

        // 检查是否有未完成的编码（数据不完整）
        if (currNode != root) {
            wcerr << L"错误：压缩数据不完整，存在未解码的编码！" << endl;
            freeHuffmanTree(root);
            return false;
        }

        // 7. 写入输出文件
        ofstream outFile(outputFile, ios::binary);
        if (!outFile) {
            char errMsg[256];
            strerror_s(errMsg, sizeof(errMsg), errno);
            wcerr << L"错误：无法打开输出文件 " << outputFile.c_str() << L" (" << errMsg << L")" << endl;
            freeHuffmanTree(root);
            return false;
        }
        outFile.write(outputBuffer.c_str(), outputBuffer.size());
        outFile.close();

        wcout << L"解压缩完成！" << endl;
        wcout << L"输出文件大小：" << outputBuffer.size() << L" 字节" << endl;

        freeHuffmanTree(root);
        return true;
    }
    catch (const exception& e) {
        wcerr << L"解压缩失败：" << e.what() << endl;
        return false;
    }
}

// -------------------------- 主函数（命令行接口） --------------------------
int main(int argc, char* argv[]) {
    // 关键：设置控制台UTF-8编码，解决中文乱码
    setConsoleUTF8();

    // 命令行参数说明
    if (argc != 5 && argc != 4) {
        wcerr << L"用法：" << endl;
        wcerr << L"  字节模式压缩：" << argv[0] << L" -c -b <输入文件> <输出文件.huf>" << endl;
        wcerr << L"  字符模式压缩：" << argv[0] << L" -c -c <输入文件> <输出文件.huf>" << endl;
        wcerr << L"  解压缩：      " << argv[0] << L" -d <输入文件.huf> <输出文件>" << endl;
        return 1;
    }

    string mode = argv[1];
    if (mode == "-c") {
        // 压缩模式
        if (argc != 5) {
            wcerr << L"错误：压缩模式需要5个参数！" << endl;
            return 1;
        }
        string compressMode = argv[2];
        string input = argv[3];
        string output = argv[4];

        if (compressMode == "-b") {
            return huffmanCompressByByte(input, output) ? 0 : 1;
        }
        else if (compressMode == "-c") {
            return huffmanCompressByChar(input, output) ? 0 : 1;
        }
        else {
            wcerr << L"错误：无效的压缩模式！仅支持 -b（字节）或 -c（字符）" << endl;
            return 1;
        }
    }
    else if (mode == "-d") {
        // 解压缩模式
        if (argc != 4) {
            wcerr << L"错误：解压缩模式需要4个参数！" << endl;
            return 1;
        }
        string input = argv[2];
        string output = argv[3];
        return huffmanDecompress(input, output) ? 0 : 1;
    }
    else {
        wcerr << L"错误：无效模式！仅支持 -c（压缩）或 -d（解压缩）" << endl;
        return 1;
    }
}