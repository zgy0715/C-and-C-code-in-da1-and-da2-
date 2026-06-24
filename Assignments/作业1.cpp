///*#include<stdio.h>
//// 自定义的字符串比较函数，用于比较两个字符串s1和s2
//int myStrcmp(char s1[], char s2[]) {
//    int i = 0, k;
//    // 通过循环依次比较两个字符串对应位置的字符，只要两个字符串当前位置的字符都不为字符串结束标志'\0'就继续循环
//    while (s1[i] != '\0' && s2[i] != '\0') {
//        // 如果s1当前位置的字符大于s2当前位置的字符，说明s1大于s2，返回1
//        if (s1[i] > s2[i]) {
//            return 1;
//        }
//        // 如果s1当前位置的字符小于s2当前位置的字符，说明s1小于s2，返回 -1
//        else if (s1[i] < s2[i]) {
//            return -1;
//        }
//        // 当前位置字符相等，继续比较下一个位置的字符
//        i++;
//    }
//    // 当循环结束后，说明已经有一个字符串遍历完了或者两个都遍历完了，下面进行后续判断
//    if (s1[i] == '\0' && s2[i] == '\0') {
//        // 如果两个字符串同时到达结尾（即长度相等且对应字符都相等），说明两个字符串相等，设置k为0
//        k = 0;
//    }
//    else if (s1[i] == '\0') {
//        // 如果s1先到达结尾，说明s1比s2短，也就是s1小于s2，设置k为 -1
//        k = -1;
//    }
//    else {
//        // 如果s2先到达结尾，说明s1比s2长，也就是s1大于s2，设置k为1
//        k = 1;
//    }
//    return k;
//}
//int main() {
//    char s1[100];
//    char s2[100];
//    scanf_s("%s%s", s1, sizeof(s1), s2, sizeof(s2));
//    // 调用myStrcmp函数比较s1和s2，将结果存储在result中
//    int result = myStrcmp(s1, s2);
//    // 输出比较s1和s2的结果
//    printf("%d\n", result);
//    return 0;
//}*/
///*#include <stdio.h>
//
//// 自定义的函数myStrlen，用于计算字符串的长度
//int myStrlen(char s[]) {
//    int len = 0;
//    // 通过循环遍历字符串，只要当前字符不是字符串结束标志'\0'，就继续计数并移动到下一个字符位置
//    while (s[len] != '\0') {
//        len++;
//    }
//    return len;
//}
//
//int main() {
//    char str[100];
//    scanf_s("%s", str, sizeof(str));
//    int result = myStrlen(str);
//    printf("字符串 \"%s\" 的长度是：%d\n", str, result);
//    return 0;
//}*/
///*#include<stdio.h>
//#include<string.h>
//#include<stdlib.h>
//void myStrcat(char s1[], char s2[]) {
//    int len = strlen(s1);
//    int i;
//    for ( i = 0; s2[i] != '\0'; i++) {
//        s1[len + i] = s2[i];
//    }
//    s1[len + i] = '\0';
//}
//int main() {
//    char s1[100], s2[100];
//    scanf_s("%s%s", s1, sizeof(s1), s2, sizeof(s2));
//    myStrcat(s1, s2);
//    printf("%s", s1);
//}*/
//#include<stdio.h>
//#include<string.h>
//#include<stdlib.h>
//char *myStrcpy(char* s1, char* s2) {
//    int i;
//    for (i = 0; s2[i] != '\0'; i++) {
//        *(s1+i) = *(s2+i);
//    }
//    s1[i] = '\0';
//    return s1;
//}
//int main() {
//    char s1[100], s2[100];
//    scanf_s("%s%s",s1, sizeof(s1), s2, sizeof(s2));
//    char* result = myStrcpy(s1, s2);
//    printf("%s", s1);
////}
// 




//#include <iostream>
//#include <string>
//using namespace std;
//
//int main() {
//    string ID, name, geyan;
//    cout << "请输入你的学号：";
//    cin >> ID;
//    cout << "请输入你的姓名：";
//    cin >> name;
//    cout << "请输入你最喜欢的一句格言：";
//    cin >> geyan;
//
//    cout << "学号：" << ID << endl;
//    cout << "姓名：" << name << endl;
//    cout << "最喜欢的格言：" << geyan << endl;
//
//    return 0;
//}

//
//#include<iostream>
//#include<string>
//using namespace std;
//
//int fun(int i) {
//	return (i % 2 == 0) ? -1 : 1;
//}
//
//bool isyes(const string& ISBN) {
//	int len = ISBN.size();
//	int sum = 0;
//	if (len == 10) {
//		for (int i = 0; i < 10; i++) {
//			sum += (ISBN[i]-'0') * (10 - i);
//		}
//		if (sum % 11 == 0) {
//			return true;
//		}
//		else { return false; }
//	}
//	else if (len == 13) {
//		for (int i = 2; i < 15; i++) {
//			sum += (ISBN[i-2]-'0') * (2 + fun(i));
//		}
//		if (sum % 10 == 0) {
//			return true;
//		}
//		else { return false; }
//	}
//	else { return false; }
//}
//int main() {
//
//	string ISBN;
//	cin >> ISBN;
//	if (isyes(ISBN)) {
//		cout << "合法" << endl;
//	}else{
//		cout << "不合法" << endl;
//	}
//	
//}

//#include<iostream>
//#include<string>
//using namespace std;
//
//class smartphone {
//private:
//	string pinpai;
//	int neicun;
//	string xitong;
//public:
//
//	smartphone(string a,int b,string c):pinpai(a),neicun(b),xitong(c){}
//	string GETpinpai() {
//		return pinpai;
//	}
//	void SETpinpai(string P) {
//		pinpai = P;
//	}
//	int GETneicun() {
//		return neicun;
//	}
//	void SETneicun(int P){
//		neicun = P;
//		cout << "内存更新为：" << P <<"GB"<< endl;
//	}
//	string GETxitong() {
//		return xitong;
//	}
//	void SETxitong(string P) {
//		xitong = P;
//		cout << "操作系统更新为：" << P << endl;
//	}
//};
//
//int main() {
//
//	smartphone phone("HUAWEI", 512, "HarmonyOS");
//
//	cout << "品牌为： " << phone.GETpinpai() << endl;
//	cout << "内存为：" << phone.GETneicun() << "GB" << endl;
//	cout << "操作系统为： " << phone.GETxitong() << endl;
//
//	cout << endl;
//	phone.SETneicun(1024);
//	phone.SETxitong("HarmonyOS NEXT");
//	return 0;
//}


#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 基类 Game（抽象类）
class Game {
protected:
    string gameName;
    int difficulty;
    string designer;
    string version;
    string copyright;

public:
    Game(string name, int diff, string ver, string copy)
        : gameName(name), difficulty(diff), version(ver), copyright(copy) {
        designer = "20200101 张三"; // 学号+姓名硬编码
    }

    // 纯虚函数接口
    virtual void startGame() = 0;
    virtual void exitGame() = 0;
    virtual void restartGame() = 0;
    virtual void play() = 0;          // 新增 play 接口
    virtual void checkWin() = 0;      // 新增胜负判断接口
    virtual ~Game() {}
};

// 派生类：数独游戏
class SudokuGame : public Game {
private:
    vector<vector<int>> board;
    int emptyCells;

public:
    SudokuGame(string name, int diff, string ver, string copy)
        : Game(name, diff, ver, copy) {
        board.resize(9, vector<int>(9, 0));
        emptyCells = 30; // 假设留空30个格子
        cout << "生成 9x9 数独棋盘（留空 " << emptyCells << " 格）" << endl;
    }

    void startGame() override {
        cout << "【数独游戏】《" << gameName << "》启动！" << endl;
    }

    void exitGame() override {
        cout << "退出数独游戏。" << endl;
    }

    void restartGame() override {
        cout << "重置数独棋盘..." << endl;
    }

    void play() override {
        cout << "玩家填入数字 (行, 列, 值): ";
        // 模拟玩家输入（此处仅输出）
        cout << "填入 (3,4,5)，校验通过！" << endl;
        checkWin();
    }

    void checkWin() override {
        cout << "当前棋盘有效，游戏继续..." << endl;
    }
};

// 派生类：五子棋游戏
class GomokuGame : public Game {
private:
    vector<vector<char>> board;
    char currentPlayer;

public:
    GomokuGame(string name, int diff, string ver, string copy)
        : Game(name, diff, ver, copy) {
        board.resize(15, vector<char>(15, '-'));
        currentPlayer = 'B'; // 黑棋先手
        cout << "初始化 15x15 棋盘" << endl;
    }

    void startGame() override {
        cout << "【五子棋】《" << gameName << "》启动！" << endl;
    }

    void exitGame() override {
        cout << "退出五子棋游戏。" << endl;
    }

    void restartGame() override {
        cout << "清空棋盘，重新开始..." << endl;
    }

    void play() override {
        cout << "玩家 " << currentPlayer << " 下棋 (x,y): ";
        // 模拟玩家输入（此处仅输出）
        cout << "下棋 (7,7)，校验通过！" << endl;
        checkWin();
        currentPlayer = (currentPlayer == 'B') ? 'W' : 'B'; // 切换玩家
    }

    void checkWin() override {
        cout << "检查胜利条件... 游戏继续" << endl;
    }
};

// 主函数
int main() {
    Game* games[2];
    games[0] = new SudokuGame("经典数独", 3, "1.0", "Copyright © 2023");
    games[1] = new GomokuGame("双人对弈五子棋", 2, "1.0", "Copyright © 2023");

    for (int i = 0; i < 2; i++) {
        games[i]->startGame();
        games[i]->play();      // 模拟一次操作
        games[i]->play();       // 模拟第二次操作
        games[i]->exitGame();
        delete games[i];
    }

    return 0;
}