#include <stdio.h>

void HeapAdjust(int a[], int i, int n) {
    int temp = a[i];
    for (int j = 2 * i + 1; j < n; j = 2 * j + 1) {
        if (j + 1 < n && a[j] < a[j + 1]) {
            j++;
        }
        if (temp >= a[j]) {
            break;
        }
        a[i] = a[j];
        i = j;
    }
    a[i] = temp;
}

void creatHeap(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        HeapAdjust(a, i, n);
    }
}

void HeapSort(int a[], int n) {
    creatHeap(a, n);
    for (int i = n - 1; i > 0; i--) {
        int temp = a[0];
        a[0] = a[i];
        a[i] = temp;
        HeapAdjust(a, 0, i);
        for (int k = 0; k < n; k++) {
            printf("%d ", a[k]);
        }
        printf("\n");
    }
}

int main(void) {
    int num;
    scanf("%d", &num);
    int data[num];
    for (int i = 0; i < num; i++) {
        scanf("%d", &data[i]);
    }
    HeapSort(data, num);
    return 0;
}