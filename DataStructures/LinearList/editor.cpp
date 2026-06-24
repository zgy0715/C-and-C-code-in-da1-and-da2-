#include "editor.h"
#include <fstream>
#include <iostream>

bool Editor::insertLine(int lineNum, const std::string& data) {
    if (dll.insert(lineNum, data)) {
        undoStack.push(Operation(INSERT, lineNum, "", data));//插入成功后将操作记录压入撤销栈     
        while (!redoStack.isEmpty()) {      //清空重做栈，设定只能重做当前的新操作
            Operation op(INSERT, 0, "", "");//设置临时对象用于弹出栈顶数据
            redoStack.pop(op);
        }
        return true;
    }
    return false;
}

bool Editor::deleteLine(int lineNum) {
    std::string removedData;     //用于储存被删除的文本内容
    if (dll.remove(lineNum, removedData)) {//从链表中获取被删除的内容
        undoStack.push(Operation(REMOVE, lineNum, removedData, ""));//将删除操作压入撤销栈
        while (!redoStack.isEmpty()) {
            Operation op(INSERT, 0, "", "");
            redoStack.pop(op);
        }
        return true;
    }
    return false;
}

bool Editor::modifyLine(int lineNum, const std::string& oldData,
    const std::string& newData) {//会判断输入的“原内容”是否匹配
    if (dll.modify(lineNum, oldData, newData)) {
        undoStack.push(Operation(MODIFY, lineNum, oldData, newData));//将修改记录压入撤销栈
        while (!redoStack.isEmpty()) {
            Operation op(INSERT, 0, "", "");
            redoStack.pop(op);
        }
        return true;
    }
    return false;
}

bool Editor::findText(const std::string& target, int& lineNum, int& colNum) {
    lineNum = -1;//初始化行号，属未找到状态
    colNum = -1;
    int size = dll.getSize();//获取文本总行数
    for (int i = 1; i <= size; i++) {
        std::string line;
        if (dll.getLine(i, line)) {
            size_t pos = line.find(target);//寻找要查找的字符串
            if (pos != std::string::npos) {//判断是否找到
                lineNum = i;//记录行号
                colNum = static_cast<int>(pos) + 1;//设置列号
                return true;
            }
        }
    }
    return false;
}

int Editor::replaceText(const std::string& oldStr, const std::string& newStr) {
    int count = 0;      //记录替换次数
    int size = dll.getSize();//获取文本总行数
    for (int i = 1; i <= size; i++) {
        std::string line;
        if (dll.getLine(i, line)) { //获取第i行的内容
            size_t pos = line.find(oldStr);//查找第一个匹配的原字符串
            while (pos != std::string::npos) {//循环替换行中所有匹配的字符串
                std::string oldLine = line;//保存被替换的文本
                line.replace(pos, oldStr.length(), newStr);
                modifyLine(i, oldLine, line);//将替换操作压入撤销栈
                count++;
                pos = line.find(oldStr, pos + newStr.length());//从下一个位置替换
            }
        }
    }
    return count;//返回总替换次数
}

bool Editor::copyLine(int lineNum, int startPos, int length) {
    std::string line;//获取目标行的内容
    if (dll.getLine(lineNum, line)) {
        if (startPos < 0 || startPos + length > static_cast<int>(line.length())) {//起始位置和长度判断
            return false;
        }
        clipboard = line.substr(startPos, length);//将截取范围内的文本存入剪切板
        return true;
    }
    return false;
}

bool Editor::paste(int lineNum, int pos) {
    if (clipboard.empty()) {//判断剪切板是否为空
        return false;
    }

    if (pos == -1) {
        if (insertLine(lineNum + 1, clipboard)) {// 粘贴为新行时，插入指定行号的下一行
            undoStack.push(Operation(PASTE, lineNum + 1, "", clipboard, pos));//压入撤销栈
            while (!redoStack.isEmpty()) {
                Operation op(INSERT, 0, "", "");
                redoStack.pop(op);
            }
            return true;
        }
    }
    else {

        std::string oldLine;//储存粘贴前的行文本
        if (dll.insertInLine(lineNum, pos, clipboard, oldLine)) {// 粘贴到指定行的指定位置（行内插入）
            undoStack.push(Operation(PASTE, lineNum, oldLine, oldLine + clipboard, pos));//压入撤销栈
            while (!redoStack.isEmpty()) {
                Operation op(INSERT, 0, "", "");
                redoStack.pop(op);
            }
            return true;
        }
    }
    return false;
}

bool Editor::undo() {
    Operation op(INSERT, 0, "", "");//储存弹出的操作记录
    if (undoStack.pop(op)) {//从撤销栈中弹出栈顶记录
        switch (op.type) {
        case INSERT://撤销插入操作
            dll.remove(op.lineNum, op.newData);
            break;
        case REMOVE://撤销删除操作
            dll.insert(op.lineNum, op.oldData);
            break;
        case MODIFY://撤销修改操作
            dll.modify(op.lineNum, op.newData, op.oldData);
            break;
        case PASTE://撤销粘贴操作
            if (op.pastePos == -1) {//粘贴新行时
                dll.remove(op.lineNum, op.newData);
            }
            else {//行内粘贴时
                std::string line;
                dll.getLine(op.lineNum, line);//获取当前行内容
                line.erase(op.pastePos, op.newData.length() - op.oldData.length());//计算粘贴长度
                dll.modify(op.lineNum, op.newData, line);//恢复原内容
            }
            break;
        }
        redoStack.push(op);//撤销操作压入重做栈
        return true;
    }
    return false;
}

bool Editor::redo() {
    Operation op(INSERT, 0, "", "");//储存弹出的操作
    if (redoStack.pop(op)) {//弹出重做操作
        switch (op.type) {
        case INSERT://重做插入
            dll.insert(op.lineNum, op.newData);
            break;
        case REMOVE://重做删除
            dll.remove(op.lineNum, op.oldData);
            break;
        case MODIFY://重做修改
            dll.modify(op.lineNum, op.oldData, op.newData);
            break;
        case PASTE://重做粘贴
            if (op.pastePos == -1) {
                dll.insert(op.lineNum, op.newData);
            }
            else {
                std::string line;
                dll.getLine(op.lineNum, line);
                line.insert(op.pastePos, op.newData.substr(op.oldData.length()));//提取粘贴内容
                dll.modify(op.lineNum, op.oldData, line);//重新插入
            }
            break;
        }
        undoStack.push(op);//压入撤销栈
        return true;
    }
    return false;
}

void Editor::printAll() {
    dll.printAll();
}

bool Editor::loadFile(const std::string& filename) {
    std::ifstream file(filename);//读
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    int lineNum = 1;
    while (std::getline(file, line)) {//逐行读取文件内容
        dll.insert(lineNum++, line);//插入
    }

    file.close();
    return true;
}

bool Editor::saveFile(const std::string& filename) {
    std::ofstream file(filename);//写
    if (!file.is_open()) {
        return false;
    }

    int size = dll.getSize();//获取文本行数
    for (int i = 1; i <= size; i++) {
        std::string line;
        dll.getLine(i, line);
        file << line << std::endl;//写入
    }

    file.close();
    return true;
}