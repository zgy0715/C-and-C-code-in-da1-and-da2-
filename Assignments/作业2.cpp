//#include<iostream>
//#include<vector>
//#include<algorithm>
//using namespace std;
//
//int main() {
//    int n;
//    cin >> n;
//    vector<int>H(n);
//    // 修正数组赋值索引，从 0 开始
//    for (int i = 0; i < n; i++) {
//        cin >> H[i];
//    }
//    sort(H.begin(), H.end());
//    // 修正右指针，指向数组最后一个元素（索引 n-1 ）
//    int l = 0, r = n - 1;
//    int HP = 0;
//    // 记录上一次跳跃到达的高度，初始为地面 0 
//    int last = 0;
//    while (l <= r) {
//        // 先跳当前右指针（较高）的石头
//        HP += (H[r] - last) * (H[r] - last);
//        last = H[r];
//        r--;
//        if (l > r) break;
//        // 再跳当前左指针（较低）的石头
//        HP += (last - H[l]) * (last - H[l]);
//        last = H[l];
//        l++;
//    }
//    cout << HP;
//    return 0;
//}
//
//#include<iostream>
//#include<algorithm>
//#include<vector>
//using namespace std;
//struct person {
//    int T;
//    int ID;
//};
//bool compare(const person& p1, const person& p2) {
//    return p1.T < p2.T;
//}
//int main() {
//    int n;
//    cin >> n;
//    vector<person> P(n);
//    for (int i = 0; i < n; i++) {
//        cin >> P[i].T;
//        P[i].ID = i + 1;
//    }
//    sort(P.begin(), P.end(), compare);
//    double total = 0;
//    int sum = 0;
//    for (int i = 0; i < n; i++) {
//        cout << P[i].ID << " ";
//        total += sum;
//        sum += P[i].T;
//    }
//    cout << endl;
//    printf("%.2f", total / n);
//    return 0;
//}

//#include<iostream>
//#include<vector>
//#include<algorithm>
//using namespace std;
//
//struct Apple {
//    int H;
//    int force;
//};
//bool compare(const Apple& a1, const Apple& a2) {
//    return a1.force < a2.force;
//}
//
//int main() {
//    int n, s, a, b;
//    cin >> n >> s >> a >> b;
//    vector<Apple> apples(n);
//    vector<Apple> able;
//    int j = 0;
//    for (int i = 0; i < n; i++) {
//        cin >> apples[i].H >> apples[i].force;
//        if (apples[i].H <= a + b) {
//            able.push_back(apples[i]);
//            j++;
//        }
//    }
//    sort(able.begin(), able.end(), compare);
//    int count = 0;
//    for (int i = 0; i < j;i++) {
//        if (s >= apple.force) {
//            s -= apple.force;
//            count++;
//        }
//        else {
//            break;
//        }
//    }
//
//    cout << count << endl;
//    return 0;
//}
//
//#include <iostream>
//#include <vector>
//#include<cmath>
//using namespace std;
//
//int main() {
//    int n;
//    cin >> n;
//    vector<int> num(n);
//    for (int i = 0; i < n; ++i) {
//        cin >> num[i];
//    }
//
//    long long int total = 0;
//    if (n >= 1) {
//        total = num[0];
//        for (int i = 1; i < n; i++) {
//            int min = 10000000;
//            for (int j = 0; j < i; j) {
//                int count = abs(num[j] - num[i]);
//                if (count < min) {
//                    min = count;
//                }
//            }
//            total += min;
//        }
//    }
//    cout << total << endl;
//}

//#include <iostream>
//#include <vector>
//using namespace std;
//
//int main() {
//    int n, m;
//    cin >> n >> m;
//
//    vector<int> student(n);
//    for (int i = 0; i < n; i++) {
//        cin >> student[i];
//    }
//    vector<int>count(m);
//    for (int i = 0; i < m; i++) {
//        cin >> count[i];
//    }
//    for (int i = 0; i < count.size(); i++) {
//        int j = count[i];
//        cout << student[j - 1] << endl;
//    }
//}
//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//int main() {
//    int N;
//    cin >> N;
//    vector<int> M(N);
//    for (int i = 0; i < N; i++) {
//        cin >> M[i];
//    }
//    sort(M.begin(), M.end());
//    long long int MOD = 1e9 + 7;
//    long long int result = 1;
//    for (int i = 0; i < N; i++) {
//        if (M[i] <= i) {
//            cout << 0 << endl;
//            return 0;
//        }
//        result = result * (M[i] - i) % MOD;
//    }
//    cout << result << endl;
//    return 0;
//}
//
//
//#include<iostream>
//#include<string>
//#include<algorithm>
//using namespace std;
//
//int transnum(char s) {
//	if (s >= '0' && s <= '9') {
//		return s - '0';
//	}
//	if (s >= 'A' && s <= 'Z') {
//		return s - 'A' + 10;
//	}
//}
//
//char transchar(int num) {
//	if (num <= 9) {
//		return num + '0';
//	}
//	return (num - 10) + 'A';
//}
//
//int main() {
//	int n, m;
//	string s;
//	cin >> n >> s >> m;
//	int num10 = 0;
//	for (int i = 0; i < s.size(); i++) {
//		num10 = num10 * n + transnum(s[i]);
//	}
//	string result;
//	while (num10 > 0) {
//		result += transchar(num10 % m);
//		num10 /= m;
//	}
//	reverse(result.begin(), result.end());
//	cout << result << endl;
//
//}
//

//#include <iostream>
//#include <unordered_set>
//using namespace std;
//
//int main() {
//    int N, K;
//    cin >> N >> K;
//    unordered_set<int> r, c;
//    for (int i = 0; i < K; i++){
//        int R, C;
//        cin >> R >> C;
//        r.insert(R);
//        c.insert(C);
//    }
//    int result = r.size() * N + c.size() * N - r.size() * c.size();
//    cout << result << endl;
//}
//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//int main() {
//    int n;
//    cin >> n;
//
//    vector<int> num(n);
//    for (int i = 0; i < n; i++) {
//        cin >> num[i];
//    }
//
//    vector<int>Sn(n + 1, 0);
//    for (int i = 0; i < n; i++) {
//        Sn[i + 1] = Sn[i] + num[i];
//    }
//    int Min = 0;
//    int Max = INT_MIN;
//    for (int i = 1; i <= n; i++) {
//        Max = max(Max, Sn[i] - Min);
//        Min = min(Min, Sn[i]);
//    }
//    cout << Max << endl;
//}

//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//int main() {
//    int V, n;
//    cin >> V >> n;
//    vector<int> v(n);
//    for (int i = 0; i < n; i++) {
//        cin >> v[i];
//    }
//    vector<int> dp(V + 1, 0); 
//    for (int i = 0; i < n; i++) {
//        for (int j = V; j >= v[i]; j--) {
//            dp[j] = max(dp[j], dp[j - v[i]] + v[i]);
//        }
//    }
//    cout << V - dp[V]; 
//    return 0;
//}

//#include<iostream>
//#include<vector>
//#include<algorithm>
//using namespace std;
//
//int dp[10005];
//int main() {
//    for (int i = 0; i < 10005; i++) {
//        dp[i] = 1e9;
//    }
//    dp[0] = 0;
//    int n, w;
//    cin >> n >> w;
//    vector<int> money(n);
//    for (int i = 0; i < n; i++) {
//        cin >> money[i];
//    }
//    for (int i = 0; i < n; i++) {
//        for (int j = money[i]; j <= w; j++) {
//            dp[j] = min(dp[j], dp[j - money[i]] + 1);
//        }
//    }
//    cout << dp[w] << endl;
//}

//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//int main() {
//    long long int t, m;
//    cin >> t >> m;
//    vector<long long int> dp(t + 1, 0);
//    for (int i = 0; i < m; i++) {
//        int a, b;
//        cin >> a >> b;
//        for (int j = a; j <= t; j++) {
//            dp[j] = max(dp[j], dp[j - a] + b);
//        }
//    }
//    cout << dp[t];
//}

//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//int main() {
//	int M, N;
//	vector<int>a(N);
//	for (int i = 0; i < N; i++) {
//		cin >> a[i];
//	}
//	vector<int>dp(M + 1, 0);
//	dp[0] = 1;
//	for (int i = 0; i < N; ++i) {
//		for (int j = M; j >= a[i]; j--) {
//			dp[j] += dp[j - a[i]];
//		}
//	}
//	cout << dp[M];
//}

//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//int main() {
//    long long int t, m;
//    cin >> t >> m;
//    vector<long long int> dp(t + 1, 0);
//    for (int i = 0; i < m; i++) {
//        int a, b;
//        cin >> a >> b;
//        for (int j = a; j <= t; j++) {
//            dp[j] = max(dp[j], dp[j - a] + b);
//        }
//    }
//    cout << dp[t];
//}

//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//int main() {
//    long long int t, m;
//    cin >> t >> m;
//    vector<long long int> dp(t + 1, 0);
//    for (int i = 0; i < m; i++) {
//        int a, b;
//        cin >> a >> b;
//        for (int j = t; j >= a; j--) {
//            dp[j] = max(dp[j], dp[j - a] + b);
//        }
//    }
//    cout << dp[t];
//}

//#include<iostream>
//#include<vector>
//#include<algorithm>
//#include<string>
//using namespace std;
//
//int k, point, check = 0;
//string s;
//
//char find(int l, int r) {
//    char min = s[l];
//     point = l + 1;
//    for (int i = point; i <= r; i++) {
//        if (s[i] < min) {
//            min = s[i];
//            point = i + 1;
//        }
//    }
//    return min;
//}
//int main() {
//	cin >> s >> k;
//    int l = s.length();
//	for (int i = 0; i < l - k; i++) {
//        char c = find(point, k + i);
//        if ( c == '0' && check == 0) {
//            continue;
//        }
//        else { check = 1; }
//        cout << c;
//	}
//    if (check == 0)cout << "0";
//}

//#include<iostream>
//#include<vector>
//#include<algorithm>
//#include<queue>
//using namespace std;
//
//const int maxn = 1e5 + 5;
//int n, m;
//bool vis[maxn];
//vector<int> g[maxn];
//
//void dfs(int u) {
//    vis[u] = true;
//    cout << u << " ";
//    for (auto v : g[u]) {
//        if (!vis[v]) {
//            dfs(v);
//        }
//    }
//}
//void bfs() {
//    queue<int> que;
//    fill(vis + 1, vis + n + 1, false);
//    vis[1] = true;
//    que.push(1);
//    while (!que.empty()) {
//        int u = que.front();
//        que.pop();
//        cout << u << " ";
//        for (auto v : g[u]) {
//            if (!vis[v]) {
//                vis[v] = true;
//                que.push(v);
//            }
//        }
//    }
//}
//
//int main() {
//    cin >> n >> m;
//    while (m--) {
//        int u, v;
//        cin >> u >> v;
//        g[u].push_back(v);
//    }
//    for (int i = 1; i <= n; i++) {
//        sort(g[i].begin(), g[i].end());
//    }
//    dfs(1);
//    cout << endl;
//    bfs();
//    return 0;
//}

//#include <iostream>
//#include <stack>
//#include <vector>
//using namespace std;
//
//int main() {
//    int q;
//    cin >> q;
//    while (q--) {
//        int n;
//        cin >> n;
//        vector<int> pushed(n), popped(n);
//        for (int i = 0; i < n; i++) {
//            cin >> pushed[i];
//            cin >> popped[i];
//        }
//        stack<int> stk;
//        int j = 0;
//        for (int num : pushed) {
//            stk.push(num);
//            while (!stk.empty() && stk.top() == popped[j]) {
//                stk.pop();
//                j++;
//            }
//        }
//
//        cout << (stk.empty() ? "Yes\n" : "No\n");
//    }
//    return 0;
//}

//#include<iostream>
//#include<unordered_map>
//using namespace std;
//
//int main() {
//    unordered_map<int, unordered_map<int, int>> tank;
//    int check, i, j, k, n, q;
//    cin >> n >> q;
//    for (int x = 0; x < q; x++) {
//        cin >> check;
//        if (check == 1) {
//            cin >> i >> j >> k;
//            tank[i][j] = k;
//        }
//        else {
//            cin >> i >> j;
//            cout << tank[i][j] << endl;
//        }
//    }
//}

//#include <iostream>
//#include <queue>
//using namespace std;
//
//struct people {
//    int t, x;
//};
//int num[100005] = { 0 };
//int n, t, k, temp, result = 0;
//int main() {
//    queue<people> q;
//    people p;
//    cin >> n;
//    for (int i = 0; i < n; i++) {
//        cin >> t >> k;
//
//        for (int j = 0; j < k; j++) {
//            cin >> temp;
//            if (num[temp] == 0) {
//                result++;
//            }
//            num[temp]++;
//            q.push({ t, temp });
//        }
//        p = q.front();
//        while (t - p.t >= 86400) {
//            num[p.x]--;
//            if (num[p.x] == 0) {
//                result--;
//            }
//            q.pop();
//            p = q.front();
//        }
//
//        cout << result << endl;
//    }
//}
//

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> max(n + 1);  
    for (int i = 1; i <= n; i++) {
        max[i] = i;
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if (v > max[u]) {
            max[u] = v;
        }
    }
    for (int i = 1; i <= n; i++) {
        cout << max[i] << " ";
    }
    cout << endl;
}



