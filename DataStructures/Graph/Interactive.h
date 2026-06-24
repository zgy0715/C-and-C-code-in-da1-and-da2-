#pragma once
#pragma once
#include "TransportDefs.h"
using namespace std;

// 路径规划功能
void pathPlanning(GraphMatrix* graph);

// 连通性检查功能
void connectivityCheck(GraphMatrix* graph);

// 添加交通连接功能
void addEdgeInteractive(GraphMatrix* graph);

// 删除交通连接功能
void removeEdgeInteractive(GraphMatrix* graph);

// 显示所有城市
void showAllCities(GraphMatrix* graph);