#pragma once
#pragma once
#ifndef LINKED_STACK_H
#define LINKED_STACK_H

#include <string>

enum OperationType {//枚举类型，以便标识不同操作
    INSERT,//插入
    REMOVE,//删除
    MODIFY,//修改
    PASTE//粘贴
};

struct Operation {      //用于记录操作信息
    OperationType type;//操作类型
    int lineNum;//行号
    std::string oldData;//记录原数据（撤销时恢复用）
    std::string newData;//记录新数据（重做时恢复用）
    int pastePos; // 用于粘贴操作，记录粘贴的位置，-1表示粘贴为新行

    Operation(OperationType t, int ln, const std::string& od,
        const std::string& nd, int pp = -1)
        : type(t), lineNum(ln), oldData(od), newData(nd), pastePos(pp) {
    }
};

struct StackNode {  //链式栈结点
    Operation op;
    StackNode* next;

    StackNode(const Operation& o) : op(o), next(nullptr) {}//不带头结点的初始化
};

class LinkedStack {//链式栈类，存储历史操作
private:
    StackNode* top;

public:
    LinkedStack();
    ~LinkedStack();

    void push(const Operation& op);//入
    bool pop(Operation& op);//出
    bool isEmpty() const;//判空
};

#endif // LINKED_STACK_H