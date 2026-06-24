/*#include <stdio.h>
void NUM(int n) {
    if (n < 10) {
        printf("%d", n);
    }
    else {
        printf("%d", n % 10);
        NUM(n / 10);
    }
}
int main() {
    int a;
    scanf_s("%d", &a);
    NUM(a);
    return 0;
}*/
/*#include <stdio.h>
#include <string.h>
void NUM(int n, char ch[]) {
    int i = 0;
    while (n > 0) {
        int m = n % 10;
        ch[i] = 'm';
        n /= 10;
        i++;
    }
    ch[i] = '\0';
}  
int main() {
    int n;
    scanf_s("%d", &n);
    char ch[100];
    NUM(n, ch);
    int len = strlen(ch);
    for (int i = len - 1; i >= 0; i--) {
        printf("%c ", ch[i]);
    }
    return 0;
}*/
/*#include<stdio.h>
int Acm(int m, int n) {
    if (m == 0 && n > 0) {
        return n+1;
    }
    else if (n == 0 && m > 0) {
       
        return Acm(m-1, 1);
    }
    else {
        return (m - 1, Acm(m, n - 1));
    }
        
}
int main(void)
{
    int m, n;
    scanf_s("%d%d", &m, &n);
    printf("%d", Acm(m, n));
    return 0;
}*/
/*#include <stdio.h>

int Acm(int m, int n) {
    if (m == 0 && n > 0) {
        return n + 1;
    }
    else if (n == 0 && m > 0) {
        return Acm(m - 1, 1);
    }
    else if (m > 0 && n > 0) {
        return Acm(m - 1, Acm(m, n - 1));
    }

    
}

int main(void) {
    int m, n;
    scanf_s("%d%d", &m, &n);
    printf("%d\n", Acm(m, n));
    return 0;
}*/