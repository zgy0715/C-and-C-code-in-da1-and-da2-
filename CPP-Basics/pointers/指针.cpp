/*#include<stdio.h>

void swap(int* px, int* py)
{
	int c;
	c = *px;
	*px = *py;
	*py = c;
}
int main(void)
{
	int a, b;
	scanf("%d%d", &a, &b);
	swap(&a, &b);
	printf("%d %d", a, b);
	return 0;
}*/




/*#include <stdio.h>
#include <stdlib.h>
/*
* 函数名：game
* 功能：n人围成一圈，顺序排号。从第1个人开始报数（从1到3报数），凡报到3的人退出圈子，求最后留下的是原来的第几号的那位。
* 形参：(1) person:数组起始地址；（2）n:总人数
* 返回值：最后留下的人原来的编号
*/
//int game(int* person, int n)
//{
	/*********Begin*********/

	  




	/*********End**********/
//}//
/*int main(void)
{
	int n;//总人数
	scanf("%d", &n);
	int* person = (int*)malloc(sizeof(int) * n);

	//初始化所有人的状态为1，表示所有人都在圈。
	for (int i = 0; i < n; i++)
		person[i] = 1;

	//调用函数
	int remain = game(person, n);
	printf("%d", remain);
	return 0;
}*/


/*#include<stdio.h>
int strcmp(char* p1, char* p2) {
	while (*p1 != '\0' && *p2 != '\0') {
		if (*p1 > *p2) {
			return 1;
		}
		else if(*p1<*p2){
			return -1;
		}
		p1++;
		p2++;
	}
}
int main(void)
{
	char a[100], b[100];
	scanf_s("%s%s", &a, %b);
	if (strcmp(a, b) > 0)
		printf("%s", a);
	else
		printf("%s", b);


	return 0;
}*/
/*#include <stdio.h>
#include <stdlib.h>
int game(int* person, int n)
{
	




	
}
int main(void)
{
	int n;//总人数
	scanf("%d", &n);
	int* person = (int*)malloc(sizeof(int) * n);

	//初始化所有人的状态为1，表示所有人都在圈。
	for (int i = 0; i < n; i++)
		person[i] = 1;

	//调用函数
	int remain = game(person, n);
	printf("%d", remain);
	return 0;
}*/
/*#include <stdio.h>
#include <stdlib.h>


int game(int* person, int n)
{
	int num = 1;
	int num0 = n;
	while (num0 > 1) {
		for (int i = 0; i < num0; i++) {
			if (person[i] == 1 && num == 3) {
				person[i] = 0;//将报数为3的人的状态置为0，表示退出圈子
				num = 1;
				num0--;
			}
			if (person[i] == 1 && num != 3) {
				num++;
			}
		}
	} ;//当圈子里的人数大于1时，继续循环
	for (int i = 0; i < n; i++) {
		if (person[i] == 1) {
			return i + 1;//返回最后留下的人原来的编号
		}
	}
}
int main(void)
{
	int n;//总人数
	scanf_s("%d", &n);
	int* person = (int*)malloc(sizeof(int) * n);

	//初始化所有人的状态为1，表示所有人都在圈。
	for (int i = 0; i < n; i++)
		person[i] = 1;

	//调用函数
	int remain = game(person, n);
	printf("%d", remain);
	return 0;
}*/
/*<stdio.h>
#include<malloc.h>

//输入n个学生的成绩，并返回顺序存储的学生成绩的起始地址.
int* input(int n) {
	int* grade = (int*)malloc(sizeof(int) * n);
	for (int i = 0; i < n; i++) {
		scanf_s("%d", *grade);
	}
	return grade;
}

//返回n个学生的最高成绩,score为第1个成绩的地址
int getMax(int* score, int n) {
	int max = score[0];
	for (int i = 0; i < n; i++) {
		if (max < score[i]) {
			max = score[i];
		}
	}
	return max;
}
int main(void)
{
	int n, * score = NULL; //score存放学生成绩的起始地址；n表示学生人数
	int ans;
	scanf_s("%d", &n);

	score = input(n);
	ans = getMax(score, n);


	printf("%d", ans);
	return 0;
}*/
/*#include<stdio.h>
#define N 20

void input(int* pa, int n);
void showData(int* pa, int n);

int main(void)
{
	int arr[N], n; //arr数组存储输入的数，n（n<=N）为输入数的个数.
	scanf_s("%d", &n);
	input(arr, n);
	showData(arr, n);
	return 0;
}

//输入n个整数,pa指向第一个数
void input(int* pa, int n) {
	for (int i = 0; i < n; i++) {
		scanf_s("%d", &pa[i]);
	}
}

//打印出从pa地址开始的连续n个数
void showData(int* pa, int n) {
	for (int i = 0; i < n; i++) {
		printf("%d ", pa[i]);
	}
}*/
#include <stdio.h>
#include <stdlib.h>
#define ROW 2
#define COL 4

/*矩阵分配存储空间。指针数组arr中的每个元素是一个int类型的指针。r表示arr数组长度、c表示arr数组元素的长度*/
void allocate(int* arr[], int r, int c) {
	for (int i = 0; i < r; i++)
		arr[i] = (int*)malloc(sizeof(int) * c);
}

//矩阵转置。arr和arrTran分别为矩阵转置前、后的起始地址
void Trans(int* arr[], int* arrTran[])
{
	//补充代码 (1)begin
	for (int i = 0; i < ROW; i++) {
		for (int j = 0; j < COL; i++) {
			arrTran[j][i] = arr[i][j];
		}
	}
	//补充代码 (1)end
}

//打印矩阵。r表示arr数组长度、c表示arr数组元素的长度
void showData(int* arr[], int r, int c) {
	int i, j;
	for (i = 0; i < r; i++) {
		for (j = 0; j < c; j++)
			if (j != c - 1)
				printf("%d ", *(arr[i] + j));
			else
				printf("%d", *(arr[i] + j));
		putchar('\n');
	}
}

//释放存储空间。r为arr数组的长度。
void freeMemory(int* arr[], int r) {
	int i;
	for (i = 0; i < r; i++)
		if (arr[i]) free(arr[i]);
}

int main()
{
	int* arr[ROW], * arrTran[COL], i, j;
	int* p;
	allocate(arr, ROW, COL);
	allocate(arrTran, COL, ROW);
	//printf("输入%d行%d列的矩阵：\n",ROW,COL);
	for (i = 0; i < ROW; i++)
	{
		p = arr[i];
		for (; p < arr[i] + COL; p++)
			scanf_s("%d", p);
	}

	//补充代码 (2)begin
	Trans(arr, arrTran);


	//补充代码 (2)end    

	//打印转置后得到的矩阵
	showData(arrTran, COL, ROW);

	//释放存储空间
	freeMemory(arr, ROW);
	freeMemory(arrTran, COL);
	return 0;
}