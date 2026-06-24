#include <stdio.h>
#include <stdlib.h>
#define MAXNUM 100

// 输入数组元素
void inputData(double*, int);
// 对数组进行排序（升序或降序）
void sortData(double*, int, int);
// 显示排序结果
void outputData(double*, int);

int main()
{
    // mode:排序方式，为0表示升序，非0表示降序
    int N, mode;
    double data[MAXNUM];
    // 输入
    scanf_s("%d%d", &N, &mode);
    inputData(data, N);
    // 排序
    sortData(data, N, mode);
    // 显示排序结果
    outputData(data, N);
    return 0;
}

void swap(double* a, double* b)
{
    double c;
    c = *a;
    *a = *b;
    *b = c;
}
void sortData(double* data, int N, int mode) {
    if (mode == 0) {
        for (int i = 0; i < N - 1; i++) {
            for (int j = 0; j < N - 1 - i; j++) {
                if (data[j] > data[j + 1]) {
                    swap(&data[j], &data[j + 1]);
                }
            }
        }
    }
    else {
        for (int i = 0; i < N - 1; i++) {
            for (int j = 0; j < N - 1 - i; j++) {
                if (data[j] < data[j + 1]) {
                    swap(&data[j], &data[j + 1]);
                }
            }
        }
    }
}
void outputData(double* data, int N) {
    int i;
    for (i = 0; i < N; i++)
    {
        printf("%.2lf ", data[i]);
    }
}
void inputData(double* data, int N) {
    int i;
    for (i = 0; i < N; i++)
    {
        scanf_s("%lf", &data[i]);
    }
}