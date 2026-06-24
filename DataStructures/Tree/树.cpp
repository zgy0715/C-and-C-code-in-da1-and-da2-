//#include <iostream>
//using namespace std;
//
//typedef char DataType;
//
////二叉树结点定义 
//struct node
//{
//    DataType data; //存放结点数据 
//    struct node* lchild, * rchild; //左右孩子指针 
//};
//typedef struct  node  BiTree;
//typedef struct  node* ptree;
//
////函数可直接使用，功能：输出结点数据
//void print(DataType d)
//{
//    cout << d << " ";
//}
//
///*
//函数名：createBiTree
//函数功能：创建二叉树，并返回二叉树的根结点指针
//参数：无
//返回值：二叉树的根结点指针
//*/
//BiTree* createBiTree() {
//    //请在此处填写代码，完成创建二叉树并返回二叉树根结点指针的功能    
//    /*-------begin--------*/
//    DataType ch;
//    cin >> ch;
    /*if (ch == '#') {
        return NULL;
    }
    BiTree* T = new BiTree;
    T->data = ch;
    T->lchild = createBiTree(); 
    T->rchild = createBiTree(); 
    return T;*/
//    /*-------end--------*/
//}
//
///*
//函数名：preOrder
//函数功能：先根遍历二叉树
//参数：二叉树根结点指针
//返回值：无
//*/
//void preOrder(BiTree* T)
//{
//    //请在此处填写代码，完成先根遍历二叉树功能    
//    /*-------begin--------*/
//    if (T == NULL) {
//        return;
//        }
//    cout << T->data;      
//    preOrder(T->lchild);
//    preOrder(T->rchild);
//    /*-------end--------*/
//}
//
///*
//函数名： inOrder
//函数功能：中根遍历二叉树
//参数：二叉树根结点指针
//返回值：无
//*/
//void inOrder(BiTree* T)
//{
//    //请在此处填写代码，完成中根遍历二叉树功能    
///*-------begin--------*/
//    if (T == NULL) {
//        return;
//    }
//    inOrder(T->lchild);
//    cout << T->data;
//    inOrder(T->rchild);
//
///*-------end--------*/
//}
//
///*
//函数名：postOrder
//函数功能：后根遍历二叉树
//参数：二叉树根结点指针
//返回值：无
//*/
//void postOrder(BiTree* T)
//{
//    //请在此处填写代码，完成后根遍历二叉树功能    
///*-------begin--------*/
//    if (T == NULL) {
//        return;
//    }
//    postOrder(T->lchild);
//    postOrder(T->rchild);
//    cout << T->data;
//
///*-------end--------*/
//}
//
//
//
//int main(void)
//{
//    BiTree* T;
//    T = createBiTree(); //调用创建二叉树功能，得到二叉树的根结点指针
//
//
//    preOrder(T);//调用先根遍历二叉树，按先根遍历顺序输出二叉树结点功能 
//    cout << endl; //换行
//    inOrder(T);//调用中根遍历二叉树，按中根遍历顺序输出二叉树结点功能 
//    cout << endl;
//    postOrder(T);//调用后根遍历二叉树，按后根遍历顺序输出二叉树结点功能 
//
//    return 1;
//}



//#include <iostream>
//using namespace std;
//
//#include <stdlib.h>
//
//typedef char DataType;
//
////二叉树结点定义 
////此处进行二叉树结构定义
///*-------begin------*/
//typedef struct node
//{
//    char data; //存储结点的数据
//    struct node* lchild, * rchild;
//}BiTreeNode, * BiTree;
///*-----end---------*/
//
//
//
//void print(DataType d)
//{
//    cout << d << " ";
//}
//
////初始化二叉树的结点序列
//char treeData[] = "ABC##D##E#F#G##";
//
///*
//函数名：createBiTree
//函数功能：读取treeData 数组中的字符序列进行二叉树创建二叉树，并返回二叉树的根结点指针
//参数：无
//返回值：二叉树的根结点指针
//*/
//
//
////在此处填入代码
///*----------begin-------------*/
//BiTree createBiTree() {
//    static int i = 0; 
//    char c = treeData[i++]; 
//    if (c == '#') {
//        return NULL;
//    }
//    else {
//        BiTree node = new BiTreeNode;
//        node->data = c;
//        node->lchild = createBiTree();
//        node->rchild = createBiTree();
//        return node;
//    }
//}
//
///*----------end-------------*/
//
///*
//函数名：preOrder
//函数功能：先根遍历二叉树 ，并找到值为ch的结点指针
//参数：根结点指针 BiTree *T  ,需查找的结点值 ch
//返回值：无
//*/
// /*----------begin-------------*/
//void preOrder(BiTree T, char ch) {
//    if (T == NULL) return;
//
//    if (T->data == ch) {
//        BiTree p = T->rchild;
//        while (p != NULL) {
//            print(p->data);
//            p = p->rchild; 
//        }
//        return;
//    }
//
//    preOrder(T->lchild, ch);
//    preOrder(T->rchild, ch);
//}
// /*----------end-------------*/
//
//
//
//
//int main(void)
//{
//    BiTree T;
//    T = createBiTree(); //创建二叉树
//
//    char ch;
//    cin >> ch; //输入某人的代号
//    preOrder(T, ch); //调用函数输出ch的所有兄弟姐妹
//
//    return 1;
//}





//#include <iostream>
//#include <cstring>
//using namespace std;
//
//typedef struct {
//    int weight;
//    int parent;
//    int lchild;
//    int rchild;
//} HTNode, * HT;
//int m;
//typedef char** HTCode;
//
//void createHT(HT& T, int n) {
//    if (n <= 1) return;
//    m = 2 * n - 1;
//    T = new HTNode[m + 1];
//
//    for (int i = 1; i <= m; i++) {
//        T[i].parent = 0;
//        T[i].lchild = 0;
//        T[i].rchild = 0;
//    }
//
//    for (int i = 1; i <= n; i++) {
//        cin >> T[i].weight;
//    }
//
//    for (int i = n + 1; i <= m; i++) {
//        int s1 = 0, s2 = 0;
//        int min1 = 10000, min2 = 10000;
//
//        for (int j = 1; j < i; j++) {
//            if (T[j].parent == 0 && T[j].weight < min1) {
//                min1 = T[j].weight;
//                s1 = j;
//            }
//        }
//
//        for (int j = 1; j < i; j++) {
//            if (T[j].parent == 0 && j != s1 && T[j].weight < min2) {
//                min2 = T[j].weight;
//                s2 = j;
//            }
//        }
//
//        T[s1].parent = i;
//        T[s2].parent = i;
//        T[i].lchild = s1;
//        T[i].rchild = s2;
//        T[i].weight = min1 + min2;
//    }
//}
//void createHCode(HT T, HTCode& code, int n) {
//    code = new char* [n + 1];
//    char* temp = new char[n];
//    temp[n - 1] = '\0';
//
//    for (int i = 1; i <= n; i++) {
//        int current = i;         
//        int parent = T[current].parent;
//        int index = n - 2;
//        while (parent != 0) {
//            if (T[parent].lchild == current) {
//                temp[index] = '0';  
//            }
//            else {
//                temp[index] = '1'; 
//            }
//            current = parent;
//            parent = T[current].parent;
//            index--;
//        }
//        code[i] = new char[n - index];
//        strcpy(code[i], &temp[index + 1]);
//    }
//
//    delete[] temp;
//}
//void inOrder(HT T, HTCode code, int root) {
//    if (root == 0) return;
//    inOrder(T, code, T[root].lchild);
//    if (T[root].lchild == 0 && T[root].rchild == 0) {
//        cout << T[root].weight << " " << code[root] << endl;
//    }
//    inOrder(T, code, T[root].rchild);
//}
//
//int main() {
//    int n;
//    cin >> n;
//
//    HT hT;
//    createHT(hT, n);
//
//    HTCode hCode;
//    createHCode(hT, hCode, n);
//
//    int root = 2 * n - 1;
//    inOrder(hT, hCode, root);
//
//    for (int i = 1; i <= n; i++) {
//        delete[] hCode[i];
//    }
//    delete[] hCode;
//    delete[] hT;
//
//    return 0;
//}




#include <iostream>
#include <cstring>
using namespace std;

typedef struct {
    int weight;
    int parent;
    int lchild;
    int rchild;
} HTNode, * HT;
int m;
typedef char** HTCode;

int Select(HT T, int n, int s1, int s2) {
    


}

void createHT(HT& T, int n) {
    int m, i, s1, s2;
    if (n < 1)return;
    m = n * 2 - 1;
    T = new HTNode[m + 1];
    for (int i = 1; i <= m; i++) {
        T[i].parent = 0;
        T[i].lchild = 0;
        T[i].rchild = 0;
    }
        
    for (int i = 1; i <= n; i++) {
        cin >> T[i].weight;
    }
    for (int i = n + 1; i <= m; i++) {
        Select(T, i - 1, s1, s2);

        T[s1].parent = i;
        T[s2].parent = i;
        T[i].lchild = s1;
        T[i].rchild = s2;
        T[i].weight = T[s1].weight + T[s2].weight;
    }


}