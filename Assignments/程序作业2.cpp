/*#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<malloc.h>
typedef struct roomIfo {
	char roomN[7];
	int price;
	int beds;
	int state;
}Room;
typedef struct Node {
	Room room;
	struct Node* next;
}RoomNode;
void saveInfo(RoomNode* head) {
	RoomNode* p = head->next;
	FILE* fp = fopen("TextFile1.txt", "w");
	if (fp) {
		p = head->next;
		while(p){
			fprintf(fp, "%s %d %d %d\n", p->room.roomN, p->room.price, p->room.beds, p->room.state);
			p = p->next;
		}
		printf("文件更新\n");
		fclose(fp);
	}
	else
		printf("error");
}
void print(RoomNode* head) {
	RoomNode* p = head->next;
	while (p) {
		printf("%s %d %d %d\n", p->room.roomN, p->room.price, p->room.beds, p->room.state);
		p = p->next;
	}
}
int InitRoomInfo(RoomNode** head, int n) {


}
int CountEmptyRoom(RoomNode* head, int price) {

}
char* BookRoom(RoomNode* head, int price) {

}
RoomNode* delRoom(RoomNode* head, char* roomN) {

}
int main(){


}*/
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

typedef struct roomInfo
{
    char roomN[7];    //客房号
    int price;        //价格
    int beds;         //床位数
    int state;        //入住状态: 0表示空闲；1表示预定
} Room;

typedef struct Node
{
    Room room;
    struct Node* next; //后继指针
} RoomNode;

//添加一个写文件的函数，便于更新文件
void saveInfo(RoomNode* head)
{
    RoomNode* p = head->next;
    FILE* fp = fopen("TextFile1.txt", "w");
    if (fp)
    {
        p = head->next;
        while (p)
        {
            fprintf(fp, "%s %d %d %d\n", p->room.roomN, p->room.price, p->room.beds, p->room.state);
            p = p->next;
        }
        printf("文件已更新！\n");
        fclose(fp);
    }
    else
        printf("文件打开错误\n");
}

//添加一个函数，用于浏览记录
void printRecords(RoomNode* head)
{
    printf("\n浏览记录：\n");
    RoomNode* p = head->next;
    while (p)
    {
        printf("%s %d %d %d\n", p->room.roomN, p->room.price, p->room.beds, p->room.state);
        p = p->next;
    }
}

// (1)从文件TextFile1.txt中读入n个客房信息,并采用链式存储，成功则返回读取的记录数，失败返回-1。
int InitRoomInfo(RoomNode** head, int n)
{
    RoomNode* newnode = NULL, * endnode = *head;
    FILE* fp = fopen("TextFile1.txt", "r");
    if (fp)
    {
        for (int i = 0; i < n; i++) //依次读入记录，并采用为插入法插入链表
        {
            newnode = (RoomNode*)malloc(sizeof(RoomNode));
            fscanf_s(fp, "%s %d %d %d", newnode->room.roomN, &(newnode->room.price), &(newnode->room.beds), &(newnode->room.state));
            endnode->next = newnode;
            endnode = newnode;
        }
        endnode->next = NULL;
        fclose(fp);
        return n;
    }
    return -1;
}

// (2)统计价位为price的空闲房间数
int CountEmptyRoom(RoomNode* head, int price)
{
    int freerooms = 0;
    RoomNode* p = head->next;
    while (p)
    {
        if (p->room.price == price && !p->room.state)
            freerooms++;
        p = p->next;
    }
    return freerooms;
}

//(3)预定价位为price的房间。如果该价位有空闲房间，则将该房间从“空闲”设置为“预定”，返回该客房号；
// 如果没有，返回NULL。
char* BookRoom(RoomNode* head, int price)
{
    RoomNode* p = head->next;
    while (p)
    {
        if (p->room.state == 0 && p->room.price == price)
        {
            p->room.state = 1;
            printf("成功预定房间%s\n", p->room.roomN);
            return p->room.roomN;
        }
        p = p->next;
    }
    printf("￥%d 无剩余房间\n", price);
    return NULL;
}

//(4)删除roomN表示的客房号，并更新文件TextFile1.txt中的客房信息。返回改变后的客房信息链表头指针。
RoomNode* delRoom(RoomNode* head, char* roomN)
{
    RoomNode* pre = head, * p = head->next;
    int flag = 0; //链表是否发生改变。flag=0表示链表没发生改变
    while (p)
    {
        if (!strcmp(p->room.roomN, roomN)) //找到 roomN表示的客房号的房间
        {
            if (p->room.state)
                printf("该房间已被预定，不能删除！\n");
            else
            {
                pre->next = p->next; //删除该客房号结点
                free(p);             //释放该结点的存储空间
                flag = 1;
                printf("删除成功\n");
            }
            break;
        }
        pre = p;
        p = p->next;
    }
    //如果链表发生改变，则更新文件
    if (flag)
        saveInfo(head);
    return head;
}

void menu()
{
    printf("输入操作选项：\n\t1：从文件读取记录\n\t2：统计空房间\n\t3：预定房间\n\t4：删除房间\n\t0：退出\n");
}

//主函数
int main()
{
    //创建一个带头结点的空链表
    RoomNode* head = (RoomNode*)malloc(sizeof(RoomNode));
    head->next = NULL;

    //定义其它需要的局部变量
    int n;                //要求读取记录数量
    int recordN = 0;      //成功读入记录数量
    int price;
    int freerooms;
    char* roomN = NULL;
    int choice; //操作选项

    //调用函数测试功能
    menu();
    while (1)
    {
        printf("\n请选择：");
        scanf_s("%d", &choice);
        switch (choice)
        {
        case 1: //测试功能（1）：读取记录
            printf("读取记录数量：");
            scanf_s("%d", &n);
            recordN = InitRoomInfo(&head, n);
            printf("成功读入记录数量：%d\n", recordN);
            printRecords(head);
            break;
        case 2: //测试功能（2）：统计价位为price的空闲房间数
            printf("\n空房统计，输入房价：");
            scanf_s("%d", &price);
            freerooms = CountEmptyRoom(head, price);
            printf("空房间数量：%d\n", freerooms);
            break;
        case 3: //测试功能（3）：预定价位为price的房间,...
            printf("\n预定房间，输入房价:");
            scanf_s("%d", &price);
            roomN = BookRoom(head, price);
            if (roomN)
                saveInfo(head);
            break;
        case 4: //测试功能（4）：删除roomN表示的客房号，并更新文件TextFile1.txt中的客房信息。...
            roomN = (char*)malloc(sizeof(char) * 7);
            printf("\n删除房间，输入房号：");
            scanf_s("%s", roomN);
            head = delRoom(head, roomN);
            printRecords(head);
            break;
        case 0:
            exit(0);
        }
    }
    return 0;
}