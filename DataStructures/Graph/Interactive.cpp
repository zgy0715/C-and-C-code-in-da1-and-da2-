#include "Interactive.h"
#include "GraphOperations.h"
#include "Algorithm.h"
#include "TransportDefs.h"
#include <iostream>
#include <stack>

// 路径规划功能
void pathPlanning(GraphMatrix* graph) {
    string startCity, endCity;
    cout << "\n请输入起始城市：";
    cin >> startCity;
    cout << "请输入目标城市：";
    cin >> endCity;

    int targetChoice;
    cout << "\n请选择规划目标：" << endl;
    cout << "1. 费用最少" << endl;
    cout << "2. 时间最短" << endl;
    cout << "3. 距离最短" << endl;
    cout << "请选择（1-3）：";
    cin >> targetChoice;

    TargetType target;
    switch (targetChoice) {
    case 1: target = TargetType::COST; break;
    case 2: target = TargetType::TIME; break;
    case 3: target = TargetType::DISTANCE; break;
    default:
        cout << "无效选择！" << endl;
        return;
    }

    int transportChoice;
    cout << "\n请选择交通方式：" << endl;
    cout << "1. 仅公路" << endl;
    cout << "2. 仅铁路" << endl;
    cout << "3. 仅航空" << endl;
    cout << "4. 公路+铁路" << endl;
    cout << "5. 公路+航空" << endl;
    cout << "6. 铁路+航空" << endl;
    cout << "7. 所有交通方式" << endl;
    cout << "请选择（1-7）：";
    cin >> transportChoice;

    TransportSelection transportSel;
    switch (transportChoice) {
    case 1: transportSel = TransportSelection::ROAD_ONLY; break;
    case 2: transportSel = TransportSelection::RAILWAY_ONLY; break;
    case 3: transportSel = TransportSelection::AIR_ONLY; break;
    case 4: transportSel = TransportSelection::ROAD_RAILWAY; break;
    case 5: transportSel = TransportSelection::ROAD_AIR; break;
    case 6: transportSel = TransportSelection::RAILWAY_AIR; break;
    case 7: transportSel = TransportSelection::ALL; break;
    default:
        cout << "无效选择！" << endl;
        return;
    }

    stack<PathNode> path;
    int total;
    bool success = dijkstra(graph, startCity, endCity, target, transportSel, total, path);

    cout << "\n================================================" << endl;
    if (success) {
        cout << "规划目标：" << targetTypeToString(target) << endl;
        cout << "交通方式：" << transportSelectionToString(transportSel) << endl;
        cout << "起点：" << startCity << " -> 终点：" << endCity << endl;
        cout << "总" << (target == TargetType::COST ? "费用" : (target == TargetType::TIME ? "时间" : "距离")) << "："
            << total << targetUnitToString(target) << endl;
        cout << "路径详情：" << endl;

        cout << startCity;
        while (!path.empty()) {
            PathNode node = path.top();
            path.pop();
            cout << " -> " << transportModeToString(node.mode) << " -> " << findCityName(graph, node.cityNo);
        }
        cout << endl;
    }
    else {
        if (findCityNo(graph, startCity) == -1 || findCityNo(graph, endCity) == -1) {
            cout << "起始或目标城市不存在！" << endl;
        }
        else {
            cout << "在" << startCity << " 和 " << endCity << " 之间，所选交通方式无可达路径！" << endl;
        }
    }
    cout << "================================================" << endl;
}

// 连通性检查功能
void connectivityCheck(GraphMatrix* graph) {
    string startCity, endCity;
    cout << "\n请输入起始城市：";
    cin >> startCity;
    cout << "请输入目标城市：";
    cin >> endCity;

    int transportChoice;
    cout << "\n请选择交通方式：" << endl;
    cout << "1. 仅公路" << endl;
    cout << "2. 仅铁路" << endl;
    cout << "3. 仅航空" << endl;
    cout << "4. 公路+铁路" << endl;
    cout << "5. 公路+航空" << endl;
    cout << "6. 铁路+航空" << endl;
    cout << "7. 所有交通方式" << endl;
    cout << "请选择（1-7）：";
    cin >> transportChoice;

    TransportSelection transportSel;
    switch (transportChoice) {
    case 1: transportSel = TransportSelection::ROAD_ONLY; break;
    case 2: transportSel = TransportSelection::RAILWAY_ONLY; break;
    case 3: transportSel = TransportSelection::AIR_ONLY; break;
    case 4: transportSel = TransportSelection::ROAD_RAILWAY; break;
    case 5: transportSel = TransportSelection::ROAD_AIR; break;
    case 6: transportSel = TransportSelection::RAILWAY_AIR; break;
    case 7: transportSel = TransportSelection::ALL; break;
    default:
        cout << "无效选择！" << endl;
        return;
    }

    bool connected = isConnected(graph, startCity, endCity, transportSel);

    cout << "\n================================================" << endl;
    if (connected) {
        cout << "是的！ " << startCity << " 和 " << endCity << " 之间通过所选交通方式可达" << endl;
    }
    else {
        cout << "抱歉， " << startCity << " 和 " << endCity << " 之间通过所选交通方式不可达" << endl;
    }
    cout << "================================================" << endl;
}

// 添加交通连接功能
void addEdgeInteractive(GraphMatrix* graph) {
    string startCity, endCity;
    int modeChoice, cost, time, distance;

    cout << "\n请输入起始城市：";
    cin >> startCity;
    cout << "请输入目标城市：";
    cin >> endCity;

    // 检查城市是否存在，不存在则添加
    if (findCityNo(graph, startCity) == -1) {
        addCity(graph, startCity);
        cout << "已自动添加新城市：" << startCity << endl;
    }
    if (findCityNo(graph, endCity) == -1) {
        addCity(graph, endCity);
        cout << "已自动添加新城市：" << endCity << endl;
    }
    // 重新初始化矩阵（处理新添加的城市）
    initGraphMatrices(graph);

    cout << "\n请选择交通方式：" << endl;
    cout << "1. 公路" << endl;
    cout << "2. 铁路" << endl;
    cout << "3. 航空" << endl;
    cout << "请选择（1-3）：";
    cin >> modeChoice;

    TransportMode mode;
    switch (modeChoice) {
    case 1: mode = TransportMode::ROAD; break;
    case 2: mode = TransportMode::RAILWAY; break;
    case 3: mode = TransportMode::AIR; break;
    default:
        cout << "无效选择！" << endl;
        return;
    }

    cout << "请输入费用：";
    cin >> cost;
    cout << "请输入时间（分钟）：";
    cin >> time;
    cout << "请输入距离（公里）：";
    cin >> distance;

    addEdge(graph, startCity, endCity, mode, cost, time, distance);
    cout << "添加成功！" << endl;
}

// 删除交通连接功能
void removeEdgeInteractive(GraphMatrix* graph) {
    string startCity, endCity;
    int modeChoice;

    cout << "\n请输入起始城市：";
    cin >> startCity;
    cout << "请输入目标城市：";
    cin >> endCity;

    cout << "\n请选择交通方式：" << endl;
    cout << "1. 公路" << endl;
    cout << "2. 铁路" << endl;
    cout << "3. 航空" << endl;
    cout << "请选择（1-3）：";
    cin >> modeChoice;

    TransportMode mode;
    switch (modeChoice) {
    case 1: mode = TransportMode::ROAD; break;
    case 2: mode = TransportMode::RAILWAY; break;
    case 3: mode = TransportMode::AIR; break;
    default:
        cout << "无效选择！" << endl;
        return;
    }

    removeEdge(graph, startCity, endCity, mode);
}

// 显示所有城市
void showAllCities(GraphMatrix* graph) {
    cout << "\n===== 系统支持的城市列表（共" << graph->size << "个）=====" << endl;
    int count = 0;
    for (const auto& city : graph->cities) {  // 遍历城市向量
        cout << city.name << "  ";
        if (++count % 5 == 0) cout << endl;
    }
    cout << "\n===================================================" << endl;
}