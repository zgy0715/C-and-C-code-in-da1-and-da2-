//#include<iostream>
//#include<vector>
//using namespace std;
//
//int main() {
//	int n, p;
//	cin >> n >> p;
//	vector<int>score(n);
//	for (int i = 0; i < n; i++) {
//		cin >> score[i];
//	}
//	vector<int>D(n, 0);
//	int add = 0;
//	for (int i = 0; i < p; i++) {
//		int x, y, z;
//		cin >> x >> y >> z;
//		D[x - 1] += z;
//		if (y < n) {
//			D[y - 1] -= z;
//		}
//	}
//	for (int i = 0; i < n; i++) {
//		add += D[i];
//		score[i] += D[i];
//	}
//	int min = 100;
//	for (int i = 0; i < n; i++) {
//		if (min > score[i]) {
//			min = score[i];
//		}
//	}
//	cout << min;
//}
//#include<iostream>
//#include<vector>
//using namespace std;
//int main() {
//	int n;
//	cin >> n;
//	vector<int>score(n);
//	for (int i = 0; i < n; i++) {
//		cin >> score[i];
//	}
//	int min = 10, max = 0, total = 0;
//	for (int i = 0; i < n; i++) {
//		if (max <= score[i]) {
//			max = score[i];
//		}
//		if (min >= score[i]) {
//			min = score[i];
//		}
//		total += score[i];
//	}
//	if (n <= 2) {
//		cout << "0.00";
//	}
//	else {
//		double ave = (double)(total - max - min) / (n - 2);
//		printf("%.2f", ave);
//	}
//	return 0;
//}

//#include<iostream>
//#include<vector>
//using namespace std;
//
//int main() {
//	int n, m;
//	cin >> n;
//	vector<int>num(n + 1),Sn(n + 1);
//	for (int i = 1; i <= n; i++) {
//		cin >> num[i];
//		Sn[i] =Sn[i-1]+ num[i];
//	}
//	cin >> m;
//	for (int i = 0; i < m; i++) {
//		int l, r, total;
//		cin >> l >> r;
//		total = Sn[r] - Sn[l - 1];
//		cout << total << endl;
//	}
//}
//#include<iostream>
//#include<vector>
//using namespace std;
//
//int main() {
//	int n, m;
//	cin >> n;
//	vector<int>num(n,0), Sn(n,0);
//	for (int i = 0; i < n; i++) {
//		cin >> num[i];
//		Sn[i] = Sn[i - 1] + num[i];
//	}
//	cin >> m;
//	for (int i = 0; i < m; i++) {
//		int l, r, total;
//		cin >> l >> r;
//		total = Sn[r - 1] - Sn[l - 1];
//		cout << total << endl;
//	}
//}

//#include<iostream>
//#include<vector>
//using namespace std;
//
//struct Person {
//	int state;
//	int ID;
//};
//
//int count(Person *person,int n){
//	int total = 0;
//	for (int i = 0; i < n; i++) {
//		if (person[i].state == 1)total++;
//	}
//	return total;
//}
//void game(Person* person, int n, int m) {
//	int num = 1;
//	while (count(person, n) > 1) {
//		for (int i = 0; i < n; i++) {
//			if (person[i].state == 1 && num == m) {
//				person[i].state = 0;
//				num = 1;
//				cout << person[i].ID << endl;
//			}
//			if (person[i].state == 1 && num != m) {
//				num++;
//			}
//		}
//	}
//}
//
//int main() {
//	int n, m;
//	cin >> n >> m;
//	vector<Person>person(n);
//	for (int i = 0; i < n; i++) {
//		person[i].state = 1;
//		person[i].ID = i+1;
//	}
//	game(person.data(), n, m);
//}
//void game(Person* person, int n, int m) {
//	int num = 1;
//	int index = 0;
//	while (count(person, n) > 0) {
//		if (person[index].state == 1 && num == m) {
//			person[index].state = 0;
//			num = 1;
//			cout << person[index].ID << endl;
//		}
//		else if (person[index].state == 1 && num != m) {
//			num++;
//		}
//		index = (index + 1) % n;
//	}
//}


//#include<iostream>
//using namespace std;
//void count(int k) {
//	int num = 1;
//	int day = 1;
//	int total = 0;
//	while (day <= k) {
//		for (int i = 0; i < num; i++) {
//			if (day > k) { break; }
//			total += num;
//			day++;
//		}
//		num++;
//	}
//	cout << total;
//}
//int main() {
//	int k;
//	cin >> k;
//	count(k);
//}

//#include<iostream>
//#include<cmath>
//using namespace std;
//int num(int N) {
//	int M = 0;
//	while (abs(N) > 0) {
//		M = M * 10 + N % 10;
//		N /= 10;
//	}
//	return M;
//}
//
//int main() {
//	int N;
//	cin >> N;
//	cout<<num(N);
//}

//#include <iostream>
//#include <vector>
//using namespace std;
//
//int main() {
//    int n;
//    cin >> n;
//    vector<int> Sn(n + 1, 0);
//    for (int i = 1; i <= n; i++) {
//        Sn[i] = Sn[i - 1] + i;
//    }
//    for (int i = 1; i <= n/2; i++) {
//        for (int j = i + 1; j <= n/2; j++) {
//            if (Sn[j] - Sn[i] > n) {
//                break;
//            }
//            if (Sn[j] - Sn[i] == n&&i!=j) {
//                cout << i + 1 << " " << j << endl;
//                break;
//            }
//        }
//    }
//
//    return 0;
//}

//#include<iostream>
//#include<vector>
//using namespace std;
//
//int main() {
//	int N, C;
//	cin >> N >> C;
//	vector<int>num(N);
//	for (int i = 0; i < N; i++) {
//		cin >> num[i];
//	}
//	for (int i = 0; i < N - 1; i++) {
//		for (int j = 0; j < N - i - 1; j++) {
//			if (num[j] > num[j + 1]) {
//				int temp = num[j];
//				num[j] = num[j + 1];
//				num[j + 1] = temp;
//			}
//		}
//	}
//	int count = 0;
//	for (int i = 0; i < N; i++) {
//		for (int j = 0; i < N; j++) {
//			if (num[j] - num[i] > C) {
//				break;
//			}
//			if (num[j] - num[i] == C) {
//				count++;
//			}
//		}
//	}
//	cout << count;
//
//
//}