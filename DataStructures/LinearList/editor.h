#pragma once
#pragma once
#ifndef EDITOR_H
#define EDITOR_H

#include "doublelinkedlist.h"
#include "linkedstack.h"

class Editor {
private:
    DoubleLinkedList dll;
    LinkedStack undoStack;
    LinkedStack redoStack;
    std::string clipboard;

public:
    // 插入行
    bool insertLine(int lineNum, const std::string& data);
    // 删除行
    bool deleteLine(int lineNum);
    // 修改行
    bool modifyLine(int lineNum, const std::string& oldData, const std::string& newData);
    // 查找文本
    bool findText(const std::string& target, int& lineNum, int& colNum);
    // 替换文本
    int replaceText(const std::string& oldStr, const std::string& newStr);
    // 复制行的部分内容
    bool copyLine(int lineNum, int startPos, int length);
    // 粘贴
    bool paste(int lineNum, int pos);
    // 撤销
    bool undo();
    // 重做
    bool redo();
    // 打印所有文本
    void printAll();
    // 从文件加载
    bool loadFile(const std::string& filename);
    // 保存到文件
    bool saveFile(const std::string& filename);
};

#endif // EDITOR_H