//#include<iostream>
//using namespace std;
//int num[100];
//
//int main() {
//	int count;
//	cin >> count;
//	for (int i = 0; i < count; i++) {
//		cin >> num[i];
//	}
//	for (int i = 0; i < count; i++) {
//		for (int j = 0; j < count - i - 1; j++) {
//			if (num[j] > num[j + 1]) {
//				int temp = num[j];
//				num[j] = num[j + 1];
//				num[j + 1] = temp;
//			}
//		}
//	}
//	for (int i = 0; i < count; i++) {
//		cout << num[i] << " ";
//	}
//	return 0;
//}




#include<iostream>
#include<algorithm>
#include<ctime>
#include<cstdlib>
#include<vector>

using namespace std;
int main() {
    clock_t start = clock();
    int n = 10000;
    vector<int>number(n);
    srand(time(0));
    for (int i = 0; i < n; i++) {
        int num = rand() % 1000000;
        number[i] = num;
        cout << num << " ";
    }
    cout << endl;
    sort(number.begin(), number.end());

    for (int i = 0; i < n; i++) {
        cout << number[i]<< " ";
    }
    cout << endl;
    clock_t end = clock();
    double duration = static_cast<double>(end - start) / CLOCKS_PER_SEC;

    cout << "程序运行时间: " << duration << " 秒" << endl;
}