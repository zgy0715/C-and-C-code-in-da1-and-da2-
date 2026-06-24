#include<iostream>
#include<string>
using namespace std;

class game {
private:
	string name;
	string nandu;
	string zuozhe;
	string banbenhao;
	string xinxi;

public:
	game() {
		zuozhe = "2400310428赵广雨";
	}
	~game() {}
	virtual void gamestart() { cout<<"游戏开始"<<endl; }

	virtual void gameover() { cout<<"游戏结束"<<endl; }

	virtual void gameagain() { cout<<"重启游戏"<<endl; }
};
class numalone:public game {
private:
	int numalonesize[9][9];
public:

	void qipan() { cout << "9*9的棋盘" << endl; }

	virtual void gamestart() { cout<<"数独游戏开始"<<endl; }

	virtual void gameover() { cout<<"数独游戏结束"<<endl; }

	virtual void gameagain() { cout<<"重启数独游戏"<<endl; }

	bool iswin() { cout << "判断数独游戏win的规则" << endl; return false;}

	bool islost() { cout << "判断数独游戏lost的规则" << endl; return false;}

	bool isyes() { cout << "判断数独游戏有效的规则" << endl; return false;}

	bool isno() { cout << "判断数独游戏无效的规则" << endl; return false;}

	void play() { cout << "数独游戏play" << endl; }
};
class fiveson :public game {
private:
	int fivesonsize[15][15];
	string color;
public:

	void qipan() { cout << "15*15的棋盘" << endl; }

	virtual void gamestart() { cout << "五子棋游戏开始" << endl; }

	virtual void gameover() { cout << "五子棋游戏结束" << endl; }

	virtual void gameagain() { cout << "重启五子棋游戏" << endl; }

	bool iswin() { cout << "判断五子棋游戏win的规则" << endl; return false;}

	bool islost() { cout << "判断五子棋游戏lost的规则" << endl; return false;}

	bool isyes() { cout << "判断五子棋游戏有效的规则" << endl; return false;}

	bool isno() { cout << "判断五子棋游戏无效的规则" << endl; return false;}

	void play() { cout << "五子棋游戏play" << endl; }

};

int main() {
    numalone game1;
    fiveson game2;

    game1.gamestart();
    game1.qipan();
    game1.play();
    if (game1.isyes()) {
        cout << "数独游戏走法有效" << endl;
    }
    else {
        cout << "数独游戏走法违规" << endl;
    }
    if (game1.iswin()) {
        cout << "数独游戏胜利" << endl;
    }
    else if (game1.islost()) {
        cout << "数独游戏失败" << endl;
    }
    game1.gameover();

    cout << "------------------------"<<endl;

    game2.gamestart();
    game2.qipan();
    game2.play();
    if (game2.isyes()) {
        cout << "五子棋游戏走法有效" << endl;
    }
    else {
        cout << "五子棋游戏走法违规" << endl;
    }
    if (game2.iswin()) {
        cout << "五子棋游戏获胜！" << endl;
    }
    else if (game2.islost()) {
        cout << "五子棋游戏失败！" << endl;
    }
    game2.gameover();

    return 0;
}



