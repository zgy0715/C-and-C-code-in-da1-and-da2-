#include <iostream>
#include <vector>
#include <unordered_map>
#include <stack>
#include <queue>
#include <climits>
#include <string>
#include <algorithm>

using namespace std;

// 交通方式枚举
enum class TransportMode {
    ROAD,    // 公路
    RAILWAY, // 铁路
    AIR      // 航空
};

// 边的属性结构体
struct Edge {
    bool exists;    // 边是否存在
    int cost;       // 费用（位：元）
    int time;       // 时间（单位：分钟）
    int distance;   // 距离（单位：公里）
};

// 前驱信息结构体：记录最短路径中每个节点的前驱节点和到达该节点的交通方式
// 用于回溯完整路径（如：节点A通过铁路到达节点B，则B的前驱是A，交通方式是铁路）
struct PreInfo {
    int preVex;               // 前驱节点的城市编号
    TransportMode transportMode; // 到达当前节点使用的交通方式
};

// 路径节点结构体：栈中存储的路径单元，用于最终输出路径详情
struct PathNode {
    int cityNo;               // 城市编号（用于映射回城市名）
    TransportMode mode;       // 到达该城市的交通方式
};

// 规划目标枚举类型：定义三种路径规划的优化目标
enum class TargetType {
    COST,     // 费用最少
    TIME,     // 时间最短
    DISTANCE  // 距离最短
};

// 交通方式选择枚举类型：定义用户可选择的交通方式组合（7种常见组合）
// 枚举值采用整数编码，便于用户输入选择（1-7对应不同组合）
enum class TransportSelection {
    ROAD_ONLY = 1,      // 仅公路
    RAILWAY_ONLY = 2,   // 仅铁路  
    AIR_ONLY = 3,       // 仅航空
    ROAD_RAILWAY = 4,   // 公路+铁路
    ROAD_AIR = 5,       // 公路+航空
    RAILWAY_AIR = 6,    // 铁路+航空
    ALL = 7            // 所有方式（公路+铁路+航空）
};

// 图的邻接矩阵结构体：核心数据结构，存储整个交通网络的拓扑信息
typedef struct GRAPHMATRIX_STRU {
    int size;                                  // 城市总数（图的节点数）
    unordered_map<string, int> citytoNo;       // 城市名→编号的映射（哈希表，快速查询城市编号）
    unordered_map<int, string> notoCity;       // 编号→城市名的映射（用于路径输出时转换编号为名称）
    Edge** graphRoad;                          // 公路边的邻接矩阵（二维数组，graphRoad[i][j]表示i到j的公路边）
    Edge** graphRailway;                       // 铁路边的邻接矩阵
    Edge** graphAir;                           // 航空边的邻接矩阵
} GraphMatrix;

/**
 * @brief 交通方式枚举值转换为字符串（用于输出展示）
 * @param mode 交通方式枚举值
 * @return 对应的字符串（如：ROAD→"公路"）
 */
string transportModeToString(TransportMode mode) {
    switch (mode) {
    case TransportMode::ROAD: return "公路";
    case TransportMode::RAILWAY: return "铁路";
    case TransportMode::AIR: return "航空";
    default: return "未知"; // 异常情况兜底
    }
}

/**
 * @brief 规划目标枚举值转换为字符串（用于输出展示）
 * @param target 规划目标枚举值
 * @return 对应的字符串（如：COST→"费用最少"）
 */
string targetTypeToString(TargetType target) {
    switch (target) {
    case TargetType::COST: return "费用最少";
    case TargetType::TIME: return "时间最短";
    case TargetType::DISTANCE: return "距离最短";
    default: return "未知";
    }
}

/**
 * @brief 规划目标对应的单位转换为字符串（用于输出展示）
 * @param target 规划目标枚举值
 * @return 对应的单位字符串（如：COST→"元"）
 */
string targetUnitToString(TargetType target) {
    switch (target) {
    case TargetType::COST: return "元";
    case TargetType::TIME: return "分钟";
    case TargetType::DISTANCE: return "公里";
    default: return "";
    }
}

/**
 * @brief 交通方式选择枚举值转换为字符串（用于输出展示）
 * @param selection 交通方式选择枚举值
 * @return 对应的字符串（如：ROAD_ONLY→"仅公路"）
 */
string transportSelectionToString(TransportSelection selection) {
    switch (selection) {
    case TransportSelection::ROAD_ONLY: return "仅公路";
    case TransportSelection::RAILWAY_ONLY: return "仅铁路";
    case TransportSelection::AIR_ONLY: return "仅航空";
    case TransportSelection::ROAD_RAILWAY: return "公路+铁路";
    case TransportSelection::ROAD_AIR: return "公路+航空";
    case TransportSelection::RAILWAY_AIR: return "铁路+航空";
    case TransportSelection::ALL: return "所有交通方式";
    default: return "未知";
    }
}

/**
 * @brief 根据规划目标获取边的对应权值（核心工具函数，适配多目标规划）
 * @param edge 边的属性结构体
 * @param target 规划目标（费用/时间/距离）
 * @return 边在该规划目标下的权值（如：target=COST则返回edge.cost）
 */
int getEdgeValue(const Edge& edge, TargetType target) {
    switch (target) {
    case TargetType::COST: return edge.cost;
    case TargetType::TIME: return edge.time;
    case TargetType::DISTANCE: return edge.distance;
    default: return 0;
    }
}

/**
 * @brief 检查某交通方式是否在用户选择的范围内（核心工具函数，适配交通方式过滤）
 * @param mode 待检查的交通方式
 * @param selection 用户选择的交通方式组合
 * @return true=允许使用该方式，false=不允许
 */
bool isTransportModeAllowed(TransportMode mode, TransportSelection selection) {
    switch (selection) {
    case TransportSelection::ROAD_ONLY:
        return mode == TransportMode::ROAD;
    case TransportSelection::RAILWAY_ONLY:
        return mode == TransportMode::RAILWAY;
    case TransportSelection::AIR_ONLY:
        return mode == TransportMode::AIR;
    case TransportSelection::ROAD_RAILWAY:
        return mode == TransportMode::ROAD || mode == TransportMode::RAILWAY;
    case TransportSelection::ROAD_AIR:
        return mode == TransportMode::ROAD || mode == TransportMode::AIR;
    case TransportSelection::RAILWAY_AIR:
        return mode == TransportMode::RAILWAY || mode == TransportMode::AIR;
    case TransportSelection::ALL:
        return true; // 所有方式都允许
    default:
        return false;
    }
}

/**
 * @brief 创建空图（初始化图的核心结构体，分配内存）
 * @return 指向GraphMatrix的指针（空图，无城市和边）
 */
GraphMatrix* createGraph() {
    GraphMatrix* graph = new GraphMatrix; // 分配图结构体内存
    graph->size = 0;                      // 初始城市数为0
    graph->graphRoad = nullptr;           // 公路矩阵初始化为空
    graph->graphRailway = nullptr;        // 铁路矩阵初始化为空
    graph->graphAir = nullptr;            // 航空矩阵初始化为空
    return graph;
}

/**
 * @brief 向图中添加城市（核心操作：更新城市映射表）
 * @param graph 指向图的指针
 * @param cityName 待添加的城市名
 */
void addCity(GraphMatrix* graph, const string& cityName) {
    // 参数合法性检查
    if (!graph || cityName.empty()) {
        cout << "参数无效！" << endl;
        return;
    }
    // 检查城市是否已存在（避免重复添加）
    if (graph->citytoNo.count(cityName)) {
        cout << "城市 " << cityName << " 已存在！" << endl;
        return;
    }
    // 分配新城市编号（按添加顺序递增）
    int no = graph->size++;
    // 更新城市名→编号、编号→城市名的映射
    graph->citytoNo[cityName] = no;
    graph->notoCity[no] = cityName;
    cout << "城市 " << cityName << " 添加成功！" << endl;
}

/**
 * @brief 初始化图的邻接矩阵（添加完所有城市后调用，分配二维数组内存）
 * @param graph 指向图的指针
 */
void initGraphMatrices(GraphMatrix* graph) {
    // 空图或无城市时直接返回
    if (!graph || graph->size == 0) return;
    int n = graph->size; // 城市总数

    // 1. 初始化公路邻接矩阵
    graph->graphRoad = new Edge * [n]; // 分配行内存（n行）
    for (int i = 0; i < n; ++i) {
        graph->graphRoad[i] = new Edge[n]; // 分配列内存（n列）
        // 初始化每个边为“不存在”状态（权值为0）
        for (int j = 0; j < n; ++j) {
            graph->graphRoad[i][j] = { false, 0, 0, 0 };
        }
    }

    // 2. 初始化铁路邻接矩阵（逻辑同公路）
    graph->graphRailway = new Edge * [n];
    for (int i = 0; i < n; ++i) {
        graph->graphRailway[i] = new Edge[n];
        for (int j = 0; j < n; ++j) {
            graph->graphRailway[i][j] = { false, 0, 0, 0 };
        }
    }

    // 3. 初始化航空邻接矩阵（逻辑同公路）
    graph->graphAir = new Edge * [n];
    for (int i = 0; i < n; ++i) {
        graph->graphAir[i] = new Edge[n];
        for (int j = 0; j < n; ++j) {
            graph->graphAir[i][j] = { false, 0, 0, 0 };
        }
    }
}

/**
 * @brief 向图中添加有向边（核心操作：添加一条交通线路）
 * @param graph 指向图的指针
 * @param startCity 起点城市名
 * @param endCity 终点城市名
 * @param mode 交通方式（公路/铁路/航空）
 * @param cost 费用（元）
 * @param time 时间（分钟）
 * @param distance 距离（公里）
 */
void addEdge(GraphMatrix* graph, const string& startCity, const string& endCity,
    TransportMode mode, int cost, int time, int distance) {
    if (!graph) return; // 空图检查
    // 查询起点、终点的编号（检查是否存在）
    auto itStart = graph->citytoNo.find(startCity);
    auto itEnd = graph->citytoNo.find(endCity);
    if (itStart == graph->citytoNo.end() || itEnd == graph->citytoNo.end()) {
        cout << "起点或终点城市不存在！" << endl;
        return;
    }

    int u = itStart->second; // 起点编号
    int v = itEnd->second;   // 终点编号
    Edge edge = { true, cost, time, distance }; // 构造有效边

    // 根据交通方式更新对应邻接矩阵
    switch (mode) {
    case TransportMode::ROAD:
        graph->graphRoad[u][v] = edge;
        cout << "成功添加公路边：" << startCity << " → " << endCity << endl;
        break;
    case TransportMode::RAILWAY:
        graph->graphRailway[u][v] = edge;
        cout << "成功添加铁路边：" << startCity << " → " << endCity << endl;
        break;
    case TransportMode::AIR:
        graph->graphAir[u][v] = edge;
        cout << "成功添加航空边：" << startCity << " → " << endCity << endl;
        break;
    default: cout << "无效的交通方式！" << endl;
    }
}

/**
 * @brief 从图中删除有向边（核心操作：删除一条交通线路）
 * @param graph 指向图的指针
 * @param startCity 起点城市名
 * @param endCity 终点城市名
 * @param mode 交通方式（公路/铁路/航空）
 */
void removeEdge(GraphMatrix* graph, const string& startCity, const string& endCity, TransportMode mode) {
    if (!graph) return; // 空图检查
    // 查询起点、终点的编号（检查是否存在）
    auto itStart = graph->citytoNo.find(startCity);
    auto itEnd = graph->citytoNo.find(endCity);
    if (itStart == graph->citytoNo.end() || itEnd == graph->citytoNo.end()) {
        cout << "起点或终点城市不存在！" << endl;
        return;
    }

    int u = itStart->second; // 起点编号
    int v = itEnd->second;   // 终点编号
    Edge emptyEdge = { false, 0, 0, 0 }; // 构造“不存在”的空边

    // 根据交通方式清空对应邻接矩阵的边
    switch (mode) {
    case TransportMode::ROAD:
        graph->graphRoad[u][v] = emptyEdge;
        cout << "成功删除公路边：" << startCity << " → " << endCity << endl;
        break;
    case TransportMode::RAILWAY:
        graph->graphRailway[u][v] = emptyEdge;
        cout << "成功删除铁路边：" << startCity << " → " << endCity << endl;
        break;
    case TransportMode::AIR:
        graph->graphAir[u][v] = emptyEdge;
        cout << "成功删除航空边：" << startCity << " → " << endCity << endl;
        break;
    default: cout << "无效的交通方式！" << endl;
    }
}

/**
 * @brief 销毁图（核心操作：释放所有动态分配的内存，避免内存泄漏）
 * @param graph 指向图的指针
 */
void destroyGraph(GraphMatrix* graph) {
    if (!graph) return; // 空图直接返回
    int n = graph->size; // 城市总数

    // 1. 释放公路邻接矩阵内存（先释放列，再释放行）
    if (graph->graphRoad) {
        for (int i = 0; i < n; ++i) delete[] graph->graphRoad[i];
        delete[] graph->graphRoad;
    }

    // 2. 释放铁路邻接矩阵内存（逻辑同公路）
    if (graph->graphRailway) {
        for (int i = 0; i < n; ++i) delete[] graph->graphRailway[i];
        delete[] graph->graphRailway;
    }

    // 3. 释放航空邻接矩阵内存（逻辑同公路）
    if (graph->graphAir) {
        for (int i = 0; i < n; ++i) delete[] graph->graphAir[i];
        delete[] graph->graphAir;
    }

    // 4. 释放图结构体本身的内存
    delete graph;
}

/**
 * @brief Dijkstra算法求解最短路径（核心算法：支持多目标、多交通方式过滤）
 * @param graph 指向图的指针
 * @param startCity 起点城市名
 * @param endCity 终点城市名
 * @param target 规划目标（费用/时间/距离）
 * @param transportSel 用户选择的交通方式组合
 * @param total 输出参数：最短路径的总权值（费用/时间/距离）
 * @param path 输出参数：栈存储的路径节点（用于逆序输出路径）
 * @return true=找到最短路径，false=无可达路径
 */
bool dijkstra(GraphMatrix* graph, const string& startCity, const string& endCity,
    TargetType target, TransportSelection transportSel, int& total, stack<PathNode>& path) {
    if (!graph) return false; // 空图检查

    // 步骤1：检查起点、终点是否存在
    auto itStart = graph->citytoNo.find(startCity);
    auto itEnd = graph->citytoNo.find(endCity);
    if (itStart == graph->citytoNo.end() || itEnd == graph->citytoNo.end()) {
        return false;
    }

    int u0 = itStart->second; // 起点编号
    int v0 = itEnd->second;   // 终点编号
    int n = graph->size;      // 城市总数

    // 特殊情况：起点和终点相同，总权值为0
    if (u0 == v0) {
        total = 0;
        return true;
    }

    // 步骤2：初始化Dijkstra算法的辅助数组
    vector<int> dist(n, INT_MAX / 2);  // 距离数组：存储起点到各节点的当前最短权值
    // 初始化为INT_MAX/2（避免INT_MAX+权值溢出）
    vector<bool> visited(n, false);    // 访问标记数组：标记节点是否已确定最短路径
    vector<PreInfo> preInfo(n, { -1, TransportMode::ROAD }); // 前驱信息数组：初始化为-1（无前置）

    // 步骤3：初始化起点的直接可达节点
    dist[u0] = 0; // 起点到自身的权值为0
    for (int v = 0; v < n; ++v) {
        if (v == u0) continue; // 跳过自身

        // 3.1 检查公路是否允许，且边存在
        if (isTransportModeAllowed(TransportMode::ROAD, transportSel) &&
            graph->graphRoad[u0][v].exists) {
            int val = getEdgeValue(graph->graphRoad[u0][v], target);
            if (val < dist[v]) { // 更新更短的权值
                dist[v] = val;
                preInfo[v] = { u0, TransportMode::ROAD }; // 记录前驱和交通方式
            }
        }
        // 3.2 检查铁路是否允许，且边存在
        if (isTransportModeAllowed(TransportMode::RAILWAY, transportSel) &&
            graph->graphRailway[u0][v].exists) {
            int val = getEdgeValue(graph->graphRailway[u0][v], target);
            if (val < dist[v]) {
                dist[v] = val;
                preInfo[v] = { u0, TransportMode::RAILWAY };
            }
        }
        // 3.3 检查航空是否允许，且边存在
        if (isTransportModeAllowed(TransportMode::AIR, transportSel) &&
            graph->graphAir[u0][v].exists) {
            int val = getEdgeValue(graph->graphAir[u0][v], target);
            if (val < dist[v]) {
                dist[v] = val;
                preInfo[v] = { u0, TransportMode::AIR };
            }
        }
    }

    visited[u0] = true; // 标记起点为已访问（最短路径已确定）

    // 步骤4：Dijkstra主循环（遍历n-1个节点）
    for (int i = 1; i < n; ++i) {
        // 4.1 找到未访问的权值最小节点u（贪心选择）
        int minDist = INT_MAX / 2;
        int u = -1;
        for (int j = 0; j < n; ++j) {
            if (!visited[j] && dist[j] < minDist) {
                minDist = dist[j];
                u = j;
            }
        }

        if (u == -1) break; // 无可达节点，提前终止
        visited[u] = true;  // 标记u为已访问
        if (u == v0) break; // 已找到终点，提前终止（优化）

        // 4.2 更新所有未访问节点的权值（松弛操作）
        for (int v = 0; v < n; ++v) {
            if (!visited[v]) {
                // 检查公路：允许且边存在
                if (isTransportModeAllowed(TransportMode::ROAD, transportSel) &&
                    graph->graphRoad[u][v].exists) {
                    int val = getEdgeValue(graph->graphRoad[u][v], target);
                    if (dist[u] + val < dist[v]) { // 松弛：u→v的路径更短
                        dist[v] = dist[u] + val;
                        preInfo[v] = { u, TransportMode::ROAD };
                    }
                }
                // 检查铁路：允许且边存在
                if (isTransportModeAllowed(TransportMode::RAILWAY, transportSel) &&
                    graph->graphRailway[u][v].exists) {
                    int val = getEdgeValue(graph->graphRailway[u][v], target);
                    if (dist[u] + val < dist[v]) {
                        dist[v] = dist[u] + val;
                        preInfo[v] = { u, TransportMode::RAILWAY };
                    }
                }
                // 检查航空：允许且边存在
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

    // 步骤5：检查终点是否可达
    if (dist[v0] == INT_MAX / 2) {
        return false;
    }

    // 步骤6：回溯路径（从终点到起点，存入栈中）
    total = dist[v0]; // 总权值赋值
    int current = v0; // 从终点开始回溯
    while (current != u0) {
        PreInfo pi = preInfo[current];
        if (pi.preVex == -1) return false; // 路径异常（前驱无效）
        path.push({ current, pi.transportMode }); // 入栈
        current = pi.preVex; // 移动到前驱节点
    }

    return true; // 路径求解成功
}

/**
 * @brief BFS算法检查两个城市是否连通（支持交通方式过滤）
 * @param graph 指向图的指针
 * @param startCity 起点城市名
 * @param endCity 终点城市名
 * @param transportSel 用户选择的交通方式组合
 * @return true=连通，false=不连通
 */
bool isConnected(GraphMatrix* graph, const string& startCity, const string& endCity,
    TransportSelection transportSel) {
    if (!graph) return false; // 空图检查

    // 步骤1：检查起点、终点是否存在
    auto itStart = graph->citytoNo.find(startCity);
    auto itEnd = graph->citytoNo.find(endCity);
    if (itStart == graph->citytoNo.end() || itEnd == graph->citytoNo.end()) {
        return false;
    }

    int start = itStart->second; // 起点编号
    int end = itEnd->second;     // 终点编号
    int n = graph->size;         // 城市总数

    // 特殊情况：起点和终点相同，直接连通
    if (start == end) return true;

    // 步骤2：初始化BFS辅助数据结构
    vector<bool> visited(n, false); // 访问标记数组
    queue<int> q;                   // BFS队列（存储待遍历的节点）

    visited[start] = true; // 标记起点为已访问
    q.push(start);         // 起点入队

    // 步骤3：BFS主循环
    while (!q.empty()) {
        int u = q.front(); // 取出队首节点
        q.pop();

        // 遍历所有可能的下一跳节点v
        for (int v = 0; v < n; ++v) {
            if (!visited[v]) { // 仅处理未访问的节点
                bool canReach = false; // 标记u→v是否可达

                // 检查公路：允许且边存在
                if (isTransportModeAllowed(TransportMode::ROAD, transportSel) &&
                    graph->graphRoad[u][v].exists) {
                    canReach = true;
                }
                // 检查铁路：允许且边存在
                if (isTransportModeAllowed(TransportMode::RAILWAY, transportSel) &&
                    graph->graphRailway[u][v].exists) {
                    canReach = true;
                }
                // 检查航空：允许且边存在
                if (isTransportModeAllowed(TransportMode::AIR, transportSel) &&
                    graph->graphAir[u][v].exists) {
                    canReach = true;
                }

                // 若可达，则标记并入队
                if (canReach) {
                    if (v == end) return true; // 找到终点，直接返回连通
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }

    return false; // 遍历完所有节点仍未找到终点，不连通
}

/**
 * @brief 初始化测试数据（20个城市+60条边，覆盖全国主要区域）
 * @param graph 指向图的指针
 */
void initTestData(GraphMatrix* graph) {
    // 步骤1：定义20个测试城市（覆盖京津冀、长三角、珠三角、中西部、东北等区域）
    vector<string> cities = {
        "北京", "上海", "广州", "深圳", "杭州",
        "南京", "成都", "重庆", "武汉", "西安",
        "天津", "苏州", "郑州", "长沙", "青岛",
        "宁波", "无锡", "厦门", "沈阳", "长春"
    };

    // 步骤2：添加所有城市到图中
    for (const auto& city : cities) {
        addCity(graph, city);
    }

    // 步骤3：初始化邻接矩阵（分配二维数组内存）
    initGraphMatrices(graph);

    // 步骤4：添加测试边（60条，涵盖三种交通方式，模拟真实交通网络）
    // 京津冀地区（8条）
    addEdge(graph, "北京", "天津", TransportMode::ROAD, 100, 60, 137);
    addEdge(graph, "北京", "天津", TransportMode::RAILWAY, 54, 30, 137);
    addEdge(graph, "北京", "郑州", TransportMode::ROAD, 600, 720, 700);
    addEdge(graph, "北京", "郑州", TransportMode::RAILWAY, 300, 300, 700);
    addEdge(graph, "北京", "郑州", TransportMode::AIR, 900, 120, 700);
    addEdge(graph, "天津", "青岛", TransportMode::ROAD, 600, 720, 600);
    addEdge(graph, "天津", "青岛", TransportMode::RAILWAY, 300, 360, 600);
    addEdge(graph, "天津", "青岛", TransportMode::AIR, 900, 120, 600);

    // 长三角地区（12条）
    addEdge(graph, "上海", "杭州", TransportMode::ROAD, 300, 180, 176);
    addEdge(graph, "上海", "杭州", TransportMode::RAILWAY, 131, 60, 176);
    addEdge(graph, "上海", "杭州", TransportMode::AIR, 600, 90, 176);
    addEdge(graph, "上海", "南京", TransportMode::ROAD, 400, 300, 301);
    addEdge(graph, "上海", "南京", TransportMode::RAILWAY, 168, 90, 301);
    addEdge(graph, "上海", "南京", TransportMode::AIR, 800, 100, 301);
    addEdge(graph, "杭州", "南京", TransportMode::ROAD, 350, 270, 279);
    addEdge(graph, "杭州", "南京", TransportMode::RAILWAY, 139, 75, 279);
    addEdge(graph, "苏州", "宁波", TransportMode::ROAD, 300, 240, 250);
    addEdge(graph, "苏州", "宁波", TransportMode::RAILWAY, 150, 80, 250);
    addEdge(graph, "无锡", "上海", TransportMode::ROAD, 200, 120, 120);
    addEdge(graph, "无锡", "上海", TransportMode::RAILWAY, 80, 40, 120);

    // 珠三角地区（8条）
    addEdge(graph, "广州", "深圳", TransportMode::ROAD, 150, 90, 147);
    addEdge(graph, "广州", "深圳", TransportMode::RAILWAY, 79, 30, 147);
    addEdge(graph, "广州", "深圳", TransportMode::AIR, 500, 60, 147);
    addEdge(graph, "广州", "厦门", TransportMode::ROAD, 1200, 1320, 980);
    addEdge(graph, "广州", "厦门", TransportMode::RAILWAY, 580, 660, 980);
    addEdge(graph, "广州", "厦门", TransportMode::AIR, 1600, 190, 980);
    addEdge(graph, "深圳", "厦门", TransportMode::ROAD, 800, 840, 600);
    addEdge(graph, "深圳", "厦门", TransportMode::RAILWAY, 350, 420, 600);
    addEdge(graph, "深圳", "厦门", TransportMode::AIR, 1200, 150, 600);

    // 中西部地区（15条）
    addEdge(graph, "成都", "重庆", TransportMode::ROAD, 200, 150, 308);
    addEdge(graph, "成都", "重庆", TransportMode::RAILWAY, 154, 60, 308);
    addEdge(graph, "成都", "重庆", TransportMode::AIR, 400, 80, 308);
    addEdge(graph, "成都", "武汉", TransportMode::ROAD, 1000, 1080, 1200);
    addEdge(graph, "成都", "武汉", TransportMode::RAILWAY, 500, 600, 1200);
    addEdge(graph, "成都", "武汉", TransportMode::AIR, 1300, 160, 1200);
    addEdge(graph, "重庆", "武汉", TransportMode::ROAD, 900, 960, 1000);
    addEdge(graph, "重庆", "武汉", TransportMode::RAILWAY, 450, 540, 1000);
    addEdge(graph, "重庆", "武汉", TransportMode::AIR, 1200, 150, 1000);
    addEdge(graph, "武汉", "长沙", TransportMode::ROAD, 350, 240, 340);
    addEdge(graph, "武汉", "长沙", TransportMode::RAILWAY, 164, 90, 340);
    addEdge(graph, "武汉", "长沙", TransportMode::AIR, 700, 100, 340);
    addEdge(graph, "郑州", "武汉", TransportMode::ROAD, 400, 360, 500);
    addEdge(graph, "郑州", "武汉", TransportMode::RAILWAY, 200, 180, 500);
    addEdge(graph, "郑州", "武汉", TransportMode::AIR, 700, 100, 500);
    addEdge(graph, "西安", "成都", TransportMode::ROAD, 800, 960, 950);
    addEdge(graph, "西安", "成都", TransportMode::RAILWAY, 400, 540, 950);
    addEdge(graph, "西安", "成都", TransportMode::AIR, 1100, 150, 950);

    // 南北干线（12条）
    addEdge(graph, "北京", "上海", TransportMode::ROAD, 800, 840, 1318);
    addEdge(graph, "北京", "上海", TransportMode::RAILWAY, 553, 360, 1318);
    addEdge(graph, "北京", "上海", TransportMode::AIR, 1200, 120, 1318);
    addEdge(graph, "北京", "广州", TransportMode::ROAD, 1500, 1440, 2110);
    addEdge(graph, "北京", "广州", TransportMode::RAILWAY, 862, 720, 2110);
    addEdge(graph, "北京", "广州", TransportMode::AIR, 1800, 180, 2110);
    addEdge(graph, "北京", "西安", TransportMode::ROAD, 900, 960, 1100);
    addEdge(graph, "北京", "西安", TransportMode::RAILWAY, 490, 420, 1100);
    addEdge(graph, "北京", "西安", TransportMode::AIR, 1000, 140, 1100);
    addEdge(graph, "广州", "武汉", TransportMode::ROAD, 1200, 1200, 1069);
    addEdge(graph, "广州", "武汉", TransportMode::RAILWAY, 463, 480, 1069);
    addEdge(graph, "广州", "武汉", TransportMode::AIR, 1500, 170, 1069);
    addEdge(graph, "长沙", "深圳", TransportMode::ROAD, 800, 840, 800);
    addEdge(graph, "长沙", "深圳", TransportMode::RAILWAY, 400, 420, 800);
    addEdge(graph, "长沙", "深圳", TransportMode::AIR, 1000, 140, 800);

    // 东北地区（9条）
    addEdge(graph, "沈阳", "长春", TransportMode::ROAD, 300, 240, 300);
    addEdge(graph, "沈阳", "长春", TransportMode::RAILWAY, 150, 90, 300);
    addEdge(graph, "沈阳", "长春", TransportMode::AIR, 600, 80, 300);
    addEdge(graph, "青岛", "沈阳", TransportMode::ROAD, 1200, 1200, 1300);
    addEdge(graph, "青岛", "沈阳", TransportMode::RAILWAY, 600, 720, 1300);
    addEdge(graph, "青岛", "沈阳", TransportMode::AIR, 1500, 180, 1300);
    addEdge(graph, "北京", "沈阳", TransportMode::ROAD, 900, 1080, 850);
    addEdge(graph, "北京", "沈阳", TransportMode::RAILWAY, 400, 480, 850);
    addEdge(graph, "北京", "沈阳", TransportMode::AIR, 1100, 160, 850);

    // 东南沿海（6条）
    addEdge(graph, "无锡", "厦门", TransportMode::ROAD, 1500, 1440, 1200);
    addEdge(graph, "无锡", "厦门", TransportMode::RAILWAY, 700, 840, 1200);
    addEdge(graph, "无锡", "厦门", TransportMode::AIR, 1800, 200, 1200);
    addEdge(graph, "杭州", "厦门", TransportMode::ROAD, 1000, 1080, 900);
    addEdge(graph, "杭州", "厦门", TransportMode::RAILWAY, 500, 540, 900);
    addEdge(graph, "杭州", "厦门", TransportMode::AIR, 1400, 160, 900);
}

/**
 * @brief 显示系统支持的所有城市（用于用户参考）
 * @param graph 指向图的指针
 */
void showAllCities(GraphMatrix* graph) {
    cout << "\n===== 系统支持的城市列表（共" << graph->size << "个）=====" << endl;
    int count = 0;
    // 遍历编号→城市名的映射，按编号顺序输出
    for (const auto& pair : graph->notoCity) {
        cout << pair.second << "  ";
        if (++count % 5 == 0) cout << endl; // 每5个城市换行，提升可读性
    }
    cout << "\n===================================================" << endl;
}

/**
 * @brief 路径规划交互功能（用户输入参数，调用Dijkstra算法，输出结果）
 * @param graph 指向图的指针
 */
void pathPlanning(GraphMatrix* graph) {
    string startCity, endCity;
    // 输入起点、终点
    cout << "\n请输入起点城市：";
    cin >> startCity;
    cout << "请输入终点城市：";
    cin >> endCity;

    // 选择规划目标
    int targetChoice;
    cout << "\n请选择规划目标：" << endl;
    cout << "1. 费用最少" << endl;
    cout << "2. 时间最短" << endl;
    cout << "3. 距离最短" << endl;
    cout << "请输入选项（1-3）：";
    cin >> targetChoice;

    TargetType target;
    switch (targetChoice) {
    case 1: target = TargetType::COST; break;
    case 2: target = TargetType::TIME; break;
    case 3: target = TargetType::DISTANCE; break;
    default:
        cout << "无效选项！" << endl;
        return;
    }

    // 选择交通方式组合
    int transportChoice;
    cout << "\n请选择交通方式：" << endl;
    cout << "1. 仅公路" << endl;
    cout << "2. 仅铁路" << endl;
    cout << "3. 仅航空" << endl;
    cout << "4. 公路+铁路" << endl;
    cout << "5. 公路+航空" << endl;
    cout << "6. 铁路+航空" << endl;
    cout << "7. 所有交通方式" << endl;
    cout << "请输入选项（1-7）：";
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
        cout << "无效选项！" << endl;
        return;
    }

    // 调用Dijkstra算法求解路径
    stack<PathNode> path;
    int total;
    bool success = dijkstra(graph, startCity, endCity, target, transportSel, total, path);

    // 输出结果
    cout << "\n================================================" << endl;
    if (success) {
        // 输出规划信息
        cout << "规划目标：" << targetTypeToString(target) << endl;
        cout << "交通方式：" << transportSelectionToString(transportSel) << endl;
        cout << "起点：" << startCity << " -> 终点：" << endCity << endl;
        cout << "总" << (target == TargetType::COST ? "费用" : (target == TargetType::TIME ? "时间" : "距离")) << "："
            << total << targetUnitToString(target) << endl;
        cout << "路径详情：" << endl;

        // 输出路径（栈弹出，逆序输出）
        cout << startCity;
        while (!path.empty()) {
            PathNode node = path.top();
            path.pop();
            cout << " -> " << transportModeToString(node.mode) << " -> " << graph->notoCity[node.cityNo];
        }
        cout << endl;
    }
    else {
        // 失败原因分类提示
        if (graph->citytoNo.count(startCity) == 0 || graph->citytoNo.count(endCity) == 0) {
            cout << "错误：起点或终点城市不存在！" << endl;
        }
        else {
            cout << "抱歉，" << startCity << " 到 " << endCity << " 在选择的交通方式下暂无可达路径！" << endl;
        }
    }
    cout << "================================================" << endl;
}

/**
 * @brief 连通性检查交互功能（用户输入参数，调用BFS算法，输出结果）
 * @param graph 指向图的指针
 */
void connectivityCheck(GraphMatrix* graph) {
    string startCity, endCity;
    // 输入起点、终点
    cout << "\n请输入起点城市：";
    cin >> startCity;
    cout << "请输入终点城市：";
    cin >> endCity;

    // 选择交通方式组合
    int transportChoice;
    cout << "\n请选择交通方式：" << endl;
    cout << "1. 仅公路" << endl;
    cout << "2. 仅铁路" << endl;
    cout << "3. 仅航空" << endl;
    cout << "4. 公路+铁路" << endl;
    cout << "5. 公路+航空" << endl;
    cout << "6. 铁路+航空" << endl;
    cout << "7. 所有交通方式" << endl;
    cout << "请输入选项（1-7）：";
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
        cout << "无效选项！" << endl;
        return;
    }

    // 调用BFS检查连通性
    bool connected = isConnected(graph, startCity, endCity, transportSel);

    // 输出结果
    cout << "\n================================================" << endl;
    if (connected) {
        cout << "【√】 " << startCity << " 和 " << endCity << " 在选择的交通方式下是连通的" << endl;
    }
    else {
        cout << "【×】 " << startCity << " 和 " << endCity << " 在选择的交通方式下不连通" << endl;
    }
    cout << "================================================" << endl;
}

/**
 * @brief 添加交通连接交互功能（用户输入参数，调用addEdge函数）
 * @param graph 指向图的指针
 */
void addEdgeInteractive(GraphMatrix* graph) {
    string startCity, endCity;
    int modeChoice, cost, time, distance;

    // 输入起点、终点
    cout << "\n请输入起点城市：";
    cin >> startCity;
    cout << "请输入终点城市：";
    cin >> endCity;

    // 选择交通方式
    cout << "\n请选择交通方式：" << endl;
    cout << "1. 公路" << endl;
    cout << "2. 铁路" << endl;
    cout << "3. 航空" << endl;
    cout << "请输入选项（1-3）：";
    cin >> modeChoice;

    TransportMode mode;
    switch (modeChoice) {
    case 1: mode = TransportMode::ROAD; break;
    case 2: mode = TransportMode::RAILWAY; break;
    case 3: mode = TransportMode::AIR; break;
    default:
        cout << "无效选项！" << endl;
        return;
    }

    // 输入边的属性
    cout << "请输入费用：";
    cin >> cost;
    cout << "请输入时间（分钟）：";
    cin >> time;
    cout << "请输入距离（公里）：";
    cin >> distance;

    // 调用添加边函数
    addEdge(graph, startCity, endCity, mode, cost, time, distance);
}

/**
 * @brief 删除交通连接交互功能（用户输入参数，调用removeEdge函数）
 * @param graph 指向图的指针
 */
void removeEdgeInteractive(GraphMatrix* graph) {
    string startCity, endCity;
    int modeChoice;

    // 输入起点、终点
    cout << "\n请输入起点城市：";
    cin >> startCity;
    cout << "请输入终点城市：";
    cin >> endCity;

    // 选择交通方式
    cout << "\n请选择交通方式：" << endl;
    cout << "1. 公路" << endl;
    cout << "2. 铁路" << endl;
    cout << "3. 航空" << endl;
    cout << "请输入选项（1-3）：";
    cin >> modeChoice;

    TransportMode mode;
    switch (modeChoice) {
    case 1: mode = TransportMode::ROAD; break;
    case 2: mode = TransportMode::RAILWAY; break;
    case 3: mode = TransportMode::AIR; break;
    default:
        cout << "无效选项！" << endl;
        return;
    }

    // 调用删除边函数
    removeEdge(graph, startCity, endCity, mode);
}

/**
 * @brief 主函数（程序入口，交互式菜单逻辑）
 * @return 0=程序正常退出
 */
int main() {
    // 步骤1：创建图并初始化测试数据（20个城市+60条边）
    GraphMatrix* graph = createGraph();
    initTestData(graph);

    // 欢迎界面
    cout << "================================================" << endl;
    cout << "          城市间交通规划与导航系统              " << endl;
    cout << "================================================" << endl;

    // 步骤2：主菜单循环（直到用户选择退出）
    while (true) {
        // 显示菜单
        cout << "\n===== 主菜单 =====" << endl;
        cout << "1. 路径规划" << endl;
        cout << "2. 连通性检查" << endl;
        cout << "3. 添加交通连接" << endl;
        cout << "4. 删除交通连接" << endl;
        cout << "5. 显示城市列表" << endl;
        cout << "6. 退出系统" << endl;
        cout << "====================" << endl;
        cout << "请选择功能（1-6）：";

        // 输入菜单选择
        int choice;
        cin >> choice;

        // 菜单逻辑分支
        switch (choice) {
        case 1: // 路径规划
            pathPlanning(graph);
            break;
        case 2: // 连通性检查
            connectivityCheck(graph);
            break;
        case 3: // 添加交通连接
            addEdgeInteractive(graph);
            break;
        case 4: // 删除交通连接
            removeEdgeInteractive(graph);
            break;
        case 5: // 显示城市列表
            showAllCities(graph);
            break;
        case 6: // 退出系统
            cout << "感谢使用，再见！" << endl;
            destroyGraph(graph); // 释放所有内存
            return 0;
        default: // 无效选项
            cout << "无效选项，请重新选择！" << endl;
        }

        // 非退出选项：暂停让用户查看结果，清屏后返回菜单
        if (choice != 6) {
            cout << "\n按回车键继续...";
            cin.ignore();  // 忽略缓冲区的换行符
            cin.get();     // 等待用户按回车
            system("cls"); // Windows清屏（Linux/macOS替换为 "clear"）
        }
    }

    return 0;
}