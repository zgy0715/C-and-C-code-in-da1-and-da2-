#include "doublelinkedlist.h"
#include <iostream>

DoubleLinkedList::DoubleLinkedList() : head(nullptr), tail(nullptr), size(0) {}

DoubleLinkedList::~DoubleLinkedList() { //释放链表
    Node* curr = head;
    while (curr) {
        Node* temp = curr;
        curr = curr->next;
        delete temp;
    }
}

bool DoubleLinkedList::insert(int lineNum, const std::string& data) {
    if (lineNum < 1 || lineNum > size + 1) {
        return false;
    }

    Node* newNode = new Node(data);

    if (size == 0) {//空链表插入
        head = tail = newNode;
    }
    else if (lineNum == 1) {//从首行插入
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    else if (lineNum == size + 1) {//从尾行插入
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    else {//从中间行插入
        Node* curr = head;
        //寻找目标位置的前驱结点
        for (int i = 1; i < lineNum; i++) {
            curr = curr->next;
        }
        newNode->prev = curr->prev;
        newNode->next = curr;
        curr->prev->next = newNode;
        curr->prev = newNode;
    }

    size++;
    return true;
}

bool DoubleLinkedList::remove(int lineNum, std::string& removedData) {
    if (lineNum < 1 || lineNum > size) {
        return false;
    }

    Node* curr = head;
    for (int i = 1; i < lineNum; i++) {
        curr = curr->next;
    }

    removedData = curr->data;//保存被删数据

    if (curr->prev) {
        curr->prev->next = curr->next;
    }
    else {
        head = curr->next;
    }

    if (curr->next) {
        curr->next->prev = curr->prev;
    }
    else {
        tail = curr->prev;
    }

    delete curr;
    size--;
    return true;
}

bool DoubleLinkedList::modify(int lineNum, const std::string& oldData, const std::string& newData) {
    if (lineNum < 1 || lineNum > size) {
        return false;
    }

    Node* curr = head;
    for (int i = 1; i < lineNum; i++) {
        curr = curr->next;
    }

    if (curr->data == oldData) {
        curr->data = newData;
        return true;
    }

    return false;
}

bool DoubleLinkedList::getLine(int lineNum, std::string& lineData) {
    if (lineNum < 1 || lineNum > size) {
        return false;
    }

    Node* curr = head;
    for (int i = 1; i < lineNum; i++) {
        curr = curr->next;
    }

    lineData = curr->data;
    return true;
}

bool DoubleLinkedList::insertInLine(int lineNum, int pos, const std::string& data, std::string& oldLineData) {//行内插入
    if (lineNum < 1 || lineNum > size || pos < 0 || pos > static_cast<int>(oldLineData.length())) {
        return false;
    }

    Node* curr = head;
    for (int i = 1; i < lineNum; i++) {
        curr = curr->next;
    }

    oldLineData = curr->data;
    curr->data.insert(pos, data);//再使用一次插入操作，此时的行数变为列数
    return true;
}

int DoubleLinkedList::getSize() const {
    return size;
}

void DoubleLinkedList::printAll() {
    Node* curr = head;
    int lineNum = 1;
    while (curr) {
        std::cout << lineNum << ": " << curr->data << std::endl;
        curr = curr->next;
        lineNum++;
    }
}