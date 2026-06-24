/*
#include<stdio.h>
int main() {
	int i, sum = 0;
	int a[5] = { 5,4,3,2,1 };
	for (i = 0; i < 5; i++) {

		sum = sum + a[i];
	}
	printf("sum=%d\n", sum);
	return 0;
}*/
/*#include<stdio.h>
int main() {
	int a[10]={0}, N, sum = 0;
	float ave;
	int min = a[0], max = a[0];
	scanf_s("%d", &N);
	for (int i =# 0; i < N; i++) {
		scanf_s("%d", &a[i]);
		sum = sum + a[i];
	}
	for (int i = 0; i < N; i++) {
		if (min > a[i]) {
			min = a[i];
		}
		if (max < a[i]) {
			max = a[i];
		}
	}
	ave = sum / N * 1.0;
	printf("min=%d\nmax=%d\nave=%.2f", min, max, ave);

	return 0;
}*/
#include<stdio.h>
int main() {
	int score[40] = { 0 };
	int count[10] = { 0 };
	for (int i = 0; i < 40; i++) {
		scanf("%d", &score[i]);
		count[score[i] - 1]++;
	}
	for(int i = 0; i < 10; i++) {
		printf("%d	%d	", i + 1, count[i]);
		for (int j = 0; j < count[i]; j++) {
			printf("*");
		}
		printf("\n");
	}
	
}

