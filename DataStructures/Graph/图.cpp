#include <stdio.h>
#include <stdlib.h>
#define N  6
#define MAX  100
//邻接矩阵数据结构 
typedef  struct {
    int vcount;//顶点数
    int type;//0 无向图，1 有向图
    char  vexs[N];     // 顶点信息
    int  arcs[N][N]; //关系矩阵
} GraphMatrix;

//邻接表数据结构
struct EdgeNode { //边表中的结点
    int  endvex;     //相邻顶点在顶点表中下标
    int  weight;  //边的权
    struct EdgeNode* nextedge;   //链字段
};
typedef struct EdgeNode* EdgeList;

typedef struct
{
    char  vertex;  //记录顶点信息
    int degree;//用于记录顶点的入度，在拓扑排序时需使用
    EdgeList  edgelist;  //指向边表的指针
} VexNode;
typedef struct {
    VexNode  vexs[N];  //N个顶点
    int type;//0 无向图，1 有向图
    int vcount;//顶点数
} GraphList;



/*第一关 完成图初始化
*/
void printGraph(GraphMatrix* G)
{//本函数输出图的邻接矩阵
    int i, j;
    for (i = 0; i < G->vcount; i++)
    {
        //  printf("%c ",G->vexs[i]);
        for (j = 0; j < G->vcount; j++)
            printf("%d ", G->arcs[i][j]);
        printf("\n");
    }
}

/*第一关 完成图初始化-邻接矩阵
*/
GraphMatrix* initGraphMatrix()
{
    /*第一行输入图的类型、图的顶点数和边数，第二行输入各条边的两顶点的编号，按顶点编号从小到大的顺序输入。
  输出邻接矩阵，不需要考虑输入的数字非法情况，不输入顶点的信息*/
    GraphMatrix *G=(GraphMatrix *)malloc(sizeof(GraphMatrix));
    int ecount;
    scanf_s("%d %d %d", &G->type, &G->vcount,&ecount);
    int u, v;
    for (int i = 0; i < G->vcount; i++) {
        for (int j = 0; j < G->vcount; j++) {
            G->arcs[i][j] = 0;
        }
    }
    for (int i = 0; i < ecount; i++) {
        scanf_s("%d %d", &u, &v);
        if (G->type == 0) {
            G->arcs[u][v] = 1;
            G->arcs[v][u] = 1;
        }
        else { G->arcs[u][v] = 1; }
    }
    return G;
}
/*第二关 完成图初始化-邻接表,并完成输出图的邻接表函数
*/
GraphList* initGraphList()
{
    /*第一行输入图的类型、图的顶点数和边数，第二行输入各条边的两顶点的编号，按顶点编号从小到大的顺序输入。
  输出邻接表。不需考虑输入的数字非法情况，输入顶点的信息*/
    GraphList* G = (GraphList*)malloc(sizeof(GraphList));
    int ecount;
    scanf_s("%d %d %d", &G->type, &G->vcount, &ecount);
    int u, v;
    for (int i = 0; i < G->vcount; i++) {
        G->vexs[i].degree = 0;
        G->vexs[i].edgelist = NULL;
    }
    char vexs[100];
    scanf_s("%s", vexs, (unsigned)sizeof(vexs));
    int W = 0;
    for (int i = 0; i < ecount; i++) {
        scanf_s("%d %d %d", &u, &v,&W);
        EdgeList newEdge = (EdgeList)malloc(sizeof(struct EdgeNode));
        newEdge->endvex = v;
        newEdge->weight = W;
        newEdge->nextedge = NULL;
        if (G->type == 0) {
            newEdge->nextedge = G->vexs[u].edgelist;
            G->vexs[u].edgelist = newEdge;
            G->vexs[u].degree++;
            EdgeList newEdge1 = (EdgeList)malloc(sizeof(struct EdgeNode));
            newEdge1->endvex = u;
            newEdge1->weight = W;
            newEdge1->nextedge = G->vexs[v].edgelist;
            G->vexs[v].edgelist = newEdge1;
            G->vexs[v].degree++;
        }
        else {
            newEdge->weight = W;
            newEdge->nextedge = G->vexs[u].edgelist;
            G->vexs[u].edgelist = newEdge;
            G->vexs[v].degree++;
        }
    }
    return G;

}

void printGraphList(GraphList* G)
{
    /*输出邻接表，输出格式：顶点->邻接顶点编号->...*/
    for (int i = 0; i < G->vcount; i++) {
        printf("%d", i);
        EdgeList p = G->vexs[i].edgelist;
        while (p != NULL) {
            printf("->%d", p->endvex);
            p = p->nextedge;
        }
        printf("\n");
    }
}


/*第三关 完成图的广度遍历（周游），可根据需要添加自定义函数
*/

void BFS_list(GraphList* G)
{
    int Q[N];
    int front = 0, rear = 0;
    int visit[N] = { 0 };

    for (int i = 0; i < G->vcount; i++) {
        if (visit[i] == 0) {
            visit[i] = 1;
            Q[rear++] = i; 

            while (front < rear) {
                int node = Q[front++]; 
                printf("%d ", node); 
                EdgeList p = G->vexs[node].edgelist;
                while (p != NULL) {
                    int next = p->endvex;  
                    if (visit[next] == 0) { 
                        visit[next] = 1;
                        Q[rear++] = next;  
                    }
                    p = p->nextedge;
                }
            }
        }
    }
    printf("\n");
}

/*第四关 完成图的深度遍历（周游），可根据需要添加自定义函数
*/
void DFS_list(GraphList* G)
{
    int stack[N];
    int top = -1;
    int visit[N] = { 0 };
    for (int i = 0; i < G->vcount; i++) {
        if (visit[i] == 0) {
            stack[++top] = i;
            visit[i] = 1;
            while (top >= 0) {
                int node = stack[top--];
                printf("%d ", node);
                EdgeList p = G->vexs[node].edgelist;
                int temp[N], count = 0;
                while (p != NULL) {
                    if (visit[p->endvex] == 0) {
                        temp[count++] = p->endvex;
                        visit[p->endvex] = 1;
                    }
                    p = p->nextedge;
                }
                for (int j = count - 1; j >= 0; j--) {
                    stack[++top] = temp[j];
                }
            }
        }
    }
    printf("\n");
}

/*第六关 prim算法生成最小生成树
*/
int findmin(GraphList* G, int visit[], int* u, int* v) {
    int vcount = G->vcount;
    int min = MAX;  
    *u = -1; *v = -1;
    for (int i = 0; i < vcount; i++) {
        if (visit[i] == 1) {
            EdgeList p = G->vexs[i].edgelist;
            while (p != NULL) {
                int node = p->endvex;  
                if (visit[node] == 0 && p->weight < min) {
                    min = p->weight;
                    *u = i; 
                    *v = node;  
                }
                p = p->nextedge;
            }
        }
    }
    return min; 
}
void Prim_list(GraphList* G)
{
    int vcount = G->vcount;
    int visit[N] = { 0 };  
    int Tcount = 0;   
    visit[0] = 1;
    while (Tcount < vcount - 1) {
        int u, v;  
        int min_w = findmin(G, visit, &u, &v); 
        printf("%d %d ", u, v);
        visit[v] = 1;
        Tcount++;
    }
    printf("\n");
}

//// -------------------------- 第六关：Prim 算法（最小生成树） --------------------------
//void Prim_list(GraphList* G) {
//    int vcount = G->vcount;
//    int lowcost[N];  // 顶点到 MST 的最小权值
//    int adjvex[N];   // 最小权值对应的 MST 中的顶点
//    int visited[N] = { 0 };  // 标记是否加入 MST
//
//    // 初始化：从 0 号顶点开始
//    for (int i = 0; i < vcount; i++) {
//        lowcost[i] = INF;
//        adjvex[i] = 0;
//    }
//    // 0 号顶点的边初始化
//    EdgeList p = G->vexs[0].edgelist;
//    while (p != NULL) {
//        lowcost[p->endvex] = p->weight;
//        p = p->nextedge;
//    }
//    visited[0] = 1;  // 0 号顶点加入 MST
//    lowcost[0] = 0;  // 标记为已加入
//    for (int i = 1; i < vcount; i++) {  // 需选 vcount-1 条边
//        // 1. 找到 lowcost 中最小的未加入 MST 的顶点 k
//        int min = INF, k = -1;
//        for (int j = 0; j < vcount; j++) {
//            if (!visited[j] && lowcost[j] < min) {
//                min = lowcost[j];
//                k = j;
//            }
//        }
//        // 2. 输出边（adjvex[k] -> k）
//        printf("%c-%c %d\n", G->vexs[adjvex[k]].vertex, G->vexs[k].vertex, lowcost[k]);
//        visited[k] = 1;  // k 加入 MST
//
//        // 3. 更新 lowcost：k 加入后，其他顶点到 MST 的最小权值
//        p = G->vexs[k].edgelist;
//        while (p != NULL) {
//            int v = p->endvex;
//            if (!visited[v] && p->weight < lowcost[v]) {
//                lowcost[v] = p->weight;
//                adjvex[v] = k;
//            }
//            p = p->nextedge;
//        }
//    }
//}