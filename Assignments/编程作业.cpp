//mingwen:明文；key:密钥；miwen: 加密后的密文
/*#include<stdio.h>
#include<string.h>
void encryption(char* mingwen, char* key, char* miwen)
{
    int i, j, len;
    len = strlen(mingwen);
    for (i = 0, j = 0; i < len; i++)
    {
        if (i % strlen(key) == 0)
        {
            j = j % strlen(key);
        }
        miwen[i] = mingwen[i] ^ key[j++];
    }
    miwen[i] = '\0';
}

int main()
{
    char mingwen[100], miwen[100];
    char key[30]; // 密钥
    int i, j, len;
    printf("输入密钥：\n");
    fgets(key, sizeof(key), stdin);
    printf("输入明文：\n");
    fgets(mingwen, sizeof(mingwen), stdin);
    encryption(mingwen, key, miwen);
    printf("加密后的密文：\n");
    printf("%s", miwen);
    return 0;
}*/