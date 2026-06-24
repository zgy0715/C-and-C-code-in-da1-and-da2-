//#include <stdio.h>
//#include <stdlib.h>
//struct node
//{//链表结点类型，包含一个存放整型数据的 data 成员，和指向前驱和后继结点的指针
//    int data;
//    struct node* llink, * rlink;
//};
//
//struct Hnode
//{
//    //双向链表头结点,有两个指针成员，分别指向双向链表的第一个结点和最后一个结点
//    struct node* head, * tail;
//};
//
////第二关代码
//struct Hnode* createDlist()
//{//函数功能：创建一个带头结点的双向链表，tail指向尾结点；head指针指向第一个结点，返回值是指向头结点的指针
//    struct Hnode* L = (struct Hnode*)malloc(sizeof(struct Hnode));
//    L->head = NULL;
//    L->tail = NULL;
//    return L;
//}
//
//void insertDlist(struct Hnode* list, int insData)
//{
//    //在双向链表的表头插入数据  
//    struct node* newnode = (struct node*)malloc(sizeof(struct node));
//    newnode->data = insData;
//    newnode->llink = NULL;
//    newnode->rlink = list->head;
//    if (list->head != NULL)
//    {
//        list->head->llink = newnode;
//    }
//    else
//    {
//        list->tail = newnode;
//    }
//    list->head = newnode;
//}
//
//int deleteData(struct Hnode* list, int delData)
//{
//    //在双向链表中删除值为delData的第一个结点，若删除成功返回1，否则返回0
//    struct node* p = list->head;
//    while (p != NULL && p->data != delData) {
//        p = p->rlink;
//    }
//    if (p == NULL) { return 0; }
//    if (p->llink != NULL) {
//        p->llink->rlink = p->rlink;
//    }
//    else {
//        list->head = p->rlink;
//    }
//    if (p->rlink != NULL) {
//        p->rlink->llink = p->llink;
//    }
//    else
//    {
//        list->tail = p->llink;
//    }
//    free(p);
//    return 1;
//}
//
//void printDlist(struct Hnode* list)
//{
//    //输出双向循环链表中各数据元素的值，每输出一个数据元素换行
//    struct node* p = list->head;
//    while (p != NULL) {
//        printf("%d\n", p->data);
//        p = p->rlink;
//    }
//}
//
//int destroyDlist(struct Hnode* list)
//{//释放双向链表占用的存储空间，释放所有结点,返回释放的结点数，不含list本身
//    int i = 0;
//    struct node* p = list->head;
//    struct node* temp;
//    while (p != NULL) {
//        temp = p->rlink;
//        free(p);
//        i++;
//        p = temp;
//    }
//    list->head = NULL;
//    list->tail = NULL;
//    return i;
//}





//#include <stdio.h>
//#include <stdlib.h>
//struct node
//{//链表结点类型，包含一个存放整型数据的 data 成员，和一个指向下一个结点的next成员
//    int data;
//    struct node* next;
//};
//
////第一关代码
//struct node* createRlist()
//{//函数功能：创建一个有一个空循环链表，返回值为头指针
//    struct node* L = (struct node*)malloc(sizeof(struct node));
//    L->next = L;
//    return L;
//}
//
//
//struct node* insertOrder(struct node* list, int insData)
//{
//    //在单向递增有序的循环链表（表头指针list）中插入数据元素insData，使之依然有序 。返回值是头指针
//    struct node* newnode = (struct node*)malloc(sizeof(struct node));
//    newnode->data = insData;
//    struct node* p = list;
//    while (p->next != list && p->next->data <= insData) {
//        p = p->next;
//    }
//    newnode->next=p->next;
//    p->next = newnode;
//    return list;
//}
//
//int deleteData(struct node* list, int delData)
//{
//    //在单向递增有序循环链表（表头指针list）中删除所有值为delData的结点,返回值为删除结点的个数
//    int i = 0;
//    struct node* p = list;
//    struct node* temp;
//    while (p->next != list) {
//        if (p->next->data == delData) {
//            temp = p->next;
//            p->next = temp->next;
//            free(temp);
//            i++;
//        }
//        else {
//            p = p->next;
//        }
//    }
//    return i;
//}
//
//void printRlist(struct node* list)
//{
//    //从链表第一个结点开始输出单向循环链表中各数据元素的值，每输出一个数据元素空一格
//    struct node* p = list->next;
//    while (p != list) {
//        printf("%d ", p->data);
//        p = p->next;
//    }
//}
//
//int destroyRlist(struct node* list)
//{
//    //从第一个结点开始释放循环链表各结点占用的空间,返回值为最后一个结点的值
//   struct node *p = list->next, *q;
//    int last;
//    while (p != list) {
//        q = p;
//        p = p->next;
//        if (p == list) {
//            last = q->data;
//        }
//        free(q);
//    }
//    list->next = list;
//    return last;
//}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//#include <stdio.h>
//#include <stdlib.h>
//struct node
//{//链表结点类型，包含一个存放整型数据的 data 成员，和一个指向下一个结点的next成员
//    int data;
//    struct node* next;
//};
//
//struct node* mycreateList()
//{//函数功能：创建一个只有一个头结点的空链表，头节点的数据域赋值为0，并将表头结点的地址返回
//    struct node* head = (struct node*)malloc(sizeof(struct node));
//    head->data = 0;
//    head->next = NULL;
//    return head;
//}
//
//
//void myinsertHead(struct node* head, int insData)
//{
//    /*函数功能：实现在head为表头的链表中使用头插法，插入数据元素insData*/
//    struct node* p;
//    p = (struct node*)malloc(sizeof(struct node));
//    p->data = insData;
//    p->next = head->next;
//    head->next = p;
//}
//
//void myinsertTail(struct node* head, int insData)
//{
//    /*在head为表头的单链表表尾插入数据元素insData*/
//    struct node* p, * q;
//    p = (struct node*)malloc(sizeof(struct node));
//    p->data = insData;
//    p->next = NULL;
//    q = head;
//    while (q->next != NULL)
//        q = q->next;
//    q->next = p;
//}
//
//void myprintList(struct node* L)
//{
//    /*输出head为表头的链表中的数据元素，每输出一个数据空一格*/
//    struct node* p = L->next;
//    while (p)
//    {
//        printf("%d ", p->data);
//        p = p->next;
//    }
//}
//void genNumber(struct node* A, int num)
//{//本函数用于接收输入的大数的各个位，返回大数链表表头，可使用上面已实现的链表插入函数
///*------begin---------*/
//    int data;
//    for (int i = 0; i < num; i++) {
//        scanf("%d", &data);
//        myinsertTail(A, data);
//    }
///*------end---------*/
//}
//
//struct node* addNumber(struct node* A, struct node* B)
//{
//    //此处实现函数求两数相加，并返回和值链表的表头；
//    /*------begin---------*/
//
//
//
//
//
//  /*------end---------*/
//}
/****************************************************************************************************************************************/


//
//#ifndef _LAB1_H_
//#define  _LAB1_H_
//#include <stdlib.h>
//#include <stdio.h> 
////存放多项式某项的结点结构 
//struct node
//{
//    int exp;  // 表示指数
//    int coef; //表示系数
//    struct node* next;  //指向下一个结点的指针 
//};
//
//typedef  struct node* PNODE;
//
///*
//  函数功能：生成多项式
//  函数名：createPoly
//  函数参数：无
//  返回值：指向多项式的头指针
//*/
//PNODE createPoly(void)
//{
//    /**********  Begin **********/
//    PNODE head = (PNODE)malloc(sizeof(struct node));
//    head->next = NULL;
//    int l, r;
//    scanf("%d %d", &l, &r);
//    while (l != 0 || r != 0) {
//        if (l == 0) {
//            scanf("%d %d", &l, &r);
//            continue;
//        }
//        PNODE newnode = (PNODE)malloc(sizeof(struct node));
//        newnode->coef = l;
//        newnode->exp = r;
//        newnode->next = NULL;
//
//        PNODE p = head;
//        PNODE q = head->next;
//        while (q != NULL && q->exp < r) {
//            p = q;
//            q = q->next;
//        }
//        newnode->next = q;
//        p->next = newnode;
//        scanf("%d %d", &l, &r);
//    }
//    return head;
//    /**********  End  **********/
//}
//
///*
//   函数功能：进行多项式相加
//   函数名：addPoly
//   函数参数：polyAddLeft ：加法左边多项式头指针, polyAddRight：加法右边多项式头指针
//   返回值：指向结果多项式的头指针
//*/
//PNODE addPoly(PNODE polyAddLeft, PNODE polyAddRight)
//{
//    /**********  Begin **********/
//    PNODE result = (PNODE)malloc(sizeof(struct node));
//    result->next = NULL;
//    PNODE p = result;
//
//    PNODE l = polyAddLeft->next;
//    PNODE r = polyAddRight->next;
//
//    // 同时遍历两个多项式，按指数比较并合并
//    while (l != NULL && r != NULL) {
//        if (l->exp < r->exp) {
//            PNODE temp = (PNODE)malloc(sizeof(struct node));
//            temp->coef = l->coef;
//            temp->exp = l->exp;
//            temp->next = NULL;
//            p->next = temp;
//            p = p->next;
//            l = l->next;
//        }
//        else if (l->exp > r->exp) {
//            PNODE temp = (PNODE)malloc(sizeof(struct node));
//            temp->coef = r->coef;
//            temp->exp = r->exp;
//            temp->next = NULL;
//            p->next = temp;
//            p = p->next;
//            r = r->next;
//        }
//        else {
//            int sum = l->coef + r->coef;
//            if (sum != 0) { 
//                PNODE temp = (PNODE)malloc(sizeof(struct node));
//                temp->coef = sum;
//                temp->exp = l->exp;
//                temp->next = NULL;
//                p->next = temp;
//                p = p->next;
//            }
//            l = l->next;
//            r = r->next;
//        }
//    }
//
//    while (l != NULL) {
//        PNODE temp = (PNODE)malloc(sizeof(struct node));
//        temp->coef = l->coef;
//        temp->exp = l->exp;
//        temp->next = NULL;
//        p->next = temp;
//        p = p->next;
//        l = l->next;
//    }
//
//    while (r != NULL) {
//        PNODE temp = (PNODE)malloc(sizeof(struct node));
//        temp->coef = r->coef;
//        temp->exp = r->exp;
//        temp->next = NULL;
//        p->next = temp;
//        p = p->next;
//        r = r->next;
//    }
//
//    return result;
//    /**********  End **********/
//}
//
///*
//   函数功能：输出多项式
//   函数名：printPoly
//   函数参数：待输出多项式的头指针poly
//   返回值：无
//*/
//void printPoly(PNODE poly)
//{
//    /**********  Begin **********/
//    PNODE p = poly->next;
//
//    printf ("%dx^%d", p->coef, p->exp);
//    p = p->next;
//    while (p != NULL) {
//        if (p->coef > 0) {
//            printf("+ %dx^%d", p->coef, p->exp);
//        }
//    else {
//        printf("- %dx^%d", -p->coef, p->exp);
//    }
//    p = p->next;
//    }
//    /**********  End **********/
//}
//
//void destroyPoly(PNODE poly)
//{
//   
//    PNODE p = poly;
//    while (p != NULL) {
//        PNODE temp = p; 
//        p = p->next;    
//        free(temp);     
//    }
//}
//#endif





//
//#ifndef _LINKSET_H_
//#define _LINKSET_H_
//#include <stdio.h>
//#include <stdlib.h>
//
//typedef int DataType;
//
//struct  node
//{
//    DataType  element;
//    struct node* next;
//};
//typedef struct node* SET;
//void insert(DataType datax, SET set);
//
///*
//  函数名： InitSet
//  函数功能：根据参数num，初始化集合
//  函数参数：集合元素的个数
//  返回值：集合头指针
//*/
//SET InitSet(int num)
//{
//
//    SET p;
//    p = (struct  node*)malloc(sizeof(struct node));
//    p->next = NULL;
//    p->element = num;
//    int temp;
//    for (int i = 0; i < num; i++)
//    {
//        scanf("%d", &temp);
//        insert(temp, p); //调用insert函数，将输入数据插入集合
//    }
//    return p;
//}
//
//
///*
//  函数名： find
//  函数功能：在集合中查找值为datax的成员
//  函数参数：datax:待查找的值 ； set：集合的头结点
//  返回值：找到值为datax的成员返回1，否则返回0
//*/
//int find(DataType datax, SET  set)
//{
//    //请在此处填写代码，在set集合中查找值为datax的成员，若找到返回1，否则返回0
//    /**********  Begin  **********/
//    int temp = datax;
//    SET p = set->next;
//    while (p != NULL) {
//        if (p->element == temp) {
//            return 1;
//        }
//        p = p->next;
//    }
//    return 0;
//    /**********   End   **********/
//}
//
///*
//  函数名： insert
//  函数功能：在集合set中插入值为datax的成员 ，插入位置在表头
//  函数参数：datax:待插入的值 ； set：集合的头结点
//  返回值：无
//  时间复杂度：O（1）
//*/
//void insert(DataType datax, SET set)
//{
//    //请在此处填写代码，将datax插入集合set， 注意因集合元素是无序的，只需将新成员插入表头
//    /**********  Begin  **********/
//    SET temp = (struct node*)malloc(sizeof(struct node));
//    temp->element = datax;
//    if (set->next == NULL) {
//        set->next = temp;
//        temp->next = NULL;
//    }
//    else {
//        temp->next = set->next;
//        set->next = temp;
//    }
//    /**********   End   **********/
//}
//
///*
//  函数名： copyList
//  函数功能：将集合setA复制生成集合setB
//  函数参数：setA 、setB的头结点
//  返回值：无
//*/
//void copySet(SET setA, SET setB)
//{
//    //请在此处填写代码，实现将集合setA的成员复制到集合setB的功能
//    /**********  Begin  **********/
//    SET p = setA->next;
//    SET q = setB->next;
//    while (q != NULL) {
//        SET temp = q;
//        q = q->next;
//        free(temp);
//    }
//    setB->next = NULL;
//    while (p != NULL) {
//        insert(p->element, setB);
//        p = p->next;
//    }
//
//    /**********   End   **********/
//}
//
///*
//  函数名： printSet
//  函数功能：输出集合的元素，以空格作为元素之间分界符
//  函数参数：set的头结点
//  返回值：无
//*/
//void printSet(SET set)
//{
//    //请在此处填写代码，实现输出集合元素的功能，元素之间以空格为分界符
//    /**********  Begin  **********/
//    SET p = set->next;
//    if (p == NULL) {
//        return;
//    }
//    else {
//        while (p != NULL) {
//            printf("%d", p->element);
//            printf(" ");
//            p = p->next;
//        }
//    }
//
//    /**********  End  **********/
//}
//
///*
//  函数名： setUnion
//  函数功能：求两个集合setA 和 setB的并集
//  函数参数：setA和setB的头结点
//  返回值：并集集合的头结点
//*/
//SET setUnion(SET setA, SET setB)
//{
//    //请在此处填写代码，可直接使用上面已经实现的各操作
//    /**********  Begin  **********/
//    SET setC = InitSet(0);
//    copySet(setA, setC);
//    
//    SET a = setA->next;
//    SET b = setB->next;
//    SET c = setC->next;
//
//    while (b != NULL) {
//        int check = 0;
//        c = setC->next;
//        while (c != NULL) {
//            if (c->element == b->element) {
//                check = 1;
//                break;
//            }
//            c = c->next;
//        }
//        if (check == 0) {
//            insert(b->element, setC);
//        }
//        b = b->next;
//    }
//    return setC;
//    
//    /**********  End  **********/
//}
//
///*
//  函数名： setIntersect
//  函数功能：求两个集合setA 和 setB的交集
//  函数参数：setA和setB的头结点
//  返回值：交集集合的头结点
//*/
//SET setIntersect(SET setA, SET setB)
//{
//    //请在此处填写代码，可直接使用上面已经实现的各操作
//    /**********  Begin  **********/
//    SET setC = InitSet(0);
//    SET a = setA->next;
//    SET b = setB->next;
//    SET c = setC->next;
//    while (a != NULL) {
//        b = setB->next;
//        while (b != NULL) {
//            if (b->element == a->element) {
//                int temp = b->element;
//                insert(temp, setC);
//                break;
//            }
//            b = b->next;
//        }
//        a = a->next;
//    }
//    return setC;
//
//    /**********  End  **********/
//}
//
///*
//  函数名： setExcept
//  函数功能：求两个集合setA 和 setB的差
//  函数参数：setA和setB的头结点
//  返回值：结果集合的头结点
//*/
//SET setExcept(SET setA, SET setB)
//{
//    //请在此处填写代码，可直接使用上面已经实现的各操作
//    /**********  Begin  **********/
//    SET setC = InitSet(0);
//    SET a = setA->next;
//
//    while (a!=NULL) {
//        if (!find(a->element, setB)) {
//            insert(a->element, setC);
//        }
//        a = a->next;
//    }
//    return setC;
//    /**********  End  **********/
//}
//
//void destroySet(SET set)
//{
//    //释放存储集合的链表空间，表头为set
//    SET p = set;
//    while (p != NULL) {
//        SET temp = p; 
//        p = p->next;    
//        free(temp);     
//    }
//}
//#endif





#include <stdio.h>
#include <stdlib.h>
struct node
{//链表结点类型，包含一个存放整型数据的 data 成员，和一个指向下一个结点的next成员
    int data;
    struct node* next;
};

struct node* mycreateList()
{//函数功能：创建一个只有一个头结点的空链表，头节点的数据域赋值为0，并将表头结点的地址返回
    struct node* head = (struct node*)malloc(sizeof(struct node));
    head->data = 0;
    head->next = NULL;
    return head;
}


void myinsertHead(struct node* head, int insData)
{
    /*函数功能：实现在head为表头的链表中使用头插法，插入数据元素insData*/
    struct node* p;
    p = (struct node*)malloc(sizeof(struct node));
    p->data = insData;
    p->next = head->next;
    head->next = p;
}

void myinsertTail(struct node* head, int insData)
{
    /*在head为表头的单链表表尾插入数据元素insData*/
    struct node* p, * q;
    p = (struct node*)malloc(sizeof(struct node));
    p->data = insData;
    p->next = NULL;
    q = head;
    while (q->next != NULL)
        q = q->next;
    q->next = p;
}

void myprintList(struct node* L)
{
    /*输出head为表头的链表中的数据元素，每输出一个数据空一格*/
    struct node* p = L->next;
    while (p)
    {
        printf("%d ", p->data);
        p = p->next;
    }
}
void genNumber(struct node* A, int num)
{//本函数用于接收输入的大数的各个位，返回大数链表表头，可使用上面已实现的链表插入函数
/*------begin---------*/
    int temp;
    for (int i = 0; i < num; i++) {
        scanf("%d", &temp);
        myinsertHead(A, temp);
    }
/*------end---------*/
}

struct node* addNumber(struct node* A, struct node* B)
{
    //此处实现函数求两数相加，并返回和值链表的表头；
    /*------begin---------*/
    struct node* C = mycreateList();
    struct node* a = A->next;
    struct node* b = B->next;

    int check = 0;
    while (a != NULL || b != NULL) {
        int sum = 0;
        sum += check;
        if (a != NULL) {sum += a->data; }
        if (b != NULL) {sum += b->data; }

        if (sum >= 10) {
            sum %= 10;
            check = 1;
        }
        else {
            check = 0;
        }
        myinsertHead(C, sum);
        if (a != NULL) { a = a->next; }
        if (b != NULL) { b = b->next; }

    }
    if (check == 1) {
        myinsertHead(C, check);
    }
    return C;
  /*------end---------*/
}







