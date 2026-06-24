#include "linkedstack.h"

LinkedStack::LinkedStack() : top(nullptr) {}//初始化栈顶指针

LinkedStack::~LinkedStack() {
    Operation op(INSERT, 0, "", "");//记录出栈数据
    while (pop(op));//循环出栈
}

void LinkedStack::push(const Operation& op) {
    StackNode* newNode = new StackNode(op);
    newNode->next = top;//不带头结点插入
    top = newNode;
}

bool LinkedStack::pop(Operation& op) {
    if (!top) {
        return false;
    }

    StackNode* temp = top;//储存栈顶指针
    op = temp->op;//给op赋值栈顶操作
    top = top->next;
    delete temp;//消除
    return true;
}

bool LinkedStack::isEmpty() const {
    return top == nullptr;
}