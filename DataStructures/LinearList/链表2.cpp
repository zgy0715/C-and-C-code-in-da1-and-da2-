#include <stdio.h>
#include <stdlib.h>

/*此处是顺序线性表数据结构定义*/
typedef int DataType;
struct seqList
{//有3个数据成员
    int MAXNUM;//用于记录顺序线性表中能存放的最大元素个数的 整型 MAXNUM   
    int curNum;//用于存放顺序线性表中数据元素的个数  整型  curNum
    DataType* element;//用于存放顺序线性表数据元素的连续空间的起始地址  
};

typedef struct seqList* PseqList;

/*创建空的顺序线性表，能存放的最大元素个数为 m*/
PseqList createNullList_seq(int m)
{ //若m=0，则返回NULL 
    PseqList plist = (struct seqList*)malloc(sizeof(struct seqList));
    if (plist == NULL) return NULL; //分配空间失败
    plist->MAXNUM = m;
    plist->curNum = 0;
    plist->element = (DataType*)malloc(sizeof(DataType) * m);
    if (plist->element == NULL)
    {
        free(plist);
        return NULL;
    }
    return plist;
}



/*在线性表表尾插入数据元素,返回值0表示插入失败，返回值1表示在表尾插入成功*/
int insertP_tail(PseqList plist, int x)
{
    if (plist->curNum == plist->MAXNUM) //若表满，则无法插入
    {
        printf("list if full !");
        return 0;
    }
    plist->element[plist->curNum] = x;
    plist->curNum++;
    return 1;

}

/*回收线性表占用的空间*/
int destroyList_seq(PseqList plist)
{
    //返回值为销毁的线性表中现有数据元素的个数，若待销毁的线性表不存在，则返回0
    if (plist == NULL) return 0;
    int m = plist->curNum;
    free(plist->element);
    free(plist);
    return m;

}

void printList_seq(PseqList plist)
{//逐个输出线性表的元素，相邻的两个数据元素之间以一个空格为分隔符隔开
    for (int i = 0; i < plist->curNum; i++)
        printf("%d ", plist->element[i]);
}

//第一关:求顺序线性表中连续子表（最少有一个元素）的最大和并输出
int seqMaxSum(PseqList plist)
{
    int max = plist->element[0];
    int lastmax = plist->element[0];
    for (int i = 1; i < plist->curNum; i++) {
        if (plist->element[i] > max + plist->element[i]) {
            max = plist->element[i];
        }
        else {
            max = max + plist->element[i];
        }
        if (max > lastmax) {
            lastmax = max;
        }
    }
    return lastmax;

}
int findMinNumber(PseqList plist) {
    int n = plist->curNum;
    int* num = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) num[i] = 0;
    for (int i = 0; i < n; i++) {
        int temp = plist->element[i];
        if (temp <= 0) {
            continue;
       }else {
            if (temp <= n) {
                num[temp - 1] = 1;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (num[i] == 0) {
            free(num);
            return i + 1;
        }
    }
    free(num);
    return n + 1;
}

//第三关：找出给定目标值target在有序线性表中出现的起始位置和结束位置
void findPos(PseqList plist, int target, int* pos)
{
    pos[0] = -1;
    pos[1] = -1;
    //起始位置放在pos[0], 结束位置放在pos[1]
    int n = plist->curNum;
    for (int i = 0; i < n; i++) {
        if (plist->element[i] == target) {
            if (pos[0] == -1) {
                pos[0] = i;
            }
            pos[1] = i;
        }
    }
}