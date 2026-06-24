/*/#include <stdio.h>
struct book
{
    float price; //
    char name[20];//名字
};
int main(void)
{
    struct book myBook = { 5.6,"the world is flat" };
    printf("book name=%s,book price=%f\n", myBook.name, myBook.price);
    printf("本程序由赵广雨开发，学号：2400310428");
    printf("\n");
    return 0;
}*/
/*#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 

struct stud_node
{
    int num;
    char name[20];
    int score;
    struct stud_node* next;
};

int main()
{
    struct stud_node* head, * tail, * p;
    int num, score;
    char name[20];
    int size = sizeof(struct stud_node);
    head = tail = NULL;
    printf("input num, name and score:\n");
    scanf_s("%d", &num);
    while (num != 0)
    {
        p = (struct stud_node*)malloc(size);
        scanf_s("%s %d", p->name, &score);
        p->num = num;
        strcpy_s(p->name, name);
        p->score = score;
        p->next = NULL;
        if (head == NULL)
        {
            head = tail = p;
        }
        else
        {
            tail->next = p;
            tail = p;
        }
        scanf_s("%d", &num);
    }
    for (p = head; p != NULL; p = p->next)
        printf("%d  %s  %d\n", p->num, p->name, p->score);
    return 0;
}*/


/*#include<stdio.h>
#include<stdlib.h>

typedef struct point {
    int num;
    struct point* next;
}A;

A* creatpoint(int num) {//节点
    A* newpoint = (A*)malloc(sizeof(A));
    newpoint->num = num;
    newpoint->next = NULL;
    return newpoint;
}

A* creatlist(int* Array, int len) {//链表
    A* head = creatpoint(Array[0]);
    A* p = head;
    for (int i = 1; i < len; i++) {
        p->next = creatpoint(Array[i]);
        p = p->next;
    }
    return head;
}

void print(A* head) {//打印
    while (head != NULL) {
        printf("%d ", head->num);
        head = head->next;
    }
    printf("\n");  
}

A* findorder(A* head, int n) {
    if (head == NULL) {
        printf("链表为空，无法按序号查找节点");
        return NULL;
    }
    A* p = head;
    if (n <= 0) {
        return NULL;
    }
    for (int i = 1; i < n && p != NULL; i++) {
        p = p->next;
    }
    return p;
}

A* findpoint(A* head, int n) {//按数字找
    A* p = head;
    while (p) {
        if (p->num == n) { 
            return p;
        }
        p = p->next;
    }
    return p; 
}

A* add(A* head, int addorder, int addnum) {//插入
    if (addorder < 1 || addorder > 6) { 
        printf("插入序号不合法\n");
        return NULL;
    }
    A* newpoint = creatpoint(addnum);
    if (addorder == 1) { 
        newpoint->next = head;
        return newpoint;
    }
    A* p = findorder(head, addorder - 1);
    if (!p) {
        free(newpoint);
        return NULL;
    }
    newpoint->next = p->next;
    p->next = newpoint;
    return head;
}

A* Delete (A* head, int deleteorder) {//删除
    if (deleteorder == 1) { 
        A* temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    A* p = findorder(head, deleteorder - 1);  
    if (!p || !p->next) {  
        return head;
    }
    A* temp = p->next;  
    p->next = p->next->next;  
    free(temp);  
    return head;
}

int main() {
    int Array[] = { 21, 3, 15, 27, 11, 18 };
    int lenth = sizeof(Array) / 4;
    A* head = creatlist(Array, lenth);
    print(head);
    int n;//序号
    printf("查找的序号");
    scanf_s("%d", &n);
    A*FINDorder=findorder(head,n);
    printf("序号%d:%d\n", n, FINDorder->num);
    int m;
    printf("想要查找的值:");
    scanf_s("%d", &m);
    A* FINDpoint = findpoint(head, m);
    if (FINDorder)
        printf("%d 存在于链表中。\n");
    else
        printf("未找到对应值的节点！\n");
    int addorder, addnum;
    printf("插入的序号和值：");
    scanf_s("%d %d", &addorder, &addnum);
    head = add(head, addorder, addnum);
    printf("插入后：");
    print(head);
    int deleteorder;
    printf("删除的序号：");
    scanf_s("%d", &deleteorder);
    head = Delete(head, deleteorder);
    printf("删除后：");
    print(head);
    return 0;
}  */
/*#include <stdlib.h>
#include <stdio.h>

typedef struct point {
    int num;
    struct point* next;
} A;

A* creatpoint(int num) {
    A* newpoint = (A*)malloc(sizeof(A));
    newpoint->num = num;
    newpoint->next = NULL;
    return newpoint;
}

A* creatlist(int* Array, int len) {
    A* head = creatpoint(Array[0]);
    A* p = head;
    for (int i = 1; i < len; i++) {
        p->next = creatpoint(Array[i]);
        p = p->next;
    }
    return head;
}

void print(A* head) {
    A* p = head;
    while (p) {
        printf("%d ", p->num);
        p = p->next;
    }
    printf("\n");
}

A* findorder(A* head, int n) {
    A* p = head;
    int i;
    for (i = 1; i < n && p; i++) {
        p = p->next;
    }
    if (i == n) {
        return p;
    }
    else {
        return NULL;
    }
}

A* findpoint(A* head, int n) {
    A* p = head;
    while (p && p->num != n) {
        p = p->next;
    }
    return p;
}

A* add(A* head, int addorder, int addnum) {
    A* newpoint = creatpoint(addnum);
    if (addorder == 1) {
        newpoint->next = head;
        return newpoint;
    }
    A* p = findorder(head, addorder - 1);
    if (p) {
        newpoint->next = p->next;
        p->next = newpoint;
    }
    return head;
}

A* Delete(A* head, int deleteorder) {
    if (deleteorder == 1) {
        A* temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    A* p = findorder(head, deleteorder - 1);
    if (p && p->next) {
        A* temp = p->next;
        p->next = p->next->next;
        free(temp);
    }
    return head;
}

// 释放链表内存的函数
void freeList(A* head) {
    A* current = head;
    A* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    int Array[] = { 21, 3, 15, 27, 18, 0 };
    int lenth = sizeof(Array) / sizeof(Array[0]);
    A* head = creatlist(Array, lenth);
    print(head);

    int n;
    if (scanf_s("%d", &n) == 1) {
        A* FINDorder = findorder(head, n);
        if (FINDorder) {
            printf("%d\n", FINDorder->num);
        }
        else {
            printf("未找到对应序号的节点！\n");
        }
    }

    int m;
    if (scanf_s("%d", &m) == 1) {
        A* FINDpoint = findpoint(head, m);
        if (FINDpoint) {
            printf("%d\n", FINDpoint->num);
        }
        else {
            printf("未找到对应值的节点！\n");
        }
    }

    int addorder, addnum;
    if (scanf_s("%d %d", &addorder, &addnum) == 2) {
        head = add(head, addorder, addnum);
        printf("插入后：\n");
        print(head);
    }

    int deleteorder;
    if (scanf_s("%d", &deleteorder) == 1) {
        head = Delete(head, deleteorder);
        printf("删除后：\n");
        print(head);
    }

    // 释放链表内存
    freeList(head);

    return 0;
}*/





/*#include <stdio.h>
#include <stdlib.h>

// 定义结构体point，用于表示链表节点
// 节点包含一个整型数据成员num和一个指向下一个节点的指针next
typedef struct point {
    int num;
    struct point* next;
} A;

// 创建一个新的链表节点
// 参数num是要赋给新节点的数据值
// 返回创建好的新节点的指针
A* creatpoint(int num) {
    // 为新节点分配内存空间，大小为结构体A的大小
    A* newpoint = (A*)malloc(sizeof(A));
    // 将传入的数值赋给新节点的数据成员num
    newpoint->num = num;
    // 新节点的next指针初始化为NULL，表示当前节点为链表末尾
    newpoint->next = NULL;
    return newpoint;
}
// 根据给定的数组创建一个链表
// 参数Array是存放节点数据的整型数组，len是数组长度
// 如果数组长度为0，则返回NULL表示空链表，否则创建链表并返回头节点指针
A* creatlist(int* Array, int len) {
    // 如果数组长度为0，直接返回空链表
    if (len == 0) return NULL;
    // 创建链表的头节点，数据为数组的第一个元素
    A* head = creatpoint(Array[0]);
    // 创建一个指针p，初始指向头节点，用于遍历链表并添加后续节点
    A* p = head;
    // 从数组的第二个元素开始（索引为1），循环创建并添加节点到链表中
    for (int i = 1; i < len; i++) {
        // 创建新节点，并将其连接到当前节点p的后面
        p->next = creatpoint(Array[i]);
        // 将指针p移动到刚添加的新节点上，以便后续继续添加节点
        p = p->next;
    }
    return head;
}

// 遍历并打印链表中的所有节点数据
// 参数head是链表的头节点指针
void print(A* head) {
    // 创建一个指针p，初始指向头节点，用于遍历链表
    A* p = head;
    // 只要指针p不为NULL，说明还没遍历完链表
    while (p) {
        // 打印当前节点的数据
        printf("%d", p->num);
        // 如果当前节点不是链表的最后一个节点（即还有下一个节点），则打印一个空格作为分隔
        if (p->next) {
            printf(" ");
        }
        // 将指针p移动到下一个节点
        p = p->next;
    }
    // 遍历完链表后，换行
    printf("\n");
}

// 在链表中查找第n个节点（按顺序，从1开始计数）
// 参数head是链表的头节点指针，n是要查找的节点顺序号
// 如果找到了第n个节点，则返回该节点的指针，否则返回NULL
A* findorder(A* head, int n) {
    // 创建一个指针p，初始指向头节点，用于遍历链表
    A* p = head;
    int i;
    // 从第一个节点开始（索引为1），循环查找第n个节点
    // 只要还没找到第n个节点并且当前节点指针不为NULL，就继续向后查找
    for (i = 1; i < n && p; i++) {
        // 将指针p移动到下一个节点
        p = p->next;
    }
    // 如果找到了第n个节点（即循环结束时i等于n），则返回该节点指针，否则返回NULL
    if (i == n) {
        return p;
    }
    else {
        return NULL;
    }  
}

// 在链表中查找数据值为n的节点
// 参数head是链表的头节点指针，n是要查找的节点的数据值
// 如果找到了数据值为n的节点，则返回该节点的指针，否则返回NULL
A* findpoint(A* head, int n) {
    // 创建一个指针p，初始指向头节点，用于遍历链表
    A* p = head;
    // 只要指针p不为NULL并且当前节点的数据值不等于要查找的数据值n，就继续向后查找
    while (p && p->num != n) {
        p = p->next;
    }
    return p;
}

// 在链表的指定位置插入一个新节点
// 参数head是链表的头节点指针，addorder是要插入的位置（顺序号，从1开始计数），addnum是要插入新节点的数据值
// 返回插入节点后的链表头节点指针
A* add(A* head, int addorder, int addnum) {
    // 创建一个新节点，数据值为addnum
    A* newpoint = creatpoint(addnum);
    // 如果要插入的位置是第一个位置（addorder为1）
    if (addorder == 1) {
        // 将新节点的next指针指向原来的头节点，使新节点成为链表的头节点
        newpoint->next = head;
        return newpoint;
    }
    // 查找要插入位置的前一个节点（顺序号为addorder - 1）
    A* p = findorder(head, addorder - 1);
    // 如果找到了前一个节点
    if (p) {
        // 将新节点的next指针指向当前位置的节点（即原来前一个节点的下一个节点）
        newpoint->next = p->next;
        // 将前一个节点的next指针指向新插入的节点，完成插入操作
        p->next = newpoint;
    }
    else {
        // 如果没找到合适的插入位置（前一个节点不存在），打印错误信息
        printf("Error");
        // 释放刚才创建的新节点的内存空间，因为插入失败不需要它了
        free(newpoint);
    }
    return head;
}

// 在链表中删除指定顺序号的节点
// 参数head是链表的头节点指针，deleteorder是要删除的节点的顺序号（从1开始计数）
// 返回删除节点后的链表头节点指针
A* Delete(A* head, int deleteorder) {
    // 如果要删除的是第一个节点（deleteorder为1）
    if (deleteorder == 1) {
        // 先保存当前头节点的指针
        A* temp = head;
        // 将头节点指针指向下一个节点，即删除原来的头节点
        head = head->next;
        // 释放原来头节点的内存空间
        free(temp);
        return head;
    }
    // 查找要删除节点的前一个节点（顺序号为deleteorder - 1）
    A* p = findorder(head, deleteorder - 1);
    // 如果找到了前一个节点并且该节点的下一个节点存在（即要删除的节点存在）
    if (p && p->next) {
        // 保存要删除的节点的指针
        A* temp = p->next;
        // 将前一个节点的next指针指向要删除节点的下一个节点，跳过要删除的节点
        p->next = p->next->next;
        // 释放要删除节点的内存空间
        free(temp);
    }
    else {
        // 如果没找到合适的删除位置（前一个节点不存在或者要删除的节点不存在），打印错误信息
        printf("Error");
    }
    return head;
}

int main() {
    // 定义一个足够大的整型数组，用于存放输入的链表节点数据
    int Array[100];
    int i = 0;
    // 循环从标准输入读取整数，直到遇到输入的整数为0为止
    // scanf_s是更安全的输入函数，在一些编译器环境下（如Visual Studio）推荐使用，用于防止缓冲区溢出等问题
    while (scanf_s("%d", &Array[i]) && Array[i] != 0) {
        i++;
    }
    // 根据输入的数组创建链表，返回链表的头节点指针
    A* head = creatlist(Array, i);

    // 打印链表中的所有节点数据
    print(head);

    int n;
    // 从标准输入读取一个整数n，用于后续查找第n个节点
    scanf_s("%d", &n);
    // 在链表中查找第n个节点
    A* FINDorder = findorder(head, n);
    // 如果找到了第n个节点，则打印该节点的数据值，否则打印错误信息
    if (FINDorder) {
        printf("%d\n", FINDorder->num);
    }
    else {
        printf("Error");
    }

    int x;
    // 从标准输入读取一个整数x，用于后续查找数据值为x的节点
    scanf_s("%d", &x);
    // 在链表中查找数据值为x的节点
    A* FINDpoint = findpoint(head, x);
    // 如果找到了该节点
    if (FINDpoint) {
        int xuhao = 1;
        A* temp = head;
        // 通过循环遍历链表，计算找到的节点在链表中的顺序号（从1开始计数）
        while (temp != FINDpoint) {
            temp = temp->next;
            xuhao++;
        }
        // 打印节点的顺序号和数据值
        printf("%d %d\n", xuhao, FINDpoint->num);
    }
    else {
        // 如果没找到该节点，打印错误信息
        printf("Error");
    }

    int addorder, addpoint;
    // 从标准输入读取要插入节点的位置和数据值
    scanf_s("%d %d", &addorder, &addpoint);
    // 在链表的指定位置插入新节点
    head = add(head, addorder + 1, addpoint);
    // 打印插入节点后的链表
    print(head);

    scanf_s("%d", &n);
    // 在链表中删除指定顺序号的节点
    head = Delete(head, n);
    // 打印删除节点后的链表
    print(head);

    // 释放链表中所有节点的内存空间，防止内存泄漏
    A* p = head;
    A* next;
    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    printf("本程序由赵广雨开发，学号：2400310428");
    return 0;
}
/*#include <stdio.h>
#include <stdlib.h>

typedef struct point {
    int num;
    struct point* next;
} A;

A* creatpoint(int num) {
    A* newpoint = (A*)malloc(sizeof(A));
    newpoint->num = num;
    newpoint->next = NULL;
    return newpoint;
}

A* creatlist(int* Array, int len) {
    if (len == 0) return NULL;
    A* head = creatpoint(Array[0]);
    A* p = head;
    for (int i = 1; i < len; i++) {
        p->next = creatpoint(Array[i]);
        p = p->next;
    }
    return head;
}

void print(A* head) {
    A* p = head;
    while (p) {
        printf("%d", p->num);
        if (p->next) {
            printf(" ");
        }
        p = p->next;
    }
    printf("\n");
}

A* findorder(A* head, int n) {
    A* p = head;
    int i;
    for (i = 1; i < n && p; i++) {
        p = p->next;
    }
    if (i == n) {
        return p;
    }
    else {
        return NULL;
    }
}

A* findpoint(A* head, int n) {
    A* p = head;
    while (p && p->num != n) {
        p = p->next;
    }
    return p;
}

A* add(A* head, int addorder, int addnum) {
    A* newpoint = creatpoint(addnum);
    if (addorder == 1) {
        newpoint->next = head;
        return newpoint;
    }
    A* p = findorder(head, addorder - 1);
    if (p) {
        newpoint->next = p->next;
        p->next = newpoint;
    }
    else {
        printf("Error");
        free(newpoint);
    }
    return head;
}

A* Delete(A* head, int deleteorder) {
    if (deleteorder == 1) {
        A* temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    A* p = findorder(head, deleteorder - 1);
    if (p && p->next) {
        A* temp = p->next;
        p->next = p->next->next;
        free(temp);
    }
    else {
        printf("Error");
    }
    return head;
}

int main() {
    int Array[100];
    int i = 0;
    while (scanf_s("%d", &Array[i]) && Array[i] != 0) {
        i++;
    }
    A* head = creatlist(Array, i);

    print(head);

    int n;
    scanf_s("%d", &n);
    A* FINDorder = findorder(head, n);
    if (FINDorder) {
        printf("%d\n", FINDorder->num);
    }
    else {
        printf("Error");
    }

    int x;
    scanf_s("%d", &x);
    A* FINDpoint = findpoint(head, x);
    if (FINDpoint) {
        int xuhao = 1;
        A* temp = head;
        while (temp != FINDpoint) {
            temp = temp->next;
            xuhao++;
        }
        printf("%d %d\n", xuhao, FINDpoint->num);
    }
    else {
        printf("Error");
    }

    int addorder, addpoint;
    scanf_s("%d %d", &addorder, &addpoint);
    head = add(head, addorder + 1, addpoint);
    print(head);

    scanf_s("%d", &n);
    head = Delete(head, n);
    print(head);

    A* p = head;
    A* next;
    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    printf("本程序由赵广雨开发，学号：2400310428");
    return 0;
}*/
#include <stdio.h>
#include <stdlib.h>

typedef struct point {
    int num;
    struct point* next;
} A;

A* creatpoint(int num) {
    A* newpoint = (A*)malloc(sizeof(A));
    newpoint->num = num;
    newpoint->next = NULL;
    return newpoint;
}

A* creatlist(int* Array, int len) {
    if (len == 0) return NULL;
    A* head = creatpoint(Array[0]);
    A* p = head;
    for (int i = 1; i < len; i++) {
        p->next = creatpoint(Array[i]);
        p = p->next;
    }
    return head;
}

void print(A* head) {
    A* p = head;
    while (p) {
        printf("%d", p->num);
        if (p->next) {
            printf(" ");
        }
        p = p->next;
    }
    printf("\n");
}

A* findorder(A* head, int n) {
    A* p = head;
    int i;
    for (i = 1; i < n && p; i++) {
        p = p->next;
    }
    if (i == n) {
        return p;
    }
    else {
        return NULL;
    }
}

A* findpoint(A* head, int n) {
    A* p = head;
    while (p && p->num != n) {
        p = p->next;
    }
    return p;
}

A* add(A* head, int addorder, int addnum) {
    A* newpoint = creatpoint(addnum);
    if (addorder == 1) {
        newpoint->next = head;
        return newpoint;
    }
    A* p = findorder(head, addorder - 1);
    if (p) {
        newpoint->next = p->next;
        p->next = newpoint;
    }
    else {
        printf("Error");
        free(newpoint);
    }
    return head;
}

A* Delete(A* head, int deleteorder) {
    if (deleteorder == 1) {
        A* temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    A* p = findorder(head, deleteorder - 1);
    if (p && p->next) {
        A* temp = p->next;
        p->next = p->next->next;
        free(temp);
    }
    else {
        printf("Error");
    }
    return head;
}

int main() {
    int Array[100];
    int i = 0;
    while (scanf_s("%d", &Array[i]) && Array[i] != 0) {
        i++;
    }
    A* head = creatlist(Array, i);

    print(head);

    int n;
    scanf_s("%d", &n);
    A* FINDorder = findorder(head, n);
    if (FINDorder) {
        printf("%d\n", FINDorder->num);
    }
    else {
        printf("Error");
    }

    int x;
    scanf_s("%d", &x);
    A* FINDpoint = findpoint(head, x);
    if (FINDpoint) {
        int xuhao = 1;
        A* p = head;
        while (p != FINDpoint) {
            p = p->next;
            xuhao++;
        }
        printf("%d %d\n", xuhao, FINDpoint->num);
    }
    else {
        printf("Error");
    }

    int addorder, addpoint;
    scanf_s("%d %d", &addorder, &addpoint);
    head = add(head, addorder + 1, addpoint);
    print(head);

    scanf_s("%d", &n);
    head = Delete(head, n);
    print(head);

    A* p = head;
    A* next;
    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    printf("本程序由赵广雨开发，学号：2400310428");

    return 0;
}
