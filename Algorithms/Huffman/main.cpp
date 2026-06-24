#include <iostream>
#include <limits>
#include "huffman_compressor.h"

using namespace std;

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

                // 生成输出文件名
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

                // 生成输出文件名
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