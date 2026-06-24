#include<stdio.h>
int main(void) 
{
	int Array[10][10];
    int m, n, i, j, x = -1, k = 0, p;
    int max;
	scanf_s("%d", &m);
	scanf_s("%d", &n);
	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++) {
			scanf_s("%d", &Array[i][j]);
		}
	}
    for (i = 0; i < m;i++) {
        max = Array[i][0]; 
        for (j = 0; j < n; j++) {
            if (max < Array[i][j]) {
                max = Array[i][j];
                k = j;
            }
        }
        int min = max;
        for (p = 0; p < m; p++) {
            if (Array[p][k] < min) {
                min = Array[p][k];
            }
        }if (max == min) {
            x = 0;
            printf("Array[%d][%d]=%d", i, k, min);
            break;
        }
    }
    if (x == -1) {
        printf("None");
          }
}
/*/#include <stdio.h>
int main() {
    int m, n;
    scanf_s("%d %d", &m, &n);
    int array[10][10];
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf_s("%d", &array[i][j]);
        }
    }
    int x = 0;
    for (int i = 0; i < m; i++) {
        int max = array[i][0];
        int k = 0;
        for (int j = 1; j < n; j++) {
            if (array[i][j] > max) {
                max = array[i][j];
                k = j;
            }
        }
        int min = max;
        for (int p = 0; p < m; p++) {
            if (array[p][k] < min) {
                min = array[p][k];
            }
        }
        if (min == max) {
            x = 1;
            printf("Array[%d][%d]=%d\n", i, k, max);
            break;
        }
    }
    if (x!=1) {
        printf("None");
    }
    return 0;
}*/