//#include <stdio.h>
//#include<stdlib.h>
//
///*此处是顺序栈数据结构定义*/
//typedef int DataType;
//struct seqStack
//{//有3个数据成员
//    int MAXNUM;//用于记录顺序栈中能存放的最大元素个数的 整型 MAXNUM   
//    int top;//用于存放顺序栈的栈顶位置，初始化为0或-1 均可  整型  curNum
//    DataType* element;//用于存放顺序栈数据元素的连续空间的起始地址  
//};
//
//typedef struct seqStack* PseqStack;
////第一关
//PseqStack createNullStack_seq(int m)
//{//此处填写代码，创建一个空的顺序栈，能存放的最大元素个数为 m,栈顶top设置为0
// //若m=0，则返回NULL 
//    if (m <=0) {
//        return NULL;
//    }
//    PseqStack s = (PseqStack)malloc(sizeof(struct seqStack));
//    s->element = (DataType*)malloc(m * sizeof(DataType));
//    s->MAXNUM = m;
//    s->top = 0;
//    return s;
//}
//
////第二关
//int isNullStack_seq(PseqStack L)
//{
//    //判断顺序栈是否为空，若为空，返回值为1，否则返回值为0,若栈不存在，则返回-1
//    if (L == NULL) {
//        return -1;
//    }
//    if (L->top == 0) {
//        return 1;
//    }
//    else {
//        return 0;
//    }
//}
//
//
////第三关 
//int isFullStack_seq(PseqStack L)
//{
//    //判断顺序栈是否已满，若已满，返回值为1，否则返回值为0
//    if (L == NULL) {
//        return 0;
//    }
//    if (L->top == L->MAXNUM) {
//        return 1;
//    }
//    else {
//        return 0;
//    }
//}
//
//
////第四关
//int push_seq(PseqStack L, DataType x)
//{//在顺序栈中插入数据元素x，若插入不成功，返回0；插入成功返回值为1
//    if (L == NULL || L->top == L->MAXNUM) {
//        return 0;
//    }
//    L->element[L->top++] = x;
//    return 1;
//}
//
//
//
////第五关
//DataType pop_seq(PseqStack L)
//{//弹栈并返回删除元素，若栈为空，则返回-1
//    if (L == NULL || L->top == 0) {
//        return -1;
//    }
//    return L->element[--L->top];
//}
//
////第六关
//DataType top_seq(PseqStack L)
//{// 取栈顶元素返回，若栈为空，则返回-1
//    if (L == NULL || L->top == 0) {
//        return -1;
//    }
//    return L->element[L->top - 1];
//}
//
////销毁顺序栈，释放栈所占存储空间
//int destroystack_seq(PseqStack L)
//{
//    //返回值为销毁的栈中现有数据元素的个数，若待销毁的线性表不存在，则返回0
//    if (L == NULL) {
//        return 0;
//    }
//    int num = L->top;
//    free(L->element);
//    free(L);
//    return num;
//}
//
//
////第七关
////使用已实现的栈操作，实现数制转换
//
//void print(PseqStack L)
//{
//    //逐个弹出栈L中的数据元素并输出，输出数据间不需要任何间隔符号
//    if (!isNullStack_seq(L)) {
//        while (!isNullStack_seq(L)) {
//            int num = pop_seq(L);
//            if (num >= 10 && num <= 15) {
//                printf("%c", 'A' + (num - 10));
//            }
//            else {
//                printf("%d", num);
//            }
//        }
//    }
//}
//
//void convert(int data, int k)
//{
//    //利用栈实现将data转换为k进制，k可能是2，8，16. 在本函数内实现转换并调用print函数输出转换后的结果
//    //十六进制时输出 A ,B ,C, D,E,F 使用大写字母
//    if (data == 0) {
//        printf("0");
//        return;
//    }
//    PseqStack s = createNullStack_seq(30);
//    int mod;
//    while (data != 0) {
//        mod = data % k;
//        push_seq(s, mod);
//        data /= k;
//    }
//
//    print(s);
//    destroystack_seq(s);
//}




//#include <stdio.h>
//#include <stdlib.h>
//
///*此处是链栈数据结构定义*/
//typedef int DataType;
//struct node
//{
//    DataType  info;
//    struct node* link;
//};
//
//typedef struct node* PNode;
//
//struct LinkStack {
//    PNode  top;
//};
//typedef struct LinkStack* PLinkStack;
//
//
////第一关
//PLinkStack createNullStack_link()
//{//此处填写代码，创建一个空的链栈 
//
//    PLinkStack s = (PLinkStack)malloc(sizeof(struct LinkStack));
//
//    s->top = NULL;
//    return s;
//
//}
//
////第二关
//int isNullStack_link(PLinkStack L)
//{
//    //判断栈是否为空，若为空，返回值为1，否则返回值为0,若栈不存在，则返回-1
//    if (L == NULL) {
//        return -1;
//    }
//    if (L->top == NULL) {
//        return 1;
//    }
//    else {
//        return 0;
//    }
//}
//
//
//
//
////第三关
//int push_link(PLinkStack L, DataType x)
//{//在栈中插入数据元素x，若插入不成功，返回0；插入成功返回值为1
//    if (L == NULL) { return 0; }
//    PNode p = (PNode)malloc(sizeof(struct node));
//    p->info = x;
//    p->link = L->top;
//    L->top = p;
//    return 1;
//}
//
//
//
////第四关
//DataType pop_link(PLinkStack L)
//{//弹栈并返回删除元素，若栈为空，则返回-1
//    if (L == NULL||isNullStack_link(L)==1){
//        return -1;
//    }
//    PNode p = L->top;
//    int num = p->info;
//    L->top = p->link;
//    free(p);
//    return num;
//
//}
//
////第五关
//DataType top_link(PLinkStack L)
//{// 取栈顶元素返回，若栈为空，则返回-1
//    if (L == NULL || isNullStack_link(L)==1) {
//        return -1;
//    }
//    int num;
//    num = L->top->info;
//    return num;
//
//}
//
//
////销毁栈，释放栈所占存储空间
//int destroystack_link(PLinkStack L)
//{
//    //返回值为销毁的栈中现有数据元素的个数，若待销毁的线性表不存在，则返回0
//    int cnt = 0;
//    if (L == NULL) return 0;
//    struct node* p = L->top, * q;
//    
//    while (p!= NULL)
//    {
//        q = p->link;
//        cnt++;
//        free(p);
//        p = q;
//    }
//    free(L);
//    return cnt;
//}
//
////第六关
//
//int  balance_symbol(char* s)
//{//在此处填写代码完成符号配对判断，若配对，返回值为1，否则返回值为0
//    PLinkStack stack = createNullStack_link();
//    int i = 0;
//    while (s[i] != '\0') {
//        char c = s[i];
//        if (c == '(' || c == '{' || c == '[') {
//            push_link(stack, c);
//        }
//        else if (c == ')' || c == '}' || c == ']') {
//            char top = pop_link(stack);
//            if ((c == ')' && top != '(') ||
//                (c == '}' && top != '{') ||
//                (c == ']' && top != '[')) {
//                destroystack_link(stack);
//                return 0;
//            }
//        }
//        i++;
//    }
//    if (isNullStack_link(stack) == 1) {
//        destroystack_link(stack);
//        return 1;
//    }
//    else {
//        destroystack_link(stack);
//        return 0;
//    }
//}




//
//#include <stdio.h>
//#include<stdlib.h>
//
///*此处是顺序队列数据结构定义*/
//typedef int DataType;
//struct seqQueue//请完成数据结构定义
//{
//    int MAXNUM;
//    int front, rear;
//    DataType* element;
//};
//
//typedef struct seqQueue* PseqQueue;
////第一关
//PseqQueue createNullQueue_seq(int m)
//{//此处填写代码，创建一个空的顺序队列，能存放的最大元素个数为 m
// //若m=0，则返回NULL 
//    if (m == 0) {
//        return NULL;
//    }
//    PseqQueue q = (PseqQueue)malloc(sizeof(struct seqQueue));
//    q->element = (DataType*)malloc(m * sizeof(DataType));
//    q->front = 0;
//    q->rear = 0;
//    q->MAXNUM = m;
//    return q;
//}
//
////第二关
//int isNullQueue_seq(PseqQueue Q)
//{
//    //判断顺序（环形）队列是否为空，若为空，返回值为1，否则返回值为0,若队列不存在，则返回-1
//    if (Q == NULL) { return -1; }
//    if (Q->front == Q->rear) {
//        return 1;
//    }
//    else {
//        return 0;
//    }
//}
//
//
////第三关 
//int isFullQueue_seq(PseqQueue Q)
//{
//    //判断环形队列是否已满，若已满，返回值为1，否则返回值为0
//    if (Q == NULL) { return 0; }
//    if ((Q->rear + 1) % Q->MAXNUM == Q->front) {
//        return 1;
//    }
//    else {
//        return 0;
//    }
//
//}
//
//
////第四关
//int enQueue_seq(PseqQueue Q, DataType x)
//{//在环形队列中插入数据元素x，若插入不成功，返回0；插入成功返回值为1
//    if (Q == NULL || isFullQueue_seq(Q) == 1) {
//        return 0;
//    }
//    Q->element[Q->rear] = x;
//    Q->rear = (Q->rear + 1) % Q->MAXNUM;
//    return 1;
//}
//
//
//
////第五关
//DataType delQueue_seq(PseqQueue Q)
//{//出队并返回删除元素，若队列为空，则返回-1
//    if (Q == NULL || isNullQueue_seq(Q) == 1) {
//        return -1;
//    }
//    int num;
//    num = Q->element[Q->front];
//    Q->front = (Q->front + 1) % Q->MAXNUM;
//    return num;
//}
//
////第六关
//DataType front_seq(PseqQueue Q)
//{// 取队首元素返回，若队列为空，则返回-1
//    if (Q == NULL || isNullQueue_seq(Q) == 1) {
//        return -1;
//    }
//    return Q->element[Q->front];
//}
//
////销毁顺序队列，释放队列所占存储空间
//int destroyQueue_seq(PseqQueue Q)
//{
//    //返回值为销毁的栈中现有数据元素的个数，若待销毁的线性表不存在，则返回0
//    if (Q == NULL) { return 0; }
//    int count;
//    count = (Q->rear - Q->front + Q->MAXNUM) % Q->MAXNUM;
//    free(Q->element);
//    free(Q);
//    return count;
//}
//
//
////第七关
//void queueApp(int a[], int n)
//{
//    //参数用于传递顾客编号和顾客人数，输出顾客接受服务后离开顺序
//    PseqQueue A = createNullQueue_seq(n);
//    PseqQueue B = createNullQueue_seq(n);
//    for (int i = 0; i < n; i++) {
//        if (a[i] % 2 == 0) { 
//            enQueue_seq(B, a[i]);
//        }
//        else {  
//            enQueue_seq(A, a[i]);
//        }
//    }
//    while (isNullQueue_seq(A) != 1 || isNullQueue_seq(B) != 1) {
//        for (int i = 0; i < 2; i++) {
//            if (isNullQueue_seq(A) != 1) {
//                int numberA = delQueue_seq(A);
//                printf("%d ", numberA);
//            }
//        }
//
//        if (isNullQueue_seq(B) != 1) {
//            int num = delQueue_seq(B);
//            printf("%d ", num);
//
//        }
//    }
//        destroyQueue_seq(A);
//        destroyQueue_seq(B);
//
//}










#include <iostream>
using namespace std;
#include <string.h>

typedef char DataType;


//队列数据元素结构
typedef struct node
{
    DataType info;
    struct node* next;
}QueueData;

typedef struct queueRecord {
    QueueData* front, * rear;
}LINKQUEUE;

typedef struct queueRecord* PLinkQueue;

PLinkQueue createEmptyQueue_link()
{
    //创建一个空队列，实质：生成一个LINKQUEUE类型的结点，并给front 和 rear 成员赋值
     //请在此处填写代码，完成相应功能
     /*-------begin----------*/
    PLinkQueue Q = (PLinkQueue)malloc(sizeof(struct queueRecord));
    Q->front = NULL;
    Q->rear = NULL;
    return Q;
     /*-------end----------*/

}

int isEmptyQueue_link(PLinkQueue  queue)
{ //判定队列是否为空，实质： 看队列的front指针是否为空，若为空，则队列为空

  //请在此处填写代码，完成相应功能
    /*-------begin----------*/
    if (queue->front == NULL) {
        return 1;
    }
    else { return 0; }


    /*-------end----------*/
}

void enQueue_link(DataType x, PLinkQueue queue)
{
    //将数据元素x插入队尾。实质：生成一个struct node类型的结点，并给相应成员赋值后插入队尾
     //请在此处填写代码，完成相应功能
     /*-------begin----------*/
    QueueData* q = (QueueData*)malloc(sizeof(QueueData));
    q->info = x;
    q->next = NULL;
    if (isEmptyQueue_link(queue)) {
        queue->front = q;
        queue->rear = q;
    }
    else { 
        queue->rear->next = q;
        queue->rear = q;
    }
}
   /*-------end----------*/


void enQueue_link(QueueData* p, PLinkQueue Q)
{
    //本函数的功能是将 struct node 类型的结点插入队尾，与enQueue_link(DataType x, PLinkQueue queue)的区别是，不需要生成结点

       //请在此处填写代码，完成相应功能
      /*-------begin----------*/
    p->next = NULL; 
    if (isEmptyQueue_link(Q)) {
        Q->front = p;
        Q->rear = p;
    }
    else { 
        Q->rear->next = p;
        Q->rear = p;
    }
      /*-------end----------*/
}

DataType deQueue_link(PLinkQueue Q)
{
    //出队，实质： 取出Q队列的队首结点，返回该结点的数据元素，并将该结点使用enQueue_link(QueueData *p,PLinkQueue Q)插入队尾
    //本函数为针对本实验特殊设计，可实现秘钥的循环使用
    //请在此处填写代码，完成相应功能
   /*-------begin----------*/
    QueueData* q = Q->front;
    char c = q->info;
    Q->front = Q->front->next;
    if (Q->front == NULL) {
        Q->rear = NULL;
    }
    enQueue_link(q, Q); // 将取出的节点插入队尾
    return c;

   /*-------end----------*/

}

void decrypt(char src[], char key[], char dest[])
{
    /*  参数： src 放的是源文 ； key 放的是秘钥 ； dest 放加密后的密文
       加密函数： 步骤提示
       1. 初始化一个空队列Q
       2. 将key数组的元素逐个插入队列Q
       3. 逐个访问src数组的源文，并加密， 使用deQueue_link(Q)函数可得到队首秘钥，并使秘钥循环使用
    */
    PLinkQueue Q = createEmptyQueue_link();
    for (int i = 0; key[i] != '\0'; i++) {
        enQueue_link(key[i], Q);
    }
    int i;
    for (i = 0; src[i] != '\0'; i++) {
        char c = deQueue_link(Q);
        dest[i] = c-'0' + src[i];
    }
    dest[i] = '\0';
}


int main(void)
{
    char src[80], key[20], dest[80];

    cin >> src;

    cin >> key;
    decrypt(src, key, dest);
    cout << dest;
}