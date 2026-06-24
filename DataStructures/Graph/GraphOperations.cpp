#include "GraphOperations.h"
#include <iostream>

// 根据城市名查找编号
int findCityNo(const GraphMatrix* graph, const string& cityName) {
    if (!graph) return -1;
    for (const auto& city : graph->cities) {
        if (city.name == cityName) {
            return city.no;
        }
    }
    return -1; 
}

// 根据编号查找城市名
string findCityName(const GraphMatrix* graph, int cityNo) {
    if (!graph || cityNo < 0 || cityNo >= graph->size) return "";
    for (const auto& city : graph->cities) {
        if (city.no == cityNo) {
            return city.name;
        }
    }
    return "";
}

// 创建图
GraphMatrix* createGraph() {
    GraphMatrix* graph = new GraphMatrix;
    graph->size = 0;
    graph->graphRoad = nullptr;
    graph->graphRailway = nullptr;
    graph->graphAir = nullptr;
    return graph;
}

// 向图中添加城市
void addCity(GraphMatrix* graph, const string& cityName) {
    if (!graph || cityName.empty()) return;
    // 检查城市是否已存在
    if (findCityNo(graph, cityName) != -1) {
        return;
    }
    // 新增城市，编号为当前size
    graph->cities.emplace_back(cityName, graph->size);
    graph->size++;  // 更新节点数量
}

// 初始化图的邻接矩阵
void initGraphMatrices(GraphMatrix* graph) {
    if (!graph || graph->size == 0) return;
    int n = graph->size;

    // 初始化公路矩阵
    graph->graphRoad = new Edge * [n];
    for (int i = 0; i < n; ++i) {
        graph->graphRoad[i] = new Edge[n];
        for (int j = 0; j < n; ++j) {
            graph->graphRoad[i][j] = { false, 0, 0, 0 };
        }
    }

    // 初始化铁路矩阵
    graph->graphRailway = new Edge * [n];
    for (int i = 0; i < n; ++i) {
        graph->graphRailway[i] = new Edge[n];
        for (int j = 0; j < n; ++j) {
            graph->graphRailway[i][j] = { false, 0, 0, 0 };
        }
    }

    // 初始化航空矩阵
    graph->graphAir = new Edge * [n];
    for (int i = 0; i < n; ++i) {
        graph->graphAir[i] = new Edge[n];
        for (int j = 0; j < n; ++j) {
            graph->graphAir[i][j] = { false, 0, 0, 0 };
        }
    }
}

// 向图中添加边
void addEdge(GraphMatrix* graph, const string& startCity, const string& endCity,
    TransportMode mode, int cost, int time, int distance) {
    if (!graph) return;
    // 查找城市编号
    int u = findCityNo(graph, startCity);
    int v = findCityNo(graph, endCity);
    if (u == -1 || v == -1) {  // 未找到城市
        return;
    }

    Edge edge = { true, cost, time, distance };
    // 根据交通方式添加到对应矩阵
    switch (mode) {
    case TransportMode::ROAD:
        graph->graphRoad[u][v] = edge;
        break;
    case TransportMode::RAILWAY:
        graph->graphRailway[u][v] = edge;
        break;
    case TransportMode::AIR:
        graph->graphAir[u][v] = edge;
        break;
    }
}

// 从图中删除边
void removeEdge(GraphMatrix* graph, const string& startCity, const string& endCity, TransportMode mode) {
    if (!graph) return;
    int u = findCityNo(graph, startCity);
    int v = findCityNo(graph, endCity);
    if (u == -1 || v == -1) {
        cout << "起始或目标城市不存在！" << endl;
        return;
    }

    Edge emptyEdge = { false, 0, 0, 0 };
    switch (mode) {
    case TransportMode::ROAD:
        graph->graphRoad[u][v] = emptyEdge;
        cout << "成功删除公路：" << startCity << " -> " << endCity << endl;
        break;
    case TransportMode::RAILWAY:
        graph->graphRailway[u][v] = emptyEdge;
        cout << "成功删除铁路：" << startCity << " -> " << endCity << endl;
        break;
    case TransportMode::AIR:
        graph->graphAir[u][v] = emptyEdge;
        cout << "成功删除航空：" << startCity << " -> " << endCity << endl;
        break;
    default: cout << "无效的交通方式！" << endl;
    }
}

// 销毁图并释放内存
void destroyGraph(GraphMatrix* graph) {
    if (!graph) return;
    int n = graph->size;

    // 释放公路矩阵
    if (graph->graphRoad) {
        for (int i = 0; i < n; ++i) delete[] graph->graphRoad[i];
        delete[] graph->graphRoad;
    }

    // 释放铁路矩阵
    if (graph->graphRailway) {
        for (int i = 0; i < n; ++i) delete[] graph->graphRailway[i];
        delete[] graph->graphRailway;
    }

    // 释放航空矩阵
    if (graph->graphAir) {
        for (int i = 0; i < n; ++i) delete[] graph->graphAir[i];
        delete[] graph->graphAir;
    }

    delete graph;
}