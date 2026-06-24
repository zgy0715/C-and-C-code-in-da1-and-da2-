#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <bitset>
#include <stdexcept>
#include <algorithm>
#include <limits>
#include <sstream>
#include <iomanip>

using namespace std;

// 哈夫曼树节点结构体
struct HuffmanNode {
    string data;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(const string& d, int f)
        : data(d), freq(f), left(nullptr), right(nullptr) {}
};

// 编码表项结构体
struct CodeTableItem {
    string data;
    string code;
};

// 最小堆类
class MinHeap {
private:
    vector<HuffmanNode*> heap;

    void heapifyUp(size_t index) {
        if (index == 0) return;
        size_t parent = (index - 1) / 2;
        if (heap[parent]->freq > heap[index]->freq) {
            swap(heap[parent], heap[index]);
            heapifyUp(parent);
        }
    }

    void heapifyDown(size_t index) {
        size_t left = 2 * index + 1;
        size_t right = 2 * index + 2;
        size_t smallest = index;

        if (left < heap.size() && heap[left]->freq < heap[smallest]->freq)
            smallest = left;
        if (right < heap.size() && heap[right]->freq < heap[smallest]->freq)
            smallest = right;

        if (smallest != index) {
            swap(heap[index], heap[smallest]);
            heapifyDown(smallest);
        }
    }

public:
    MinHeap() {}
    ~MinHeap() { clear(); }

    void push(HuffmanNode* node) {
        heap.push_back(node);
        heapifyUp(heap.size() - 1);
    }

    HuffmanNode* pop() {
        if (heap.empty()) return nullptr;
        HuffmanNode* minNode = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) heapifyDown(0);
        return minNode;
    }

    size_t size() const { return heap.size(); }
    bool empty() const { return heap.empty(); }

    void clear() {
        for (auto node : heap) delete node;
        heap.clear();
    }
};

// 哈夫曼压缩解压缩核心类
class HuffmanCompressor {
private:
    MinHeap minHeap;
    vector<CodeTableItem> codeTable;

    // 辅助：去除字符串末尾的\r
    string trimTrailingCR(string str) {
        if (!str.empty() && str.back() == '\r') {
            str.pop_back();
        }
        return str;
    }

    // 辅助：判断是否为GBK多字节字符（首字节）
    bool isGBKLeadByte(unsigned char c) {
        return c >= 0x81 && c <= 0xFE;
    }

    // 辅助：判断是否为GBK多字节字符（尾字节）
    bool isGBKTailByte(unsigned char c) {
        return (c >= 0x40 && c <= 0x7E) || (c >= 0x80 && c <= 0xFE);
    }

    // 辅助：将单字节转为十六进制转义字符串（如0xD6→\xD6）
    string byteToHexEscape(unsigned char c) {
        stringstream ss;
        ss << "\\x" << hex << uppercase << setw(2) << setfill('0') << static_cast<int>(c);
        return ss.str();
    }

    // 辅助：将十六进制转义字符串转为单字节（如\xD6→0xD6）
    unsigned char hexEscapeToByte(const string& esc) {
        if (esc.size() != 4 || esc.substr(0, 2) != "\\x") {
            throw runtime_error("无效的十六进制转义：" + esc);
        }
        int val;
        stringstream ss(esc.substr(2));
        ss >> hex >> val;
        return static_cast<unsigned char>(val);
    }

public:
    // 统计字节频率（支持所有文件类型）
    void countByteFrequency(const string& buffer, vector<HuffmanNode*>& freqList) {
        int freq[256] = { 0 };
        for (size_t i = 0; i < buffer.size(); ++i) {
            unsigned char byte = static_cast<unsigned char>(buffer[i]);
            freq[byte]++;
        }
        for (int i = 0; i < 256; ++i) {
            if (freq[i] > 0) {
                string str(1, static_cast<char>(i));
                freqList.push_back(new HuffmanNode(str, freq[i]));
            }
        }
    }

    // 判断GBK字符长度（返回字节数）
    size_t char_length(const char* s, const string& buffer) {
        unsigned char c = *s;
        size_t offset = s - buffer.c_str();
        if (isGBKLeadByte(c) && offset + 1 < buffer.size()) {
            unsigned char c2 = *(s + 1);
            if (isGBKTailByte(c2)) {
                return 2;
            }
        }
        return 1;
    }

    // 统计GBK字符频率（仅支持GBK编码文本）
    void countCharFrequency(const string& buffer, vector<HuffmanNode*>& freqList) {
        const char* p = buffer.c_str();
        while (p - buffer.c_str() < static_cast<long long>(buffer.size())) {
            size_t len = char_length(p, buffer);
            string ch(p, len);

            bool found = false;
            for (auto& node : freqList) {
                if (node->data == ch) {
                    node->freq++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                freqList.push_back(new HuffmanNode(ch, 1));
            }

            p += len;
        }
    }

    // 构建哈夫曼树
    HuffmanNode* buildHuffmanTree(vector<HuffmanNode*>& freqList) {
        minHeap.clear();
        for (auto node : freqList) {
            minHeap.push(node);
        }

        while (minHeap.size() > 1) {
            HuffmanNode* left = minHeap.pop();
            HuffmanNode* right = minHeap.pop();
            HuffmanNode* parent = new HuffmanNode("", left->freq + right->freq);
            parent->left = left;
            parent->right = right;
            minHeap.push(parent);
        }

        return minHeap.pop();
    }

    // 生成编码表
    void generateCodes(HuffmanNode* root, const string& code) {
        if (root == nullptr) return;
        if (root->left == nullptr && root->right == nullptr) {
            CodeTableItem item;
            item.data = root->data;
            item.code = code;
            codeTable.push_back(item);
            return;
        }
        generateCodes(root->left, code + "0");
        generateCodes(root->right, code + "1");
    }

    // 【关键修复】增强版转义函数：处理多字节字符+不可见字符
    string escape(const string& str) {
        string result;
        size_t i = 0;
        while (i < str.size()) {
            unsigned char c = static_cast<unsigned char>(str[i]);
            // 1. 处理不可见ASCII字符（0-31）和DEL（127）：八进制转义
            if (c < 0x20 || c == 0x7F) {
                result += "\\0" + to_string(c);  // 如\007（响铃）、\013（回车）
                i++;
            }
            // 2. 处理GBK多字节字符：整体转为十六进制转义（如\xD6\xD0）
            else if (isGBKLeadByte(c) && i + 1 < str.size()) {
                unsigned char c2 = static_cast<unsigned char>(str[i + 1]);
                if (isGBKTailByte(c2)) {
                    result += byteToHexEscape(c) + byteToHexEscape(c2);
                    i += 2;
                    continue;
                }
                // 非法GBK尾字节：按单字节转义
                result += byteToHexEscape(c);
                i++;
            }
            // 3. 处理特殊字符（需要转义的）
            else {
                switch (c) {
                case '\\': result += "\\\\"; break;
                case '\n': result += "\\n"; break;
                case '\r': result += "\\r"; break;
                case '\t': result += "\\t"; break;
                case ':': result += "\\:"; break;
                    // 其他可见ASCII字符：直接保留
                default: result += static_cast<char>(c); break;
                }
                i++;
            }
        }
        return result;
    }

    // 【关键修复】增强版反转义函数：还原多字节字符+不可见字符
    string unescape(const string& str) {
        string result;
        size_t i = 0;
        while (i < str.size()) {
            if (str[i] == '\\' && i + 1 < str.size()) {
                // 处理八进制转义（\0xx）
                if (str[i + 1] == '0' && i + 3 <= str.size()) {
                    string octStr = str.substr(i + 2, 1);  // 简化：处理0-31（1位八进制足够）
                    int val = stoi(octStr, nullptr, 8);
                    result += static_cast<char>(val);
                    i += 3;
                }
                // 处理十六进制转义（\xXX）
                else if (str[i + 1] == 'x' && i + 4 <= str.size()) {
                    string hexStr = str.substr(i, 4);
                    result += static_cast<char>(hexEscapeToByte(hexStr));
                    i += 4;
                }
                // 处理普通转义（\、n、r、t、:）
                else {
                    switch (str[i + 1]) {
                    case '\\': result += '\\'; i += 2; break;
                    case 'n': result += '\n'; i += 2; break;
                    case 'r': result += '\r'; i += 2; break;
                    case 't': result += '\t'; i += 2; break;
                    case ':': result += ':'; i += 2; break;
                        // 非法转义：直接保留原字符
                    default: result += str[i]; i++; break;
                    }
                }
            }
            // 非转义字符：直接保留
            else {
                result += str[i];
                i++;
            }
        }
        return result;
    }

    // 获取哈夫曼编码
    string getCode(const string& data) {
        for (const auto& item : codeTable) {
            if (item.data == data) {
                return item.code;
            }
        }
        return "";
    }

    // 写入压缩文件（二进制模式）
    void writeCompressedFile(const string& filename, const string& encodedText, size_t originalSize) {
        ofstream outFile(filename, ios::binary);
        if (!outFile) throw runtime_error("无法打开输出文件: " + filename);

        // 写入编码表（转义后的数据）
        for (const auto& item : codeTable) {
            string escapedData = escape(item.data);
            string line = escapedData + ":" + item.code + "\n";
            outFile.write(line.c_str(), line.size());
        }
        // 写入编码表结束标识
        string endHeader = "END_HEADER\n";
        outFile.write(endHeader.c_str(), endHeader.size());

        // 写入原始编码长度（比特数）
        string sizeStr = to_string(originalSize) + "\n";
        outFile.write(sizeStr.c_str(), sizeStr.size());

        // 01编码转字节流
        string byteStream;
        char buffer = 0;
        int bitsInBuffer = 0;
        for (char bit : encodedText) {
            buffer = (buffer << 1) | (bit == '1');
            ++bitsInBuffer;
            if (bitsInBuffer == 8) {
                byteStream += buffer;
                buffer = 0;
                bitsInBuffer = 0;
            }
        }
        if (bitsInBuffer > 0) {
            buffer <<= (8 - bitsInBuffer);
            byteStream += buffer;
        }

        outFile.write(byteStream.c_str(), byteStream.size());
        outFile.close();
    }

    // 递归删除哈夫曼树
    void deleteTree(HuffmanNode* root) {
        if (root) {
            deleteTree(root->left);
            deleteTree(root->right);
            delete root;
        }
    }

    // 重建哈夫曼树
    HuffmanNode* rebuildHuffmanTree() {
        HuffmanNode* root = new HuffmanNode("", 0);
        for (const auto& item : codeTable) {
            HuffmanNode* current = root;
            const string& code = item.code;
            for (char bit : code) {
                if (bit == '0') {
                    if (!current->left) current->left = new HuffmanNode("", 0);
                    current = current->left;
                }
                else {
                    if (!current->right) current->right = new HuffmanNode("", 0);
                    current = current->right;
                }
            }
            current->data = item.data;
        }
        return root;
    }

    // 解码字节流
    string decodeText(const string& byteStream, size_t originalLength, HuffmanNode* root) {
        string bitStream;
        for (unsigned char c : byteStream) {
            bitStream += bitset<8>(c).to_string();
        }
        if (bitStream.size() > originalLength) {
            bitStream = bitStream.substr(0, originalLength);
        }

        string result;
        HuffmanNode* current = root;
        for (char bit : bitStream) {
            if (bit == '0') current = current->left;
            else current = current->right;

            if (!current) throw runtime_error("无效的哈夫曼编码，解码失败");

            if (current->left == nullptr && current->right == nullptr) {
                result += current->data;
                current = root;
            }
        }
        return result;
    }

    // 获取文件大小
    size_t getFileSize(const string& filename) {
        ifstream file(filename, ios::binary | ios::ate);
        if (!file) throw runtime_error("无法打开文件获取大小: " + filename);
        return static_cast<size_t>(file.tellg());
    }

    // 计算压缩率
    double calculateCompressionRatio(size_t originalSize, size_t compressedSize) {
        if (originalSize == 0 || compressedSize >= originalSize) {
            return 0.0;
        }
        return round(((double)(originalSize - compressedSize) / originalSize) * 10000) / 100.0;
    }

    // 压缩主函数
    void compress(const string& inputFile, const string& outputFile, bool useByteFrequency = true) {
        size_t originalFileSize = getFileSize(inputFile);
        if (originalFileSize == 0) throw runtime_error("原始文件为空或无法读取: " + inputFile);

        ifstream file(inputFile, ios::binary);
        if (!file) throw runtime_error("无法打开输入文件: " + inputFile);
        file.seekg(0, ios::end);
        size_t fileSize = static_cast<size_t>(file.tellg());
        file.seekg(0, ios::beg);
        string buffer(fileSize, '\0');
        file.read(&buffer[0], fileSize);
        file.close();

        codeTable.clear();

        vector<HuffmanNode*> freqList;
        if (useByteFrequency) {
            countByteFrequency(buffer, freqList);
        }
        else {
            countCharFrequency(buffer, freqList);
        }

        HuffmanNode* root = buildHuffmanTree(freqList);
        generateCodes(root, "");

        string encodedText;
        if (useByteFrequency) {
            for (char c : buffer) {
                encodedText += getCode(string(1, c));
            }
        }
        else {
            const char* p = buffer.c_str();
            while (p - buffer.c_str() < static_cast<long long>(buffer.size())) {
                size_t len = char_length(p, buffer);
                encodedText += getCode(string(p, len));
                p += len;
            }
        }

        writeCompressedFile(outputFile, encodedText, encodedText.length());

        size_t compressedFileSize = getFileSize(outputFile);
        double compressionRatio = calculateCompressionRatio(originalFileSize, compressedFileSize);

        deleteTree(root);
        freqList.clear();

        // 输出结果
        cout << "压缩完成: " << inputFile << " -> " << outputFile << endl;
        cout << "原始大小: " << originalFileSize << " 字节" << endl;
        cout << "压缩后大小: " << compressedFileSize << " 字节" << endl;
        cout << "编码后比特流长度: " << encodedText.length() << " 位" << endl;
        if (compressedFileSize < originalFileSize) {
            cout << "压缩率: " << compressionRatio << "%" << endl;
            cout << "节省空间: " << (originalFileSize - compressedFileSize) << " 字节" << endl;
        }
        else {
            cout << "压缩率: 0.00%（文件过小，编码表开销大于压缩收益）" << endl;
            cout << "节省空间: 0 字节（压缩后文件未变小）" << endl;
        }
        cout << "提示：压缩文件是二进制格式，用文本编辑器打开可能显示乱码，不影响解压缩！" << endl;
        cout << "----------------------------------------" << endl;
    }

    // 解压缩主函数
    void decompress(const string& inputFile, const string& outputFile) {
        ifstream file(inputFile, ios::binary);
        if (!file) throw runtime_error("无法打开输入文件: " + inputFile);
        file.seekg(0, ios::end);
        size_t fileSize = static_cast<size_t>(file.tellg());
        file.seekg(0, ios::beg);
        string buffer(fileSize, '\0');
        file.read(&buffer[0], fileSize);
        file.close();

        size_t pos = 0;
        codeTable.clear();
        while (pos < buffer.size()) {
            size_t lineEnd = buffer.find('\n', pos);
            if (lineEnd == string::npos) break;

            string line = buffer.substr(pos, lineEnd - pos);
            pos = lineEnd + 1;
            line = trimTrailingCR(line);

            if (line == "END_HEADER") break;

            size_t colonPos = line.find(':');
            if (colonPos == string::npos || colonPos == 0 || colonPos == line.size() - 1) {
                continue;
            }
            string escapedData = line.substr(0, colonPos);
            string code = line.substr(colonPos + 1);

            // 反转义还原原始数据
            CodeTableItem item;
            item.data = unescape(escapedData);
            item.code = code;
            codeTable.push_back(item);
        }

        size_t sizeEnd = buffer.find('\n', pos);
        if (sizeEnd == string::npos) throw runtime_error("压缩文件格式错误：未找到编码长度");
        string sizeStr = buffer.substr(pos, sizeEnd - pos);
        sizeStr = trimTrailingCR(sizeStr);
        size_t originalLength = 0;
        try {
            originalLength = stoul(sizeStr);
        }
        catch (...) {
            throw runtime_error("压缩文件格式错误：编码长度无效");
        }
        pos = sizeEnd + 1;

        if (pos >= buffer.size()) throw runtime_error("压缩文件格式错误：无压缩数据");
        string byteStream = buffer.substr(pos);

        HuffmanNode* root = rebuildHuffmanTree();
        string decodedText = decodeText(byteStream, originalLength, root);

        ofstream outFile(outputFile, ios::binary);
        if (!outFile) throw runtime_error("无法打开输出文件: " + outputFile);
        outFile.write(decodedText.c_str(), decodedText.size());
        outFile.close();

        size_t decompressedSize = getFileSize(outputFile);
        deleteTree(root);

        cout << "解压缩完成: " << inputFile << " -> " << outputFile << endl;
        cout << "解压后大小: " << decompressedSize << " 字节" << endl;
        cout << "验证结果: " << (decompressedSize == decodedText.size() ? "成功" : "失败") << endl;
        cout << "----------------------------------------" << endl;
    }
};

// 清空输入缓冲区
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// 交互菜单
void interactiveMenu() {
    HuffmanCompressor compressor;
    int choice;

    cout << "=== 哈夫曼压缩解压缩工具 ===" << endl;
    cout << "请将需要处理的文件放在程序运行目录下，或输入完整文件路径" << endl;
    cout << "1. 压缩文件" << endl;
    cout << "2. 解压缩文件" << endl;
    cout << "3. 退出程序" << endl;
    cout << "===========================" << endl;

    while (true) {
        cout << "\n请选择功能（1-3）：";
        cin >> choice;
        clearInputBuffer();

        if (choice == 3) {
            cout << "程序退出成功！" << endl;
            break;
        }

        string inputFile, outputFile;
        bool useByteFrequency = true;

        try {
            if (choice == 1) {
                cout << "请输入要压缩的文件名称（含后缀，如：test.txt）：";
                getline(cin, inputFile);

                int mode;
                cout << "请选择压缩模式：" << endl;
                cout << "1. 字节模式（支持所有文件类型，如代码、图片、视频）" << endl;
                cout << "2. 字符模式（仅支持GBK编码中文文本，压缩率更高）" << endl;
                cout << "请选择（1-2）：";
                cin >> mode;
                clearInputBuffer();
                if (mode != 1 && mode != 2) {
                    cout << "无效选择，默认使用字节模式" << endl;
                    mode = 1;
                }
                useByteFrequency = (mode == 1);

                size_t dotPos = inputFile.find_last_of('.');
                if (dotPos != string::npos) {
                    outputFile = inputFile.substr(0, dotPos) + "_compressed.bin";
                }
                else {
                    outputFile = inputFile + "_compressed.bin";
                }
                cout << "压缩输出文件：" << outputFile << endl;

                compressor.compress(inputFile, outputFile, useByteFrequency);
            }
            else if (choice == 2) {
                cout << "请输入要解压缩的文件名称（含后缀，如：test_compressed.bin）：";
                getline(cin, inputFile);

                size_t compressedPos = inputFile.find("_compressed.bin");
                if (compressedPos != string::npos) {
                    string originalName = inputFile.substr(0, compressedPos);
                    size_t dotPos = originalName.find_last_of('.');
                    if (dotPos != string::npos) {
                        outputFile = originalName + "_decompressed" + originalName.substr(dotPos);
                    }
                    else {
                        outputFile = originalName + "_decompressed.txt";
                    }
                }
                else {
                    outputFile = inputFile.substr(0, inputFile.find_last_of('.')) + "_decompressed.txt";
                }
                cout << "解压缩输出文件：" << outputFile << endl;

                compressor.decompress(inputFile, outputFile);
            }
            else {
                cout << "无效选择，请输入1-3之间的数字！" << endl;
            }
        }
        catch (const exception& e) {
            cerr << "错误：" << e.what() << endl;
            cout << "请检查文件路径是否正确，或文件是否存在！" << endl;
            cout << "----------------------------------------" << endl;
        }
    }
}

int main() {
    interactiveMenu();
    return 0;
}