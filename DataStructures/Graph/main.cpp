#include "GraphOperations.h"
#include "TestData.h"
#include "Interactive.h"
#include <iostream>
#include <limits> 

int main() {
    GraphMatrix* graph = createGraph();
    initTestData(graph);

    cout << "================================================" << endl;
    cout << "          城市间交通规划与导航系统              " << endl;
    cout << "================================================" << endl;

    while (true) {
        showAllCities(graph);

        cout << "\n===== 主菜单 =====" << endl;
        cout << "1. 路径规划" << endl;
        cout << "2. 连通性检查" << endl;
        cout << "3. 添加交通连接" << endl;
        cout << "4. 删除交通连接" << endl;
        cout << "5. 退出系统" << endl;
        cout << "====================" << endl;
        cout << "请选择功能（1-5）：";

        int choice;
        if (!(cin >> choice)) {
            cout << "输入无效！请输入数字（1-5）！" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            system("cls"); // 清屏
            continue;
        }

        bool isValid = true;
        switch (choice) {
        case 1:
            pathPlanning(graph);
            break;
        case 2:
            connectivityCheck(graph);
            break;
        case 3:
            addEdgeInteractive(graph);
            break;
        case 4:
            removeEdgeInteractive(graph);
            break;
        case 5:
            cout << "感谢使用，再见！" << endl;
            destroyGraph(graph);
            return 0;
        default:
            cout << "无效选项，请重新选择！" << endl;
            isValid = false;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            system("cls"); // 清屏
        }

        if (isValid && choice != 5) {
            cout << "\n按回车键继续...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            system("cls"); // 清屏
        }
    }

    return 0;
}