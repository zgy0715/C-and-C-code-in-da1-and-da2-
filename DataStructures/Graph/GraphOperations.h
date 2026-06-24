#pragma once
#pragma once
#include "TransportDefs.h"
#include <string>
using namespace std;

// 辅助函数：根据城市名查找编号（未找到返回-1）
int findCityNo(const GraphMatrix* graph, const string& cityName);

// 辅助函数：根据编号查找城市名（未找到返回空字符串）
string findCityName(const GraphMatrix* graph, int cityNo);

// 创建图
GraphMatrix* createGraph();

// 向图中添加城市
void addCity(GraphMatrix* graph, const string& cityName);

// 初始化图的邻接矩阵
void initGraphMatrices(GraphMatrix* graph);

// 向图中添加边
void addEdge(GraphMatrix* graph, const string& startCity, const string& endCity,
    TransportMode mode, int cost, int time, int distance);

// 从图中删除边
void removeEdge(GraphMatrix* graph, const string& startCity, const string& endCity, TransportMode mode);

// 销毁图并释放内存
void destroyGraph(GraphMatrix* graph);