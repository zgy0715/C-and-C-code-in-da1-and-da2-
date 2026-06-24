#pragma once
#pragma once
#include "TransportDefs.h"
#include <stack>
#include <string>
#include <vector>
using namespace std;

// Floyd算法相关声明
void floyd(GraphMatrix* graph, TargetType target, TransportSelection transportSel,
    vector<vector<int>>& dist, vector<vector<PreInfo>>& pre);

bool getPathFromFloyd(GraphMatrix* graph, int start, int end,
    const vector<vector<PreInfo>>& pre, stack<PathNode>& path);

bool floydPath(GraphMatrix* graph, const string& startCity, const string& endCity,
    TargetType target, TransportSelection transportSel, int& total, stack<PathNode>& path);

// Dijkstra算法查找最短路径
bool dijkstra(GraphMatrix* graph, const string& startCity, const string& endCity,
    TargetType target, TransportSelection transportSel, int& total, stack<PathNode>& path);

// BFS判断连通性
bool isConnected(GraphMatrix* graph, const string& startCity, const string& endCity,
    TransportSelection transportSel);