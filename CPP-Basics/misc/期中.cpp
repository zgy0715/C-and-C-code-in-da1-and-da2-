/*#include <stdio.h>
int main() {
	char ch;
	scanf_s("%c", &ch);
	if ('0' <= ch <= '9') {
		printf("数字");
	}
	else if ('a' <= ch <= 'Z') {
		printf("字母");
	}
	else {
		printf("其他字符");
	}
}*/



/*#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);
    float num[100], max = 0, min = 10, sum = 0;
    for (int i = 0; i < n; i++) {
        scanf("%f", &num[i]);
        if (num[i] > 10 && num[i] < 0) {
            printf("输出结构不合法");
        }
        sum += num[i];
        if (num[i] > max) {
            max = num[i];
        }
        if (num[i] < min) {
            min = num[i];
        }
    }
    sum = sum - max - min;
    float average = sum / (n - 2);
    printf("%.2f\n", average);
    return 0;
}*/



/*#include <stdio.h>
int main(){
    int all, layer;
    scanf_s("%d %d", &all,&layer);
    if (all <= 0||layer>8) {
        printf("输入层数无效");
        return 1;
    }
    int num = 2;
    for (int i = 1; i < 8; i++) {
        num = num * 2;
    }
    int one = all / (num - 1);
    int num0 = 1;
    for (int i = 1; i <= layer; i++) {
        num0 = one * 2;
    }
    printf("%d", num0);
    return 0;
}*/




/*#include <stdio.h>

// 判断是否为闰年
int isLeapYear(int year) {
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
        return 1;
    }
    return 0;
}

// 计算这一天是这一年的第几天
int dayOfYear(int year, int month, int day) {
    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int days = 0;

    // 判断是否为闰年，若是闰年则二月为29天
    if (isLeapYear(year)) {
        daysInMonth[2] = 29;
    }

    // 累加前几个月的天数
    for (int i = 1; i < month; i++) {
        days += daysInMonth[i];
    }

    // 再加上本月的天数
    days += day;

    return days;
}

int main() {
    int year, month, day;

    // 输入年、月、日
    scanf_s("%d %d %d", &year, &month, &day);

    // 计算并输出这一天是这一年的第几天
    int result = dayOfYear(year, month, day);
    printf("%d\n", result);

    return 0;
}*/

/*#include<stdio.h>
int NUM(int a, int b) {
   while(b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}
int main() {
    int a, b, c, d;
    scanf_s("%d/%d %d/%d", &a, &b, &c, &d);
    int up = a * d + b * c;
    int down = b * d;
    int temp = NUM(up, down);
    up = up / temp;
    down = down / temp;
    if (down == 1) {
        printf("%d", up);
    }
    else{
        printf("%d/%d", up, down);
  }
    return 0;
}*/

/*#include<stdio.h>
int main() {
    int N;
    int leave;
    scanf_s("%d", &N);
    int big = 0, mid = 0, small = 0;
    for (big = N / 350; big > 0; big--) {
        for (mid = (N - big * 350) / 200; mid > 0; mid--) {
            small = (N - big * 350 - mid * 200) / 150;
            if (small >= 0) {
                printf("%d %d %d\n", big, mid, small);
           
            }
        }
    }
}*/
/*#include<stdio.h>
int main() {
    int N, num1, num2, num3;
    scanf_s("%d", &N);
    int big = 0, mid = 0, small = 0;
    num1 = N / 350;
    int leave1 = N - num1 * 350;
    num2 = leave1 / 200;
    int leave2 = leave1 - 200 * num2;
    num3 = leave2 / 150;
    int leave3 = leave2 - 150 * num3;
    printf("输出：%d\n", leave3);
    return 0;
}*/

/*#include<stdio.h>
int main(void)
{
    int year;
    scanf("%d", &year);
    if (year % 4 == 0 && year % 100 != 0 || year % 4 == 0 && year % 400 == 0)
        printf("%d 是闰年！", year);
    else
        printf("%d 不是闰年！", year);
    return 0;
}*/

/*#include<stdio.h>
int nian(int n) {
    if (n % 4 == 0 && n % 100 != 0 || n % 4 == 0 && n % 400 == 0)
    {
        return 1000;
    }
    else {
        return 1001;
    }
}
int main() {
    int year, month, day;
    scanf_s("%d %d %d",&year, &month, &day);
    int Array[12]= { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int sum;
    if (month == 2 ) {
        if (day >= 30) {
            printf("输入不合法");
            return 1;
        }
    }
    if (month == 4 && month == 6 && month == 9 && month == 11) {
        if (day >= 31) {
            printf("输入不合法");
            return 1;
        }

    }
    if (nian(year) == 1001) {
        for (int i = 0; i < month-1; i++) {
            sum = sum+Array[i];
        }
        sum = sum + day;
    }
    else if (nian(year) == 1000) {
        Array[1] = 29;
        for (int i = 0; i < month-1; i++) {
            sum = sum+Array[i];
        }
        sum = sum + day;
    }
    printf("%d", sum);

}*/
/*#include<stdio.h>
int main() {
    int n, sum = 0;
    int num = 0;
    scanf_s("%d", &n);
    if (n < 3 || n>9) {
        printf("输入无效");
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            for (int k = 1; k <= n; k++) {
                if (i != j && j != k && i != k) {
                    sum = i * 100 + j * 10 + k;
                    printf("%d", sum);
                    num++;
                    if (num % 5 == 0) {
                        printf("\n");
                    }
                }
            }
        }
    }
}*/

/*#include <stdio.h>

int main() {
    int n;
    scanf_s("%d", &n);  // 读取输入的钞票面值

    int min_tip = n;  // 先假设最小小费就是钞票面值，后续更新
    for (int num350 = 0; num350 <= n / 350; num350++) {
        for (int num200 = 0; num200 <= (n - num350 * 350) / 200; num200++) {
            for (int num150 = 0; num150 <= (n - num350 * 350 - num200 * 200) / 150; num150++) {
                int total_cost = num350 * 350 + num200 * 200 + num150 * 150;
                int tip = n - total_cost;
                if (tip >= 0 && tip < min_tip) {
                    min_tip = tip;
                }
            }
        }
    }
    printf("%d\n", min_tip);

    return 0;
}*/
/*#include <stdio.h>
#include <stdlib.h>

// 函数用于判断是否能成功找零
int change_money(int arr[], int size) {
    int five_count = 0;
    int ten_count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == -1) {
            break;
        }
        else if (arr[i] == 5) {
            five_count++;
        }
        else if (arr[i] == 10) {
            if (five_count > 0) {
                five_count--;
                ten_count++;
            }
            else {
                return 0;
            }
        }
        else if (arr[i] == 20) {
            if (ten_count > 0 && five_count > 0) {
                ten_count--;
                five_count--;
            }
            else if (five_count >= 3) {
                five_count -= 3;
            }
            else {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int arr[100];  // 假设最多输入100个数字，可根据实际情况调整大小
    int i = 0;
    int num;
    // 循环读入数据，直到输入-1结束
    while (1) {
        scanf_s("%d", &num);
        if (num == -1) {
            break;
        }
        arr[i++] = num;
    }
    int result = change_money(arr, i);
    if (result) {
        printf("true\n");
    }
    else {
        printf("false\n");
    }
    return 0;
}*/
//请编写满足题目要求的程序

/*#include <stdio.h>
#include <math.h>
int NUM(int n) {
    if (n < 2)
        return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}
int main() {
    int m, n;
    scanf_s("%d %d", &m, &n);
    int max;
    int Max[100];
    for (int i = m; i <= n; i++) {
        for (int j = 1; j <= n - m; j++) {
            int len = 0;
            int Array[100];
            int num = i;
            while (num <= n && NUM(num)) {
                Array[len++] = num;
                num += i;
            }
            if (len > max) {
                max = len;
                for (int i= 0; i < len; i++) {
                    Max[i] = Array[i];
                }
            }
        }
    }
    for (int i = 0; i < max; i++) {
        printf("%d", Max[i]);
    }
}*/

/*#include<stdio.h>
int NUM(int Array[], int m) {
    int five = 0, ten = 0;
    for (int i = 0; i < m; i++) {
        if (Array[i] == 5) {
            five++;
        }
        else if (Array[i] == 10) {
            if (five > 0) {
                five--;
                ten++;
            }
            else {
                return 0;
            }
            if (Array[i] == 20) {
                if (ten > 0 && five > 0) {
                    ten--;
                    five--;
                }
                else if (five >= 3) {
                    five -= 3;
                }
                else {
                    return 0;
                }
            }
        }
    }
    return 1;
}
int main() {
    int Array[10];
    int i = 0;
    int m;
    while (1) {
        scanf_s("%d", &m);
        if (m == -1) {
            break;
        }
        Array[i++] = m;
    }
    if (NUM(Array, i)) {
        printf("true");
    }
    else {
        printf("false");
    }
}*/
#include <stdio.h>
#include <math.h>
int NUM(int n) {
    if (n < 2)
        return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}int main() {
    int m, n;
    scanf_s("%d %d", &m, &n);
    int max=0;
    int Max[100];
    for (int i = m; i <= n; i++) {
        for (int j = 1; j <= n - m; j++) {
            int len = 0;
            int Array[100];
            int num = i;
            while (num <= n && NUM(num)) {
                Array[len++] = num;
                num += i;
            }
            if (len > max) {
                max = len;
                for (int i = 0; i < len; i++) {
                    Max[i] = Array[i];
                }
            }
            for (int i = 0; i < max; i++) {
                printf("%d", Max[i]);
            }
            return 0;
        }
    }
}
