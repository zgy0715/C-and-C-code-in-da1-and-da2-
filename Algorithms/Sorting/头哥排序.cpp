////#include <stdio.h>
////#include <stdlib.h>
////
/////*数据结构定义*/
////typedef int DataType;
////typedef struct
////{
////    DataType* data; //用于存放待排序关键字的起始地址
////    int NUM; //待排序关键字的个数 
////} SortObject;
////
////typedef struct node //用于表插入排序的数据结构
////{
////    DataType  info;
////    struct node* next;
////} linkObject;
////
//////输出顺序表
////void print(SortObject* p)
////{
////    for (int i = 0; i < p->NUM; i++)
////        printf("%d ", p->data[i]);
////    printf("\n");
////}
////
//////输出链表
////void printLink(linkObject* Head)
////{
////    linkObject* p = Head->next;
////    while (p)
////    {
////        printf("%d ", p->info);
////        p = p->next;
////    }
////    printf("\n");
////}
////
/////*第一关
////此处请填写代码实现递增序进行直接插入排序,
//// 要求每趟排序后 调用print函数，输出关键字的排列情况*/
////void insertSort(SortObject* Rec)
////{
////    /*----begin------*/
////    for (int i = 1; i < Rec->NUM; i++)
////    {
////        DataType save = Rec->data[i];
////        int j = i - 1;
////        while (j >= 0 && Rec->data[j] > save)
////        {
////            Rec->data[j + 1] = Rec->data[j];
////            j--;
////        }
////        Rec->data[j + 1] = save;
////        print(Rec);
////    }
////    /*-----end------*/
////}
////
/////*第二关
////此处请填写代码实现递增序进行二分插入排序,
////
////  实质是在已经有序的表中采用二分法查找插入位置
////  要求每趟排序后 调用print函数，输出关键字的排列情况*/
////void binInsertSort(SortObject* Rec)
////{
////    printf("the result of binInsertSort:\n");
////    /*----begin------*/
////    for (int i = 1; i < Rec->NUM; i++)
////    {
////        DataType save = Rec->data[i];
////        int left = 0;
////        int right = i - 1;
////        while (left <= right)
////        {
////            int mid = (left + right) / 2;
////            if (Rec->data[mid] > save)
////                right = mid - 1;
////            else
////                left = mid + 1;
////        }
////        for (int j = i - 1; j >= left; j--)
////        {
////            Rec->data[j + 1] = Rec->data[j];
////        }
////        Rec->data[left] = save;
////        print(Rec);
////    }
////    /*-----end------*/
////}
////
/////* 第四关
////此处请填写代码实现递增序进行shell排序,
////
////  要求每趟排序后 调用print函数，输出关键字的排列情况
////  */
////void shellSort(SortObject* Rec, int d)
////{
////    while (d >= 1) {
////        for (int i = d; i < Rec->NUM; i++) {
////            int temp = Rec->data[i];
////            int j;
////            for (j = i - d; j >= 0 && Rec->data[j] > temp; j -= d) {
////                Rec->data[j + d] = Rec->data[j];
////            }
////            Rec->data[j + d] = temp;
////        }
////        print(Rec);
////        d = d / 2;
////    }
////}
////
/////*第三关
////此处请填写代码实现递增序进行表插入排序,
////  返回值是关键字比较次数
////  Head是表头结点，不存放数据，info是待插入数据
////  要求每趟排序后 调用printLink函数，输出关键字的排列情况
////  */
////void listSort(linkObject* plist)
////{
////    /*---begin---*/
////    linkObject* Head = plist->next;
////    while (Head->next != NULL) {
////        linkObject* p = Head->next;
////
////        if (p->info >= Head->info) {
////            Head = Head->next;
////        }
////        else {
////            linkObject* pre = plist;
////            while (pre->next->info < p->info) {
////                pre = pre->next;
////            }
////            Head->next = p->next;
////            p->next = pre->next;
////            pre->next = p;
////        }
////
////        printLink(plist);
////    }
////    /*---end---*/
////}
//
//
//
//
//
//
////#include <stdio.h>
////void print(int a[], int n)
////{//输出数组元素，数字之间以一个空格为界，输出结束后换一行
////    for (int i = 0; i < n; i++) {
////        printf("%d ", a[i]);
////    }
////    printf("\n");
////}
////
////void bubbleSort(int a[], int n) //对数组a中的n个元素进行排序，调用print函数输出每趟排序后的结果
////{
////    for (int i = 0; i < n - 1; i++) {
////        for (int j = 0; j < n - i - 1; j++) {
////            if (a[j] > a[j + 1]) {
////                int temp = a[j];
////                a[j] = a[j + 1];
////                a[j + 1] = temp;
////            }
////        }
////        print(a, n);
////    }
////
////}
////
////
////int main(void)
////{
////    int num;
////    scanf("%d", &num);
////    int data[num];
////    for (int i = 0; i < num; i++)
////        scanf("%d", &data[i]);
////
////    bubbleSort(data, num);
////}
//
//
//#include <stdio.h>
//int num;
//void print(int a[], int n)
//{//输出数组元素，数字之间以一个空格为界，输出结束后换一行
//    for (int i = 0; i < n; i++) {
//        printf("%d ", a[i]);
//    }
//    printf("\n");
//}
//
//void qSort(int a[], int left, int right) //
//{
//    if (left >= right) {
//        return;
//    }
//    int save = a[left];
//    int i = left;
//    int j = right;
//    while (i < j) {
//        while (i < j && a[j] >= save) { j--; }
//        if (i < j) {
//            a[i] = a[j];
//            i++;
//        }
//        while (i < j && a[i] <= save) { i++; }
//        if (i < j) {
//            a[j] = a[i];
//            j--;
//        }
//    }
//    a[i] = save;
//    if (left == 0) {
//        print(a, right - left + 1);
//    }
//    else {
//        print(a, right);
//    }
//    qSort(a, left, i - 1);
//    qSort(a, i + 1, right);
//}
//
//int main(void)
//{
//
//    scanf_s("%d", &num);
//    int n = num;
//    int data[100];
//    for (int i = 0; i < num; i++)
//        scanf_s("%d", &data[i]);
//
//    qSort(data, 0, num - 1);
//    print(data, num);
//}



//#include <stdio.h>
//
//int find_pos(int data[], int n, int key)
//{//在数组data中查找给定数据key,n表示数组中数据元素的个数
// /*------------begin-----------------*/
//    for (int i = 0; i < n; i++) {
//        if (data[i] == key) {
//            return i;
//        }
//    }
//    return -1;
// /*------------end-----------------*/
//}
//
//int main(void)
//{
//    int a[] = { 99,23,5,189,-1,66 };
//    int x;
//    scanf("%d", &x);
//    //此处填写代码，调用find_pos，在a数组中查找给定数据x的位置，并输出函数返回的数据元素的位置
//      /*------------begin-----------------*/
//    int n = sizeof(a) / sizeof(a[0]);
//    int pos = find_pos(a, n, x);
//    printf("%d\n", pos);
//     /*------------end-----------------*/
//
//    return 1;
//}


//#include <stdio.h>
//
//int find_pos(int data[], int n, int key)
//{//在数组data中查找给定数据key，n是数组中数据元素的个数，返回值是数据元素比较的次数.
//
// /*------------begin-----------------*/
//    int left = 0, right = n - 1;
//    int count = 0;
//    while (left <= right) {
//        int m = (left + right) / 2;
//        count++;
//        if (data[m] == key) {
//            return count;
//        }
//        if (data[m] > key) {
//            right = m - 1;
//        }
//        if (data[m] < key) {
//            left=m+1;
//        }
//    }
//
//
//
//
//
//
//
// /*------------end-----------------*/
//}
//
//int main(void)
//{
//    int a[] = { -1,15,66,99,122,189 };
//    int x;
//    scanf("%d", &x);
//    //此处填写代码，调用find_pos，在a数组中查找给定数据x的位置，并输出函数返回值
//      /*------------begin-----------------*/
//    int n = sizeof(a) / sizeof(a[0]);
//       int count = find_pos(a, n, x);
//        printf("%d\n", count);
//     /*------------end-----------------*/
//
//    return 1;
//}

#include <stdio.h>
void compute(int data[], int n, int target)
{//在此处填写代码，在data数组中查找是否存在两个元素之和为target，并按要求输出
  /*-----------begin---------------*/
    int flag = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (data[i] + data[j] == target) {
                printf("%d %d\n", i, j); 
                flag = 1;
                return; 
            }
        }
    }
    if (flag == 0) {
        printf("-1 -1\n");
    }
 /*-----------end---------------*/

}

int main(void)
{
    int a[] = { -3,2,5,9,15,32 };
    int x;
    scanf("%d", &x);
    compute(a, 6, x);
}