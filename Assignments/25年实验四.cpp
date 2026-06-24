//#include<iostream>
//#include<fstream>
//using namespace std;
//int main() {
//	char ch;
//	int i = 0;
//	ifstream file;
//	file.open("xyz.txt", ios::in);
//	if (!file) {
//		cout << "xyz.txt cannot open" << endl;
//		abort();
//	}
//	while (!file.eof()) {
//		file.get(ch);
//		i++;
//	}
//	cout << "文件字符个数：" << i << endl;
//	file.close();
//	return 0;
//}

//#include <iostream>
//using namespace std;
//
//template <class Type1, class Type2>
//class myclass {
//public:
//    myclass(Type1 a, Type2 b) {
//        i = a;
//        j = b;
//    }
//    void show() {
//        cout << i << ' ' << j << '\n';
//    }
//private:
//    Type1 i;
//    Type2 j;
//};
//
//int main() {
//    myclass<int, double> ob1(10, 0.23);
//    myclass<char,const char*> ob2('x', "This is a test");
//    ob1.show();
//    ob2.show();
//    return 0;
//}
//#include<iostream>
//template<class t>
//class stack {
//
//public:
//	stack(int sz) {
//		v = p = new t[size = sz];
//	}
//	~stack() {
//		delete[]v;
//	}
//	void push(t x) {
//		*p++ = x;
//	}
//	t pop() {
//		return *--p;
//	}
//	int siz()const {
//		return (p - v);
//	}
//private:
//	t* v;
//	t* p;
//	int size;
//};
//int main() {
//	stack<int> ast(5);
//	ast.push(10);
//}

//#include<iostream>
//using namespace std;
//
//template <typename T>
//T MIN(T a, T b, T c) {
//	T Min = a;
//	if (Min > b) { Min = b; }
//	if (Min > c) { Min = c; }
//	return Min;
//}
//int main() { 
//	cout << MIN(10, 5, 3) << endl; 
//	cout << MIN(10.0, 5.0, 3.0) << endl; 
//	cout << MIN('a', 'b', 'c') << endl;
//	return 0;
//}
//#include <iostream>  
//using namespace std;
//
//template <typename T>
//T MIN(T a, T b, T c) {
//    T Min = a;
//    if (Min > b) { Min = b; }
//    if (Min > c) { Min = c; }
//    return Min;
//}
//
//int main() {
//    cout << MIN(10, 5, 3) << endl;
//    cout << MIN(10.0, 5.0, 3.0) << endl;
//    cout << MIN('a', 'b', 'c') << endl;
//    return 0;
//}
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

template<class T>
class Array {
private:
    T* array;
    int size;
public:
    Array(int size) : size(size) {
        array = new T[size];
    }
    ~Array() {
        delete[] array;
    }
    void setarray() {
        cout << "输入数组：" << endl;
        for (int i = 0; i < size; i++) {
            cin >> array[i];
        }
    }
    void setfile(const string& filename) {
        ofstream file(filename);
        if (!file) {
            cout << "打开文件失败" << endl;
        }
        else {
            for (int i = 0; i < size; i++) {
                file << array[i] << endl;
            }
        }
        file.close();
    }
    T findmax() {
        if (size == 0) {
            cout << "数组为空，无法找到最大值" << endl;
        }
        T max = array[0];
        for (int i = 1; i < size; i++) {
            if (array[i] > max) {
                max = array[i];
            }
        }
        return max;
    }

};

int main() {
    Array<int> ARRAY(3);
    ARRAY.setarray();
    ARRAY.setfile("data.txt");
    cout << "最大值: " << ARRAY.findmax() << endl;
    return 0;
}