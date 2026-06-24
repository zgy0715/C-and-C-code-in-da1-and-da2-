/*#include<stdio.h>
#include<string.h>
int main() {
	int n;
	scanf_s("%d", &n);
	for (int i = 0; i < n; i++) {
		char str[100];
		scanf_s("%s", str);
		int len = strlen(str);
		int num = 0;
		for (int i = 0; i < len; i++) {
			if (str[i] >= '0' && str[i] <= '9') {
				num++;
			}
		}
	}

	return 0;
}*/
/*/#include<stdio.h>
#include<string.h>
int main() {
	char stra[100];
	char strb[100];
	fgets(stra, 100, stdin);
	fgets(strb, 100, stdin);



}*/
/*#include<stdio.h>
#include<string.h>
int main() {
	char temp;
	char str1[20], str2[20], str3[20];
	fgets(str1, 20, stdin);
	fgets(str2, 20, stdin);
	fgets(str3, 20, stdin);
	int len1 = strlen(str1);
	int len2 = strlen(str2);
	int len3 = strlen(str3);
	for (int i = 0; i < len1; i++) {
		for (int j = i + 1; j < len1; j++) {
			if (str1[i] < str1[j]) {
				temp = str1[i];
				str1[i] = str1[j];
				str1[j] = temp;
			}
		}
	}for (int i = 0; i < len2; i++) {
		for (int j = i + 1; j < len2; j++) {
			if (str2[i] < str2[j]) {
				temp = str2[i];
				str2[i] = str2[j];
				str2[j] = temp;
			}
		}
	}for (int i = 0; i < len3; i++) {
		for (int j = i + 1; j < len3; j++) {
			if (str3[i] < str3[j]) {
				temp = str3[i];
				str3[i] = str3[j];
				str3[j] = temp;
			}
		}
	}
	printf("%s\n%s\n%s\n", str3, str2, str1);
}*/
/*#include <stdio.h>
#include <string.h>

int main() {
	char str1[20], str2[20], str3[20];
	scanf_s("%s", str1);
	scanf_s("%s", str2);
	scanf_s("%s", str3);

	char temp[20];
	if (strcmp(str1, str2) > 0) {
		strcpy(temp, str1);
		strcpy(str1, str2);
		strcpy(str2, temp);
	}
	if (strcmp(str1, str3) > 0) {
		strcpy(temp, str1);
		strcpy(str1, str3);
		strcpy(str3, temp);
	}
	if (strcmp(str2, str3) > 0) {
		strcpy(temp, str2);
		strcpy(str2, str3);
		strcpy(str3, temp);
	}

	printf("%s\n%s\n%s\n", str3, str2, str1);
	return 0;
}*/
/*#include <stdio.h>
#include <string.h>
int main() {
	
	char str1[100];
	char str2[100];
	int len = strlen(str1);
	int n;
	scanf_s("%s", str1);
	scanf_s("%s", str2);
	scanf_s("%d", &n);
	for (int i = 0; i < n; i++) {
		printf("%c", str1[i]);
	}
	printf("%s", str2);
	for (int i = n; i < len; i++) {
		printf("%c", str1[i]);
	}
	return 0;
}*/
/*#include <stdio.h>
#include <string.h>
int main() {
	int n=0, m=0, i;
	char str1[100], str2[100];
	char min = str1[0], max = str2[0];
	scanf_s("%s", str1);
	scanf_s("%s", str2);
	int len1 = strlen(str1);
	int len2 = strlen(str2);
	for (int i = 1; i < len1; i++) {
		if (str1[i] < min) {
			min = str1[i];
			n = i;
		}
	}
	printf("%d", n);
	for (i = 1; i < len2; i++) {
		if (max < str2[i]) {
			max = str2[i];
			m = i;
		}
	}printf("%d", m);
	/*for (int i = 0; i < n; i++) {
		printf("%c", str1[i]);
	}
	printf("%c", str2[m]);
	for (int i = n; i < len1; i++) {
		printf("%c", str1[i]);
	}

}*/
/*#include <stdio.h>
#include <string.h>

int main() {
	char str[100];
	printf("请输入一个字符串：");
	scanf_s("%s", str);

	int len = strlen(str);
	char max_char = str[0];
	int max_index = 0;

	for (int i = 1; i < len; i++) {
		if (str[i] > max_char) {
			max_char = str[i];
			max_index = i;
		}
	}

	printf("最大字符 '%c' 的位置是：%d\n", max_char, max_index);

	return 0;
}*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
	char str[101];
	while (1) {
		fgets(str, 101, stdin);
		if (strstr(str, "stop") != NULL) {
			break;
		}
		int len = strlen(str);
		if (str[len - 1] == '\n') {
			str[len - 1] = '\0';
		}
		int wordLen = 0;
		int totalLen = 0;
		char longestWord[20];
		int maxLen = 0;
		for (int i = 0; i < len; i++) {
			if (isalnum(str[i])) {
				wordLen++;
			}
			else if (wordLen > 0) {
				totalLen += wordLen;
				if (wordLen > maxLen) {
					maxLen = wordLen;
					strncpy(longestWord, str + i - wordLen, wordLen);
					longestWord[wordLen] = '\0';
				}
				wordLen = 0;
			}
		}
		if (wordLen > 0) {
			totalLen += wordLen;
			if (wordLen > maxLen) {
				maxLen = wordLen;
				strncpy(longestWord, str + len - wordLen, wordLen);
				longestWord[wordLen] = '\0';
			}
		}
		printf("%d %s\n", totalLen, longestWord);
	}
	return 0;
}