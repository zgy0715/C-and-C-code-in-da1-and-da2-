/*#include<stdio.h>
int Add(int n) {
	int sum = 0;
	for (int i = 1; i <= n; i++) {
		sum = sum + i;
	}
	return sum;
}
int main() {
	int n;
	scanf_s("%d", &n);
	Add(n);
	int sum = Add(n);
	printf("%d", sum);

	return 0;
}*/
/*#include <stdio.h>

int NUM(int n) {
    int num = n;
    int mun = 0;
    int a, b, c, d;

    if (n < 1000) {
        num = n;
        mun = 0;
        a = num / 100;
        b = (num / 10) % 10;
        c = num % 10;
        mun = c * 100 + b * 10 + a;
    }
    if (3000 >= n >= 1000) {
        num = n;
        mun = 0;
        a = num / 1000;
        b = num / 100;
        c = (num / 10) % 10;
        d = num % 10;
        mun = d * 1000 + c * 100 + b * 10 + a;
    }


    if (num == mun) {
        return num;
    }
    else {
        return -1;
    }
}

int main() {
    for (int i = 200; i <= 3000; i++) {
        if (NUM(i) != -1) {
            printf("%d\n", i);
        }
    }

    return 0;
}*/
/*#include <stdio.h>
int isPalindrome(int num) {
    int original_num = num;
    int reversed_num = 0;

    while (num != 0) {
        reversed_num = reversed_num * 10 + num % 10;
        num /= 10;
    }

    return original_num == reversed_num;
}

int main() {
    int i;
    for (i = 200; i <= 3000; i++) {
        if (isPalindrome(i)) {
            printf("%d\n", i);
        }
    }

    return 0;
}*/
/*#include<stdio.h>
int main() {
    int a, b, c, d;
    int num = 2333;
    int mun = 0;
    a = num / 1000;
    b = (num /100)-a*10;
    c = (num / 10) % 10;
    d = num % 10;
    mun = d * 1000 + c * 100 + b * 10 + a;
    printf("%d %d\n", num, mun);
    printf("%d %d %d %d", a, b, c, d);
}*/
/*#include<stdio.h>
double NUM(int n) {
    double a, s=0.0 , b = 1.0, c = 1.0;
    for (int i = 1; i <= n; i++) {
        b = b * i;
        c = c * (2 * i + 1);
        a = b / c;
        s = s + a;
    }
    return s+1.0;
}
int main() {
    int n;
    scanf_s("%d", &n);
    double s = NUM(n) ;
    printf("%.10lf", s);
}*/
/*#include<stdio.h>
long long int NUM(int n) {
    long long int sum=1;
    for (int i = 1; i <=n; i++) {
         sum = sum * i;
    }
    return sum;
}
long long int Add(int n) {
    long long int sum=0;
    for (int i = 1; i <= n; i++) {
         sum = sum + NUM(i);
    }
    return sum;
}
int main() {
    int n;
    scanf_s("%d", &n);
     long long int result = Add(n);
    printf("%d", result);
}*/
/*#include<stdio.h>
int NUM(int n) {
    int m = 0;
        for (int j = 1; j <= n / 2; j++) {
            if (n % j == 0) {
                m = m + j;
            }
        }
    return m;
}
int main() {
    for (int a = 1; a < 3000; a++) {
        int b = NUM(a);
        int n = NUM(b);
        if (n==a && a<b) {
            printf("(%d,%d)", a, b);
        }
    }
    return 0;
}*/
/*#include<stdio.h>
int Max(int a, int b)
{
    int c;
    while (b != 0)
    {
        c = a % b;
        a = b;
        b = c;
    }
    return a;
}
int Min(int a, int b) {
    int c;
    c = (a * b) / Max(a, b);
    return c;
}
int main()
{
    int a, b;
    scanf_s("%d,%d", &a, &b);
    int Maxresult = Max(a, b);
    int Minresult = Min(a, b);
    printf("%d %d", Maxresult,Minresult);
    return 0;
}*/
#include <stdio.h>
long long int MAX(long long int a, long long int b)
{
    long long int c;
    while (b != 0)
    {
        c = a % b;
        a = b;
        b = c;
    }
    return a;
}
long long int MIN(long long int a, long long int b)
{
    return a * b / MAX(a, b);
}

int main() {
    long long int a, b;
    scanf("%d %d", &a, &b);
    if (a < 0 || b < 0) {
        printf("Input Error");
        return 0;
    }
    long long int max = MAX(a, b);
    long long int min = MIN(a, b);

    printf("%11d %11d", max, min);


    return 0;
}

