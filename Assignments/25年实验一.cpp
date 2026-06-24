//#include<iostream>
//#include<string>
//using namespace std;
//class student {
//private:
//	int id;
//	string name;
//	int age;
//public:
//	
//	void setstudent(){
//		cout << "输入学号：" << endl;
//		cin >> id;
//		cout << "输入姓名：" << endl;
//		cin >> name;
//		cout << "输入年龄：" << endl;
//		cin >> age;
//	}
//	void print() {
//		cout << "学号：" << id << endl;
//		cout << "姓名：" << name << endl;
//		cout << "年龄：" << age << endl;
//	}
//};
//int main() {
//	student stu1;
//	stu1.setstudent();
//	stu1.print();
//	student stu2;
//	stu2.setstudent();
//	stu2.print();
//}




//
//#include<iostream>
//#include<string>
//using namespace std;
//
//class Date {
//private:
//	int year;
//	int month;
//	int day;
//public:
//	void setDate() {
//		cout << "输入年份：" << endl;
//		while (true) {
//			cin >> year;
//			if (year < 0) {
//				cout << "重新输入年份：" << endl;
//			}
//			else {
//				break;
//			}
//		}
//		cout << "输入月份：" << endl;
//		while (true) {
//			cin >> month;
//			if (month < 1 || month > 12) {
//				cout << "重新输入月份：" << endl;
//			}
//			else {
//				break;
//			}
//		}
//		cout << "输入日期：" << endl;
//		while (true) {
//			cin >> day;
//			if (day < 1 || day > 31) {
//				cout << "重新输入日期：" << endl;
//			}
//			else {
//				break;
//			}
//		}
//	}
//	
//	void print() {
//		cout << year << "年" << month << "月" << day <<"日" << endl;
//	}
//
//	void DateAdd() {
//		int monthArray[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
//		if (isyear(year)) {
//			monthArray[1] = 29;
//		}
//		if (day < monthArray[month - 1]) {
//			day++;
//		}
//		else if (month < 12) {
//			day = 1;
//			month++;
//		}
//		else {
//			day = 1;
//			month = 1;
//			year++;
//		}
//	}
//	bool isyear(int year) {
//		if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
//			return true;
//		}
//		else { return false; }
//	}
//
//};
//
//int main() {
//	Date DATE;
//	DATE.setDate();
//	DATE.print();
//	DATE.DateAdd();
//	cout << "加一天后：" << endl;
//	DATE.print();
//}



#include<iostream>
#include<string>
#include<cmath>
using namespace std;

class point {
public:
	double x;
	double y;
	point(){}
	point(double x, double y) :x(x), y(y){}
};

class setpoint {
private:
	point* pointArray = NULL;
public:
	setpoint(){ 
		pointArray = new point[10]; 
	}
	~setpoint() {
		delete[]pointArray;
	}
	void cinpoint() {
		cout << "输入10个点的坐标" << endl;
		for (int i = 0; i < 10; i++) {
			cin >> pointArray[i].x;
			cin >> pointArray[i].y;
		}
		
	}
	void showpoint() {
		cout << "---------------------------" << endl;
		cout << "10个点的坐标值:" << endl;
		for (int i = 0; i < 10; i++) {
			cout << "(" << pointArray[i].x << "," << pointArray[i].y << ")" << endl;
		}
	}
	void distance() {
		cout << "---------------------------" << endl;
		double sum = 0.0;
		for (int i = 0; i < 9; i++) {
			sum += hypot((pointArray[i+1].x-pointArray[i].x), (pointArray[i+1].y-pointArray[i].y));
		}
		cout << "折线的长度：" << sum << endl;
	}
};

int main() {
	setpoint points;
	points.cinpoint();
	points.showpoint();
	points.distance();
	return 0;
}

