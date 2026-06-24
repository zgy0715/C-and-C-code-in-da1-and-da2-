#include <iostream>
#include <fstream>
#include "huffman_compressor.h"

using namespace std;

/**
 * @brief 创建测试文件
 *
 * 创建三种不同类型的测试文件：
 * 1. 纯英文文本
 * 2. 纯中文文本
 * 3. 中英文混合文本
 */
void createTestFiles() {
    // 创建英文测试文件
    ofstream test1("test1.txt");
    test1 << "This is a test file for Huffman compression.\n";
    test1 << "It contains some English text to test the compression algorithm.\n";
    test1 << "The quick brown fox jumps over the lazy dog.\n";
    test1.close();
    cout << "创建测试文件: test1.txt" << endl;

    // 创建中文测试文件（使用二进制模式防止编码转换）
    ofstream test2("test2.txt", ios::binary);
    test2 << "这是一个中文测试文件\n";
    test2 << "用于测试哈夫曼压缩算法对中文的支持\n";
    test2 << "中文字符使用GBK编码，每个中文字符占2个字节\n";
    test2.close();
    cout << "创建测试文件: test2.txt" << endl;

    // 创建混合内容测试文件
    ofstream test3("test3.txt", ios::binary);
    test3 << "This file contains both English and 中文.\n";
    test3 << "Mixed content 混合内容 test.\n";
    test3 << "测试test123!@#\n";
    test3.close();
    cout << "创建测试文件: test3.txt" << endl;
}

/**
 * @brief 主函数
 *
 * 提供用户交互界面：
 * 1. 压缩文件
 * 2. 解压缩文件
 * 3. 退出程序
 */
int main() {
    cout << "哈夫曼压缩与解压缩系统" << endl;
    cout << "=====================" << endl;

    // 创建测试文件
    createTestFiles();

    int choice;
    HuffmanCompressor compressor;

    while (true) {
        cout << "\n请选择操作:" << endl;
        cout << "1. 压缩文件" << endl;
        cout << "2. 解压缩文件" << endl;
        cout << "3. 退出" << endl;
        cout << "输入选择 (1-3): ";

        cin >> choice;
        cin.ignore(); // 清除换行符

        try {
            switch (choice) {
            case 1: {
                string inputFile;
                cout << "输入要压缩的文件名: ";
                getline(cin, inputFile);
                compressor.compress(inputFile);
                break;
            }
            case 2: {
                string inputFile;
                cout << "输入要解压缩的文件名: ";
                getline(cin, inputFile);
                compressor.decompress(inputFile);
                break;
            }
            case 3:
                cout << "再见!" << endl;
                return 0;
            default:
                cout << "无效选择，请重新输入" << endl;
            }
        }
        catch (const exception& e) {
            cerr << "操作失败: " << e.what() << endl;
        }
    }

    return 0;
}