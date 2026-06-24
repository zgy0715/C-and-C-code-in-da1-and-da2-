#include "editor.h"
#include <iostream>
#include <string>

// 清屏函数（跨平台兼容）
void clearScreen() {
#ifdef _WIN32
    system("cls");  // Windows系统
#else
    system("clear"); // Linux/Mac系统
#endif
}

int main() {
    Editor editor;
    int choice = -1;  // 初始化选择，进入循环
    std::string filename, data, oldData, newData, target, oldStr, newStr;
    int lineNum, colNum, startPos, length, pos, replaceCount;

    // 主循环：通过choice控制退出（输入0时退出）
    while (choice != 12) {
        clearScreen();  // 每次显示菜单前清屏，避免输出堆积
        std::cout << "\n===== 文本编辑器菜单 =====" << std::endl;
        std::cout << "0. 插入行" << std::endl;
        std::cout << "1. 删除行" << std::endl;
        std::cout << "2. 修改行" << std::endl;
        std::cout << "3. 撤销" << std::endl;
        std::cout << "4. 重做" << std::endl;
        std::cout << "5. 打印所有文本" << std::endl;
        std::cout << "6. 从文件加载" << std::endl;
        std::cout << "7. 保存到文件" << std::endl;
        std::cout << "8. 查找文本" << std::endl;
        std::cout << "9. 替换文本" << std::endl;
        std::cout << "10. 复制行部分内容" << std::endl;
        std::cout << "11. 粘贴" << std::endl;
        std::cout << "12. 退出程序" << std::endl;
        std::cout << "请输入操作编号 (0-12): ";

        // 处理用户输入（防止非数字输入导致的死循环）
        if (!(std::cin >> choice)) {
            std::cin.clear();  // 清除错误状态
            std::cin.ignore(1024, '\n');  // 忽略缓冲区中的无效输入
            std::cout << "输入无效，请输入数字！" << std::endl;
            system("pause");  // 暂停窗口，让用户看清提示
            continue;  // 回到循环开头，重新显示菜单
        }

        // 根据选择执行对应操作
        switch (choice) {
        case 0:  // 插入行
            std::cout << "请输入插入行号: ";
            std::cin >> lineNum;
            std::cin.ignore();  // 清除缓冲区的换行符,避免后续读取出错
            std::cout << "请输入插入内容: ";
            std::getline(std::cin, data);
            if (editor.insertLine(lineNum, data)) {
                std::cout << "插入成功！" << std::endl;
            }
            else {
                std::cout << "插入失败（行号无效）！" << std::endl;
            }
            system("pause");
            break;

        case 1:  // 删除行
            std::cout << "请输入删除行号: ";
            std::cin >> lineNum;
            if (editor.deleteLine(lineNum)) {
                std::cout << "删除成功！" << std::endl;
            }
            else {
                std::cout << "删除失败（行号无效）！" << std::endl;
            }
            system("pause");
            break;

        case 2:  // 修改行
            std::cout << "请输入修改行号: ";
            std::cin >> lineNum;
            std::cin.ignore();
            std::cout << "请输入原内容: ";
            std::getline(std::cin, oldData);
            std::cout << "请输入新内容: ";
            std::getline(std::cin, newData);
            if (editor.modifyLine(lineNum, oldData, newData)) {
                std::cout << "修改成功！" << std::endl;
            }
            else {
                std::cout << "修改失败（行号或原内容不匹配）！" << std::endl;
            }
            system("pause");
            break;
        case 3:  // 撤销
            if (editor.undo()) {
                std::cout << "撤销成功！" << std::endl;
            }
            else {
                std::cout << "无操作可撤销！" << std::endl;
            }
            system("pause");
            break;

        case 4:  // 重做
            if (editor.redo()) {
                std::cout << "重做成功！" << std::endl;
            }
            else {
                std::cout << "无操作可重做！" << std::endl;
            }
            system("pause");
            break;

        case 5:  // 打印所有文本
            std::cout << "\n===== 文本内容 =====" << std::endl;
            editor.printAll();
            std::cout << "====================" << std::endl;
            system("pause");
            break;

        case 6:  // 从文件加载
            std::cin.ignore();
            std::cout << "请输入文件名: ";
            std::getline(std::cin, filename);
            if (editor.loadFile(filename)) {
                std::cout << "文件加载成功！" << std::endl;
            }
            else {
                std::cout << "文件加载失败（文件不存在或路径错误）！" << std::endl;
            }
            system("pause");
            break;

        case 7:  // 保存到文件
            std::cin.ignore();
            std::cout << "请输入保存文件名: ";
            std::getline(std::cin, filename);
            if (editor.saveFile(filename)) {
                std::cout << "文件保存成功！" << std::endl;
            }
            else {
                std::cout << "文件保存失败！" << std::endl;
            }
            system("pause");
            break;
        case 8:  // 查找文本
            std::cin.ignore();
            std::cout << "请输入查找内容: ";
            std::getline(std::cin, target);
            if (editor.findText(target, lineNum, colNum)) {
                std::cout << "找到位置：行 " << lineNum << "，列 " << colNum << std::endl;
            }
            else {
                std::cout << "未找到内容！" << std::endl;
            }
            system("pause");
            break;

        case 9:  // 替换文本
            std::cin.ignore();
            std::cout << "请输入替换前内容: ";
            std::getline(std::cin, oldStr);
            std::cout << "请输入替换后内容: ";
            std::getline(std::cin, newStr);
            replaceCount = editor.replaceText(oldStr, newStr);
            std::cout << "共替换 " << replaceCount << " 处！" << std::endl;
            system("pause");
            break;

        case 10:  // 复制行部分内容
            std::cout << "请输入行号: ";
            std::cin >> lineNum;
            std::cout << "请输入起始位置: ";
            std::cin >> startPos;
            std::cout << "请输入复制长度: ";
            std::cin >> length;
            if (editor.copyLine(lineNum, startPos, length)) {
                std::cout << "复制成功！" << std::endl;
            }
            else {
                std::cout << "复制失败（位置或长度无效）！" << std::endl;
            }
            system("pause");
            break;

        case 11:  // 粘贴
            std::cout << "请输入粘贴行号: ";
            std::cin >> lineNum;
            std::cout << "请输入粘贴位置（-1表示粘贴为新行）: ";
            std::cin >> pos;
            if (editor.paste(lineNum, pos)) {
                std::cout << "粘贴成功！" << std::endl;
            }
            else {
                std::cout << "粘贴失败（剪贴板为空或位置无效）！" << std::endl;
            }
            system("pause");
            break;
        case 12:  // 退出程序
            std::cout << "感谢使用，再见！" << std::endl;
            break;

        default:  // 无效选择
            std::cout << "无效操作编号，请重新输入！" << std::endl;
            system("pause");
            break;
        }
    }

    return 0;
}