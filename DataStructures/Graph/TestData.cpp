#include "TestData.h"
#include "GraphOperations.h"
#include <vector>

// 初始化测试数据
void initTestData(GraphMatrix* graph) {
    // 20个核心测试城市
    vector<string> cities = {
        "北京", "上海", "广州", "深圳", "杭州",
        "南京", "成都", "武汉", "西安", "重庆",
        "天津", "苏州", "郑州", "长沙", "昆明",
        "沈阳", "青岛", "大连", "哈尔滨", "厦门"
    };

    // 步骤1：添加所有城市到图中
    for (const auto& city : cities) {
        addCity(graph, city);
    }

    // 步骤2：初始化邻接矩阵（必须在添加城市后执行）
    initGraphMatrices(graph);

    // 北京 -> 天津
    addEdge(graph, "北京", "天津", TransportMode::ROAD, 100, 60, 137);
    addEdge(graph, "北京", "天津", TransportMode::RAILWAY, 54, 30, 137);
    addEdge(graph, "北京", "天津", TransportMode::AIR, 800, 45, 137);

    // 北京 -> 郑州
    addEdge(graph, "北京", "郑州", TransportMode::ROAD, 650, 780, 700);
    addEdge(graph, "北京", "郑州", TransportMode::RAILWAY, 320, 240, 700);
    addEdge(graph, "北京", "郑州", TransportMode::AIR, 950, 120, 700);

    // 北京 -> 青岛
    addEdge(graph, "北京", "青岛", TransportMode::ROAD, 800, 960, 740);
    addEdge(graph, "北京", "青岛", TransportMode::RAILWAY, 400, 360, 740);
    addEdge(graph, "北京", "青岛", TransportMode::AIR, 1100, 150, 740);

    // 北京 -> 沈阳
    addEdge(graph, "北京", "沈阳", TransportMode::ROAD, 900, 1080, 718);
    addEdge(graph, "北京", "沈阳", TransportMode::RAILWAY, 450, 420, 718);
    addEdge(graph, "北京", "沈阳", TransportMode::AIR, 1200, 180, 718);

    // 北京 -> 大连
    addEdge(graph, "北京", "大连", TransportMode::ROAD, 1000, 1200, 850);
    addEdge(graph, "北京", "大连", TransportMode::RAILWAY, 500, 480, 850);
    addEdge(graph, "北京", "大连", TransportMode::AIR, 1300, 190, 850);

    // 北京 -> 哈尔滨
    addEdge(graph, "北京", "哈尔滨", TransportMode::ROAD, 1500, 1800, 1200);
    addEdge(graph, "北京", "哈尔滨", TransportMode::RAILWAY, 700, 720, 1200);
    addEdge(graph, "北京", "哈尔滨", TransportMode::AIR, 1800, 240, 1200);

    // 天津 -> 青岛
    addEdge(graph, "天津", "青岛", TransportMode::ROAD, 700, 840, 610);
    addEdge(graph, "天津", "青岛", TransportMode::RAILWAY, 350, 300, 610);
    addEdge(graph, "天津", "青岛", TransportMode::AIR, 1000, 160, 610);

    // 沈阳 -> 大连
    addEdge(graph, "沈阳", "大连", TransportMode::ROAD, 300, 240, 380);
    addEdge(graph, "沈阳", "大连", TransportMode::RAILWAY, 150, 180, 380);
    addEdge(graph, "沈阳", "大连", TransportMode::AIR, 800, 80, 380);

    // 郑州 -> 青岛
    addEdge(graph, "郑州", "青岛", TransportMode::ROAD, 850, 1020, 700);
    addEdge(graph, "郑州", "青岛", TransportMode::RAILWAY, 420, 420, 700);
    addEdge(graph, "郑州", "青岛", TransportMode::AIR, 1150, 170, 700);

    // 上海 -> 杭州
    addEdge(graph, "上海", "杭州", TransportMode::ROAD, 300, 180, 176);
    addEdge(graph, "上海", "杭州", TransportMode::RAILWAY, 131, 60, 176);
    addEdge(graph, "上海", "杭州", TransportMode::AIR, 600, 90, 176);

    // 上海 -> 南京
    addEdge(graph, "上海", "南京", TransportMode::ROAD, 400, 300, 301);
    addEdge(graph, "上海", "南京", TransportMode::RAILWAY, 168, 90, 301);
    addEdge(graph, "上海", "南京", TransportMode::AIR, 800, 100, 301);

    // 上海 -> 苏州
    addEdge(graph, "上海", "苏州", TransportMode::ROAD, 80, 60, 80);
    addEdge(graph, "上海", "苏州", TransportMode::RAILWAY, 30, 25, 80);
    addEdge(graph, "上海", "苏州", TransportMode::AIR, 500, 50, 80);

    // 上海 -> 厦门
    addEdge(graph, "上海", "厦门", TransportMode::ROAD, 1500, 1800, 1080);
    addEdge(graph, "上海", "厦门", TransportMode::RAILWAY, 750, 720, 1080);
    addEdge(graph, "上海", "厦门", TransportMode::AIR, 1800, 210, 1080);

    // 杭州 -> 南京
    addEdge(graph, "杭州", "南京", TransportMode::ROAD, 350, 270, 279);
    addEdge(graph, "杭州", "南京", TransportMode::RAILWAY, 139, 75, 279);
    addEdge(graph, "杭州", "南京", TransportMode::AIR, 700, 85, 279);

    // 杭州 -> 苏州
    addEdge(graph, "杭州", "苏州", TransportMode::ROAD, 250, 210, 200);
    addEdge(graph, "杭州", "苏州", TransportMode::RAILWAY, 120, 80, 200);
    addEdge(graph, "杭州", "苏州", TransportMode::AIR, 550, 70, 200);

    // 南京 -> 苏州
    addEdge(graph, "南京", "苏州", TransportMode::ROAD, 200, 150, 180);
    addEdge(graph, "南京", "苏州", TransportMode::RAILWAY, 90, 60, 180);
    addEdge(graph, "南京", "苏州", TransportMode::AIR, 600, 65, 180);

    // 杭州 -> 厦门
    addEdge(graph, "杭州", "厦门", TransportMode::ROAD, 1400, 1680, 950);
    addEdge(graph, "杭州", "厦门", TransportMode::RAILWAY, 700, 660, 950);
    addEdge(graph, "杭州", "厦门", TransportMode::AIR, 1700, 200, 950);

    // 广州 -> 深圳
    addEdge(graph, "广州", "深圳", TransportMode::ROAD, 150, 90, 147);
    addEdge(graph, "广州", "深圳", TransportMode::RAILWAY, 79, 30, 147);
    addEdge(graph, "广州", "深圳", TransportMode::AIR, 500, 60, 147);

    // 广州 -> 长沙
    addEdge(graph, "广州", "长沙", TransportMode::ROAD, 600, 720, 660);
    addEdge(graph, "广州", "长沙", TransportMode::RAILWAY, 300, 240, 660);
    addEdge(graph, "广州", "长沙", TransportMode::AIR, 1200, 130, 660);

    // 广州 -> 厦门
    addEdge(graph, "广州", "厦门", TransportMode::ROAD, 900, 1080, 750);
    addEdge(graph, "广州", "厦门", TransportMode::RAILWAY, 450, 420, 750);
    addEdge(graph, "广州", "厦门", TransportMode::AIR, 1500, 180, 750);

    // 深圳 -> 长沙
    addEdge(graph, "深圳", "长沙", TransportMode::ROAD, 700, 840, 780);
    addEdge(graph, "深圳", "长沙", TransportMode::RAILWAY, 350, 270, 780);
    addEdge(graph, "深圳", "长沙", TransportMode::AIR, 1300, 140, 780);

    // 深圳 -> 厦门
    addEdge(graph, "深圳", "厦门", TransportMode::ROAD, 800, 960, 680);
    addEdge(graph, "深圳", "厦门", TransportMode::RAILWAY, 400, 360, 680);
    addEdge(graph, "深圳", "厦门", TransportMode::AIR, 1400, 170, 680);

    // 长沙 -> 厦门
    addEdge(graph, "长沙", "厦门", TransportMode::ROAD, 950, 1140, 800);
    addEdge(graph, "长沙", "厦门", TransportMode::RAILWAY, 470, 480, 800);
    addEdge(graph, "长沙", "厦门", TransportMode::AIR, 1600, 190, 800);

    // 武汉 -> 郑州
    addEdge(graph, "武汉", "郑州", TransportMode::ROAD, 400, 480, 530);
    addEdge(graph, "武汉", "郑州", TransportMode::RAILWAY, 200, 180, 530);
    addEdge(graph, "武汉", "郑州", TransportMode::AIR, 900, 110, 530);

    // 武汉 -> 长沙
    addEdge(graph, "武汉", "长沙", TransportMode::ROAD, 300, 360, 350);
    addEdge(graph, "武汉", "长沙", TransportMode::RAILWAY, 150, 120, 350);
    addEdge(graph, "武汉", "长沙", TransportMode::AIR, 800, 90, 350);

    // 成都 -> 重庆
    addEdge(graph, "成都", "重庆", TransportMode::ROAD, 150, 120, 308);
    addEdge(graph, "成都", "重庆", TransportMode::RAILWAY, 80, 60, 308);
    addEdge(graph, "成都", "重庆", TransportMode::AIR, 400, 50, 308);

    // 成都 -> 西安
    addEdge(graph, "成都", "西安", TransportMode::ROAD, 800, 960, 850);
    addEdge(graph, "成都", "西安", TransportMode::RAILWAY, 400, 480, 850);
    addEdge(graph, "成都", "西安", TransportMode::AIR, 1100, 160, 850);

    // 成都 -> 昆明
    addEdge(graph, "成都", "昆明", TransportMode::ROAD, 900, 1080, 820);
    addEdge(graph, "成都", "昆明", TransportMode::RAILWAY, 450, 540, 820);
    addEdge(graph, "成都", "昆明", TransportMode::AIR, 1200, 180, 820);

    // 重庆 -> 西安
    addEdge(graph, "重庆", "西安", TransportMode::ROAD, 700, 840, 780);
    addEdge(graph, "重庆", "西安", TransportMode::RAILWAY, 350, 420, 780);
    addEdge(graph, "重庆", "西安", TransportMode::AIR, 1000, 150, 780);

    // 重庆 -> 长沙
    addEdge(graph, "重庆", "长沙", TransportMode::ROAD, 850, 1020, 890);
    addEdge(graph, "重庆", "长沙", TransportMode::RAILWAY, 420, 480, 890);
    addEdge(graph, "重庆", "长沙", TransportMode::AIR, 1150, 170, 890);

    // 西安 -> 郑州
    addEdge(graph, "西安", "郑州", TransportMode::ROAD, 600, 720, 510);
    addEdge(graph, "西安", "郑州", TransportMode::RAILWAY, 300, 240, 510);
    addEdge(graph, "西安", "郑州", TransportMode::AIR, 950, 120, 510);

    // 昆明 -> 广州
    addEdge(graph, "昆明", "广州", TransportMode::ROAD, 1800, 2160, 1300);
    addEdge(graph, "昆明", "广州", TransportMode::RAILWAY, 900, 960, 1300);
    addEdge(graph, "昆明", "广州", TransportMode::AIR, 1800, 240, 1300);

    // 北京 -> 上海
    addEdge(graph, "北京", "上海", TransportMode::ROAD, 1300, 1560, 1200);
    addEdge(graph, "北京", "上海", TransportMode::RAILWAY, 650, 480, 1200);
    addEdge(graph, "北京", "上海", TransportMode::AIR, 1500, 180, 1200);

    // 北京 -> 广州
    addEdge(graph, "北京", "广州", TransportMode::ROAD, 2100, 2520, 2100);
    addEdge(graph, "北京", "广州", TransportMode::RAILWAY, 1050, 1200, 2100);
    addEdge(graph, "北京", "广州", TransportMode::AIR, 2000, 240, 2100);

    // 北京 -> 成都
    addEdge(graph, "北京", "成都", TransportMode::ROAD, 1800, 2160, 1800);
    addEdge(graph, "北京", "成都", TransportMode::RAILWAY, 900, 1080, 1800);
    addEdge(graph, "北京", "成都", TransportMode::AIR, 1900, 220, 1800);

    // 上海 -> 广州
    addEdge(graph, "上海", "广州", TransportMode::ROAD, 1500, 1800, 1400);
    addEdge(graph, "上海", "广州", TransportMode::RAILWAY, 750, 720, 1400);
    addEdge(graph, "上海", "广州", TransportMode::AIR, 1800, 200, 1400);

    // 上海 -> 成都
    addEdge(graph, "上海", "成都", TransportMode::ROAD, 2000, 2400, 1900);
    addEdge(graph, "上海", "成都", TransportMode::RAILWAY, 1000, 1200, 1900);
    addEdge(graph, "上海", "成都", TransportMode::AIR, 2000, 240, 1900);

    // 广州 -> 成都
    addEdge(graph, "广州", "成都", TransportMode::ROAD, 1600, 1920, 1400);
    addEdge(graph, "广州", "成都", TransportMode::RAILWAY, 800, 840, 1400);
    addEdge(graph, "广州", "成都", TransportMode::AIR, 1800, 210, 1400);

    // 广州 -> 西安
    addEdge(graph, "广州", "西安", TransportMode::ROAD, 1700, 2040, 1600);
    addEdge(graph, "广州", "西安", TransportMode::RAILWAY, 850, 900, 1600);
    addEdge(graph, "广州", "西安", TransportMode::AIR, 1900, 220, 1600);

    // 成都 -> 武汉
    addEdge(graph, "成都", "武汉", TransportMode::ROAD, 1000, 1200, 1000);
    addEdge(graph, "成都", "武汉", TransportMode::RAILWAY, 500, 600, 1000);
    addEdge(graph, "成都", "武汉", TransportMode::AIR, 1200, 180, 1000);
}