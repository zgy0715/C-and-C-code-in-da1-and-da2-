#include<iostream>
using namespace std;
#define PI 3.1416
class circle {
private:
	float R;
public:
	circle(float r) { R = r; }
	float chang() {
		return 2 * PI * R;
	}
	float S() {
		return PI * R * R;
	}
	~circle() {
		cout << "这是析构函数" << endl;
	}
};
int main() {
	circle YUAN(.0);
	cout << "C=" << YUAN.chang() << endl;
	cout << "S=" << YUAN.S() << endl;
	return 0;
}