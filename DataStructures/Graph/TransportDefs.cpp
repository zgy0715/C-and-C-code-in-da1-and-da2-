#include "TransportDefs.h"

// 交通方式枚举值转换为字符串
string transportModeToString(TransportMode mode) {
    switch (mode) {
    case TransportMode::ROAD: return "公路";
    case TransportMode::RAILWAY: return "铁路";
    case TransportMode::AIR: return "航空";
    default: return "未知";
    }
}

// 规划目标枚举值转换为字符串
string targetTypeToString(TargetType target) {
    switch (target) {
    case TargetType::COST: return "费用最少";
    case TargetType::TIME: return "时间最短";
    case TargetType::DISTANCE: return "距离最短";
    default: return "未知";
    }
}

// 规划目标对应的单位转换为字符串
string targetUnitToString(TargetType target) {
    switch (target) {
    case TargetType::COST: return "元";
    case TargetType::TIME: return "分钟";
    case TargetType::DISTANCE: return "公里";
    default: return "";
    }
}

// 交通方式选择枚举值转换为字符串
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

// 根据规划目标获取边的对应权值
int getEdgeValue(const Edge& edge, TargetType target) {
    switch (target) {
    case TargetType::COST: return edge.cost;
    case TargetType::TIME: return edge.time;
    case TargetType::DISTANCE: return edge.distance;
    default: return 0;
    }
}

// 检查某种交通方式是否在用户选择的范围内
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
        return true;
    default:
        return false;
    }
}