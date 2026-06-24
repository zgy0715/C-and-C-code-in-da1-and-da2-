#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义客房信息结构体
typedef struct roomInfo
{
    char roomN[7]; // 客房号
    int price;     // 价格
    int beds;      // 床位数
    char state[5]; // 入住状态
} Room;

// 定义链表节点结构体
typedef struct Node
{
    Room data;
    struct Node* next;
} Node;

// 初始化客房信息链表，从文件读入n个客房信息
int InitRoomInfo(Node** head, int n)
{
    FILE* fp = fopen("room_info.txt", "r");
    if (fp == NULL)
    {
        return -1;
    }
    *head = NULL;
    Node* tail = NULL;
    int count = 0;
    while (count < n && !feof(fp))
    {
        Node* newNode = (Node*)malloc(sizeof(Node));
        if (newNode == NULL)
        {
            return -1;
        }
        fscanf(fp, "%s %d %d %s", newNode->data.roomN, &newNode->data.price, &newNode->data.beds, newNode->data.state);
        newNode->next = NULL;
        if (*head == NULL)
        {
            *head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }
    fclose(fp);
    return count;
}

// 统计价位为price的空闲房间数
int CountEmptyRoom(Node* head, int n, int price)
{
    int count = 0;
    Node* p = head;
    while (p != NULL)
    {
        if (p->data.price == price && strcmp(p->data.state, "空闲") == 0)
        {
            count++;
        }
        p = p->next;
    }
    return count;
}

// 预定价位为price的房间，若有空闲则设置为预定并返回客房号，否则返回NULL
char* BookRoom(Node* head, int n, int price)
{
    Node* p = head;
    while (p != NULL)
    {
        if (p->data.price == price && strcmp(p->data.state, "空闲") == 0)
        {
            strcpy(p->data.state, "预定");
            return p->data.roomN;
        }
        p = p->next;
    }
    return NULL;
}

// 删除roomN表示的客房号，并更新文件room_info.txt中的客房信息，返回改变后的客房信息链表头指针
Node* delRoom(Node* head, int n, char* roomN)
{
    Node* prev = NULL;
    Node* p = head;
    FILE* fp = fopen("room_info.txt", "w");
    if (fp == NULL)
    {
        return head;
    }
    while (p != NULL)
    {
        if (strcmp(p->data.roomN, roomN) != 0)
        {
            fprintf(fp, "%s %d %d %s\n", p->data.roomN, p->data.price, p->data.beds, p->data.state);
            if (prev == NULL)
            {
                head = p->next;
            }
            else
            {
                prev->next = p->next;
            }
            Node* nextNode = p->next;
            free(p);
            p = nextNode;
        }
        else
        {
            prev = p;
            p = p->next;
        }
    }
    fclose(fp);
    return head;
}

// 主函数用于测试功能
int main()
{
    Node* roomList = NULL;
    int numRooms = 10; // 假设初始读入10个客房信息，可根据实际情况修改
    int initResult = InitRoomInfo(&roomList, numRooms);
    if (initResult == -1)
    {
        printf("初始化客房信息失败！\n");
        return 1;
    }

    int priceToCheck = 200; // 假设要检查价格为200的空闲房间数，可修改
    int emptyCount = CountEmptyRoom(roomList, numRooms, priceToCheck);
    printf("价位为 %d 的空闲房间数为：%d\n", priceToCheck, emptyCount);

    char* bookedRoom = BookRoom(roomList, numRooms, priceToCheck);
    if (bookedRoom != NULL)
    {
        printf("成功预定房间，客房号为：%s\n", bookedRoom);
    }
    else
    {
        printf("没有可预定的该价位房间\n");
    }

    char roomToDelete[7] = "1002"; // 假设要删除客房号为1002的房间，可修改
    Node* newRoomList = delRoom(roomList, numRooms, roomToDelete);
    if (newRoomList != roomList)
    {
        printf("成功删除客房号为 %s 的房间\n", roomToDelete);
        roomList = newRoomList;
    }
    else
    {
        printf("未找到要删除的客房号对应的房间\n");
    }

    // 释放链表内存
    Node* p = roomList;
    Node* next;
    while (p != NULL)
    {
        next = p->next;
        free(p);
        p = next;
    }

    return 0;
}
