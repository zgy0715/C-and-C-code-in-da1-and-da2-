#pragma once
#pragma once
#include <string>
#include <vector>
using namespace std;

// 城市结构体：存储城市名和编号
struct City {
    string name;  // 城市名称
    int no;       // 城市编号（唯一）
    City(string n, int num) : name(n), no(num) {}
};

// 交通方式枚举
enum class TransportMode {
    ROAD,    // 公路
    RAILWAY, // 铁路
    AIR      // 航空
};

// 边的属性结构体
struct Edge {
    bool exists;    // 是否存在
    int cost;       // 费用
    int time;       // 时间
    int distance;   // 距离
};

// 前驱信息结构体
struct PreInfo {
    int preVex;               // 前驱节点的编号
    TransportMode transportMode; // 到达当前节点使用的交通方式
};

// 路径节点结构体
struct PathNode {
    int cityNo;               // 城市编号
    TransportMode mode;       // 该段使用的交通方式
};

// 规划目标枚举
enum class TargetType {
    COST,     // 费用最少
    TIME,     // 时间最短
    DISTANCE  // 距离最短
};

// 交通方式选择枚举
enum class TransportSelection {
    ROAD_ONLY = 1,      // 仅公路
    RAILWAY_ONLY = 2,   // 仅铁路  
    AIR_ONLY = 3,       // 仅航空
    ROAD_RAILWAY = 4,   // 公路+铁路
    ROAD_AIR = 5,       // 公路+航空
    RAILWAY_AIR = 6,    // 铁路+航空
    ALL = 7            // 所有方式
};

// 图的邻接矩阵结构体
typedef struct GRAPHMATRIX_STRU {
    int size;                  // 节点数量
    vector<City> cities;       // 存储所有城市
    Edge** graphRoad;          // 公路邻接矩阵
    Edge** graphRailway;       // 铁路邻接矩阵
    Edge** graphAir;           // 航空邻接矩阵
} GraphMatrix;

// 工具函数声明
string transportModeToString(TransportMode mode);
string targetTypeToString(TargetType target);
string targetUnitToString(TargetType target);
string transportSelectionToString(TransportSelection selection);
int getEdgeValue(const Edge& edge, TargetType target);
bool isTransportModeAllowed(TransportMode mode, TransportSelection selection);