#include <stdio.h>
int main() {
    int n;
    scanf_s("%d", &n);  
    float score[100], max = 0, min = 10, sum = 0;
    for (int i = 0; i < n; i++) {
        scanf_s("%f", &score[i]);
        sum += score[i];
        if (score[i] > max) {
            max = score[i];
        }
        if (score[i] < min) {
            min = score[i];
        }
    }
    sum = sum - max - min;  
    float average = sum / (n - 2);  
    printf("%.2f\n", average);  
    return 0;
}