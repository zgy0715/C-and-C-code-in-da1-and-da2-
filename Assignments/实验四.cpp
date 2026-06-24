/*#include<stdio.h>
int max(int a, int b)
{
	int max;
	if (a > b)
		max = a;
	else
		max = b;

	return max;
}
int  main()
{
	int x, y;
	printf("输入两个整数，用空格隔开：");
	scanf_s("%d %d", &x, &y);
	printf("max=%d\n", max(x,y));
	return 0;
}*/

/*#include <stdio.h>
long long int NUM(int n) {
    long long int sum = 1;
    for (int i = 1; i <= n; i++) {
        sum *= i;
    }
    return sum;
}

long long int Add(int n) {
    long long int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += NUM(i);
    }
    return sum;
}
int main() {
    int n;
    scanf_s("%d", &n);
    long long int result = Add(n);
    printf("%lld\n", result);
    return 0;
}*/

#include<stdio.h>
#include<stdlib.h>
#define MAXNUM 40
void inputScore(float score[], int N);
float aveScore(float score[], int N);
int main() {
    float score[MAXNUM], avg;
    int N;
    scanf_s("%d\n", &N);
    if (N < 2 || N>40) {
        printf("输入错误");
        return 1;
    }
    inputScore(score, N);
    avg = aveScore(score, N);
    printf("平均成绩为%.2f", avg);
    return 0;
}
void inputScore(float score[], int N) {
    for (int i = 0; i < N; i++) {
        while (1) {
            scanf_s("%f", &score[i]);
            if (score[i] >= 0 && score[i] <= 100) {
                break;
            }
            printf("请重新输入");
            printf("\n");
        }
    }
}
float aveScore(float score[], int N) {
    float sum = 0;
    for (int i = 0; i < N; i++) {
        sum += score[i];
    }
    float ave = sum / N;
    return ave;
}
