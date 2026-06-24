#pragma once
#pragma once
#ifndef DOUBLE_LINKED_LIST_H
#define DOUBLE_LINKED_LIST_H

#include <string>

struct Node {
    std::string data;
    Node* prev;
    Node* next;

    Node(const std::string& d) : data(d), prev(nullptr), next(nullptr) {}
};

class DoubleLinkedList {
private:
    Node* head;
    Node* tail;
    int size;

public:
    DoubleLinkedList();
    ~DoubleLinkedList();

    // 插入行
    bool insert(int lineNum, const std::string& data);
    // 删除行
    bool remove(int lineNum, std::string& removedData);
    // 修改行
    bool modify(int lineNum, const std::string& oldData, const std::string& newData);
    // 获取行内容
    bool getLine(int lineNum, std::string& lineData);
    // 在指定行指定位置插入内容
    bool insertInLine(int lineNum, int pos, const std::string& data, std::string& oldLineData);
    // 获取链表大小
    int getSize() const;
    // 打印所有行
    void printAll();
};

#endif // DOUBLE_LINKED_LIST_H