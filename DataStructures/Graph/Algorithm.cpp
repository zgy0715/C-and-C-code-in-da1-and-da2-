#include "Algorithm.h"
#include "GraphOperations.h"
#include <vector>
#include <queue>
#include <climits>
#include <iostream>
using namespace std;

// Dijkstra算法查找最短路径
bool dijkstra(GraphMatrix* graph, const string& startCity, const string& endCity,
    TargetType target, TransportSelection transportSel, int& total, stack<PathNode>& path) {

    if (!graph) return false;// 查找起始和目标城市编号
    int u0 = findCityNo(graph, startCity);
    int v0 = findCityNo(graph, endCity);
    if (u0 == -1 || v0 == -1) {
        return false;
    }

    int n = graph->size;
    if (u0 == v0) {  // 起点和终点相同
        total = 0;
        return true;
    }
    vector<int> dist(n, INT_MAX / 2);  // 距离数组
    vector<bool> visited(n, false);    // 访问标记
    vector<PreInfo> preInfo(n, { -1, TransportMode::ROAD });  // 前驱信息

    dist[u0] = 0;// 初始化起点到其他节点的直接距离
    for (int v = 0; v < n; ++v) {
        if (v == u0) continue;

        // 公路
        if (isTransportModeAllowed(TransportMode::ROAD, transportSel) &&
            graph->graphRoad[u0][v].exists) {
            int val = getEdgeValue(graph->graphRoad[u0][v], target);
            if (val < dist[v]) {
                dist[v] = val;
                preInfo[v] = { u0, TransportMode::ROAD };
            }
        }

        // 铁路
        if (isTransportModeAllowed(TransportMode::RAILWAY, transportSel) &&
            graph->graphRailway[u0][v].exists) {
            int val = getEdgeValue(graph->graphRailway[u0][v], target);
            if (val < dist[v]) {
                dist[v] = val;
                preInfo[v] = { u0, TransportMode::RAILWAY };
            }
        }

        // 航空
        if (isTransportModeAllowed(TransportMode::AIR, transportSel) &&
            graph->graphAir[u0][v].exists) {
            int val = getEdgeValue(graph->graphAir[u0][v], target);
            if (val < dist[v]) {
                dist[v] = val;
                preInfo[v] = { u0, TransportMode::AIR };
            }
        }
    }

    visited[u0] = true;

    // 主循环：更新最短路径
    for (int i = 1; i < n; ++i) {// 找未访问的最短距离节点
        int minDist = INT_MAX / 2;
        int u = -1;
        for (int j = 0; j < n; ++j) {
            if (!visited[j] && dist[j] < minDist) {
                minDist = dist[j];
                u = j;
            }
        }
        if (u == -1) break;  // 无可达节点
        visited[u] = true;
        if (u == v0) break;  // 已找到目标节点

        for (int v = 0; v < n; ++v) {
            if (!visited[v]) {
                // 公路
                if (isTransportModeAllowed(TransportMode::ROAD, transportSel) &&
                    graph->graphRoad[u][v].exists) {
                    int val = getEdgeValue(graph->graphRoad[u][v], target);
                    if (dist[u] + val < dist[v]) {
                        dist[v] = dist[u] + val;
                        preInfo[v] = { u, TransportMode::ROAD };
                    }
                }

                // 铁路
                if (isTransportModeAllowed(TransportMode::RAILWAY, transportSel) &&
                    graph->graphRailway[u][v].exists) {
                    int val = getEdgeValue(graph->graphRailway[u][v], target);
                    if (dist[u] + val < dist[v]) {
                        dist[v] = dist[u] + val;
                        preInfo[v] = { u, TransportMode::RAILWAY };
                    }
                }

                // 航空
                if (isTransportModeAllowed(TransportMode::AIR, transportSel) &&
                    graph->graphAir[u][v].exists) {
                    int val = getEdgeValue(graph->graphAir[u][v], target);
                    if (dist[u] + val < dist[v]) {
                        dist[v] = dist[u] + val;
                        preInfo[v] = { u, TransportMode::AIR };
                    }
                }
            }
        }
    }

    if (dist[v0] == INT_MAX / 2) {  // 无路径
        return false;
    }
    // 构建路径
    total = dist[v0];
    int current = v0;
    while (current != u0) {
        PreInfo pi = preInfo[current];
        if (pi.preVex == -1) return false;  // 路径异常
        path.push({ current, pi.transportMode });
        current = pi.preVex;
    }

    return true;
}








// BFS判断连通性
bool isConnected(GraphMatrix* graph, const string& startCity, const string& endCity,
    TransportSelection transportSel) {
    if (!graph) return false;
    // 查找起始和目标城市编号
    int start = findCityNo(graph, startCity);
    int end = findCityNo(graph, endCity);
    if (start == -1 || end == -1) {
        return false;
    }
    int n = graph->size;
    if (start == end) return true;  // 起点和终点相同

    vector<bool> visited(n, false);
    queue<int> q;
    visited[start] = true;
    q.push(start);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        // 遍历所有可能的下一个节点
        for (int v = 0; v < n; ++v) {
            if (!visited[v]) {
                bool canReach = false;

                // 检查是否有允许的交通方式连接
                if (isTransportModeAllowed(TransportMode::ROAD, transportSel) &&
                    graph->graphRoad[u][v].exists) {
                    canReach = true;
                }
                if (isTransportModeAllowed(TransportMode::RAILWAY, transportSel) &&
                    graph->graphRailway[u][v].exists) {
                    canReach = true;
                }
                if (isTransportModeAllowed(TransportMode::AIR, transportSel) &&
                    graph->graphAir[u][v].exists) {
                    canReach = true;
                }

                if (canReach) {
                    if (v == end) return true;  // 找到目标节点
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }

    return false;
}



//Floyd算法
void FloydCore(GraphMatrix* graph, TargetType target, TransportSelection transportSel,
    vector<vector<int>>& distMatrix,
    vector<vector<PreInfo>>& preInfoMatrix) { 
    if (!graph) return;
    int n = graph->size;

    distMatrix.assign(n, vector<int>(n, INT_MAX / 2));
    preInfoMatrix.assign(n, vector<PreInfo>(n, { -1, TransportMode::ROAD }));

    for (int i = 0; i < n; ++i) {
        distMatrix[i][i] = 0;
    }
    for (int i = 0; i < n; ++i) { 
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;

            // 公路
            if (isTransportModeAllowed(TransportMode::ROAD, transportSel) &&
                graph->graphRoad[i][j].exists) {
                int val = getEdgeValue(graph->graphRoad[i][j], target);
                if (val < distMatrix[i][j]) {
                    distMatrix[i][j] = val;
                    preInfoMatrix[i][j] = { i, TransportMode::ROAD };
                }
            }
            // 铁路
            if (isTransportModeAllowed(TransportMode::RAILWAY, transportSel) &&
                graph->graphRailway[i][j].exists) {
                int val = getEdgeValue(graph->graphRailway[i][j], target);
                if (val < distMatrix[i][j]) {
                    distMatrix[i][j] = val;
                    preInfoMatrix[i][j] = { i, TransportMode::RAILWAY };
                }
            }
            // 航空
            if (isTransportModeAllowed(TransportMode::AIR, transportSel) &&
                graph->graphAir[i][j].exists) {
                int val = getEdgeValue(graph->graphAir[i][j], target);
                if (val < distMatrix[i][j]) {
                    distMatrix[i][j] = val;
                    preInfoMatrix[i][j] = { i, TransportMode::AIR };
                }
            }
        }
    }
    //i j k
    // Floyd 核心三重循环
    for (int j = 0; j < n; ++j) {
        for (int i = 0; i < n; ++i) { //起点
            for (int k = 0; k < n; ++k) {   // 终点
                if (distMatrix[i][j] + distMatrix[j][k] < distMatrix[i][k]) {
                    distMatrix[i][k] = distMatrix[i][j] + distMatrix[j][k];
                    preInfoMatrix[i][k] = preInfoMatrix[j][k]; // 更新前驱
                }
            }
        }
    }
}

//路径重建函数
bool buildPathFromFloyd(GraphMatrix* graph, int startNo, int endNo,
    const vector<vector<PreInfo>>& preInfoMatrix, stack<PathNode>& path) {
    if (startNo == endNo) return true;
    if (preInfoMatrix[startNo][endNo].preVex == -1) return false;

    int current = endNo;
    while (current != startNo) {
        PreInfo pi = preInfoMatrix[startNo][current];
        if (pi.preVex == -1) return false;
        path.push({ current, pi.transportMode });
        current = pi.preVex;
    }
    return true;
}

//主函数
bool Floyd(GraphMatrix* graph, const string& startCity, const string& endCity,
    TargetType target, TransportSelection transportSel, int& total, stack<PathNode>& path) {
    if (!graph) return false;

    int startNo = findCityNo(graph, startCity);
    int endNo = findCityNo(graph, endCity);
    if (startNo == -1 || endNo == -1) return false;

    vector<vector<int>> distMatrix;
    vector<vector<PreInfo>> preInfoMatrix;

    FloydCore(graph, target, transportSel, distMatrix, preInfoMatrix);

    if (distMatrix[startNo][endNo] == INT_MAX / 2) return false;

    total = distMatrix[startNo][endNo];

    return buildPathFromFloyd(graph, startNo, endNo, preInfoMatrix, path);
}