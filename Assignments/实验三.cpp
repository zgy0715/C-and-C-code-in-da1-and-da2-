//#include <iostream>
//#include <complex>
//using namespace std;
//
//class Base {
//public:
//    Base() { cout << "Base-ctor" << endl; }
//    ~Base() { cout << "Base-dtor" << endl; }
//
//    virtual void f(int) { cout << "Base::f(int)" << endl; }
//    virtual void f(double) { cout << "Base::f(double)" << endl; }
//    virtual void g(int i = 10) { cout << "Base::g()" << i << endl; }
//};
//
//class Derived : public Base {
//public:
//    Derived() { cout << "Derived-ctor" << endl; }
//    ~Derived() { cout << "Derived-dtor" << endl; }
//
//    void f(complex<double>) { cout << "Derived::f(complex)" << endl; }
//
//    void g(int i = 20) {
//        cout << "Derived::g(" << i << endl;
//    }
//};
//
//int main() {
//    cout << sizeof(Base) << endl;
//    cout << sizeof(Derived) << endl;
//
//    Base b;
//    Derived d;
//    Base* pb = new Derived;
//
//    b.f(1.0);
//    d.f(1.0);
//    pb->f(1.0);
//
//    b.g();
//    d.g();
//    pb->g();
//
//    delete pb;
//    return 0;
//}
//
//#include   <iostream>   
//using   namespace   std;
//class   Base
//{
//public:
//	Base() :data(count)
//	{
//		cout << "Base-ctor" << endl;
//		++count;
//	}
//	~Base()
//	{
//		cout << "Base-dtor" << endl;
//		--count;
//	}
//	static int count;
//	int data;
//};
//int Base::count;
//class Derived : public Base
//{
//public:
//	Derived() :data(count), data1(data)
//	{
//		cout << "Derived-ctor" << endl;
//		++count;
//	}
//	~Derived()
//	{
//		cout << "Derived-dtor" << endl;
//		--count;
//	}
//	static int count;
//	int data1;
//	int data;
//};
//int Derived::count = 10;
//int main()
//{
//	cout << sizeof(Base) << endl;
//	cout << sizeof(Derived) << endl;
//
//	Base* pb = new Derived[3];
//	cout << pb[2].data << endl;
//	cout << ((static_cast<Derived*>(pb)) + 2)->data1 << endl;
//	delete[] pb;
//
//	cout << Base::count << endl;
//	cout << Derived::count << endl;
//	return 0;
//}


//#include <iostream>
//#include <cstdlib>
//
//using namespace std;
//
//class Fraction {
//private:
//    int numerator;
//    int denominator;
//
//    // 计算最大公约数
//    static int gcd(int a, int b) {
//        while (b != 0) {
//            int temp = b;
//            b = a % b;
//            a = temp;
//        }
//        return a;
//    }
//
//public:
//    // 构造函数，自动约分并处理分母符号
//    Fraction(int num = 0, int denom = 1) {
//        if (denom == 0) {
//            cerr << "Error: Denominator cannot be zero!" << endl;
//            exit(1);
//        }
//        if (denom < 0) {
//            num = -num;
//            denom = -denom;
//        }
//        int common = gcd(abs(num), denom);
//        numerator = num / common;
//        denominator = denom / common;
//    }
//
//    // 赋值运算符重载
//    Fraction& operator=(const Fraction& rhs) {
//        if (this != &rhs) {
//            numerator = rhs.numerator;
//            denominator = rhs.denominator;
//        }
//        return *this;
//    }
//
//    // 加法重载
//    Fraction operator+(const Fraction& rhs) const {
//        int new_num = numerator * rhs.denominator + rhs.numerator * denominator;
//        int new_den = denominator * rhs.denominator;
//        return Fraction(new_num, new_den);
//    }
//
//    // 减法重载
//    Fraction operator-(const Fraction& rhs) const {
//        int new_num = numerator * rhs.denominator - rhs.numerator * denominator;
//        int new_den = denominator * rhs.denominator;
//        return Fraction(new_num, new_den);
//    }
//
//    // 友元乘法、除法声明
//    friend Fraction operator*(const Fraction& a, const Fraction& b);
//    friend Fraction operator/(const Fraction& a, const Fraction& b);
//
//    // 友元输出运算符声明
//    friend ostream& operator<<(ostream& os, const Fraction& f);
//};
//
//// 乘法重载
//Fraction operator*(const Fraction& a, const Fraction& b) {
//    return Fraction(a.numerator * b.numerator, a.denominator * b.denominator);
//}
//
//// 除法重载
//Fraction operator/(const Fraction& a, const Fraction& b) {
//    return Fraction(a.numerator * b.denominator, a.denominator * b.numerator);
//}
//
//// 输出运算符重载
//ostream& operator<<(ostream& os, const Fraction& f) {
//    if (f.denominator == 1) {
//        os << f.numerator;
//    }
//    else {
//        int num = f.numerator;
//        int den = f.denominator;
//        int whole_part = num / den;
//        int remainder = num % den;
//
//        // 调整余数为正
//        if (remainder < 0) {
//            remainder += den;
//            whole_part -= 1;
//        }
//
//        if (whole_part != 0) {
//            os << whole_part;
//            if (remainder != 0) {
//                os << " " << abs(remainder) << "/" << den;
//            }
//        }
//        else {
//            os << num << "/" << den;
//        }
//    }
//    return os;
//}
//
//// 示例测试
//int main() {
//    Fraction a(3, 4), b(2, 5);
//    cout << "a = " << a << endl;       // 3/4
//    cout << "b = " << b << endl;       // 2/5
//
//    Fraction c = a + b;
//    cout << "a + b = " << c << endl;   // 23/20
//
//    Fraction d = a - b;
//    cout << "a - b = " << d << endl;   // 7/20
//
//    Fraction e = a * b;
//    cout << "a * b = " << e << endl;   // 3/10
//
//    Fraction f = a / b;
//    cout << "a / b = " << f << endl;   // 15/8
//
//    Fraction g(6, 3);
//    cout << "g = " << g << endl;       // 2
//
//    Fraction h(-7, 3);
//    cout << "h = " << h << endl;       // -2 1/3
//
//    return 0;
// 
//}


#include<iostream>
using namespace std;

class fenshu {
private:
    int up;
    int down;
 
    int num(int m, int n) {
        while (n != 0) {
            int temp = n;
            n = m % temp;
            m = temp;
        }
        return m;
    }

public:
    fenshu(int u, int d) {
        if (d == 0)
            throw "分母不能为零";
        up = u;
        down = d;
        int number = num(up, down);
        up /= number;
        down /= number;
    }
    fenshu() : up(0), down(1) {}
    fenshu& operator=(const fenshu& p) {
        if (this != &p) {
            up = p.up;
            down = p.down;
        }
        return *this;
    }
    fenshu operator+(const fenshu& p) {
        fenshu temp;
        temp.up = up * p.down + p.up * down;
        temp.down = down * p.down;
        int number = temp.num(temp.up, temp.down);
        temp.up /= number;
        temp.down /= number;
        return temp;
    }
    fenshu operator-(const fenshu& p) {
        fenshu temp;
        temp.up = up * p.down - p.up * down;
        temp.down = down * p.down;
        int number = temp.num(temp.up, temp.down);
        temp.up /= number;
        temp.down /= number;
        return temp;
    }
    friend fenshu operator*(const fenshu& a, const fenshu& b) {
        fenshu temp;
        temp.up = a.up * b.up;
        temp.down = a.down * b.down;
        int number = temp.num(temp.up, temp.down);
        temp.up /= number;
        temp.down /= number;
        return temp;
    }
    friend fenshu operator/(const fenshu& a, const fenshu& b) {
        fenshu temp;
        temp.up = a.up * b.down;
        temp.down = a.down * b.up;
        int number = temp.num(temp.up, temp.down);
        temp.up /= number;
        temp.down /= number;
        return temp;
    }
    void print() {
        if (down == 1) {
            cout << up << endl;
        }
        else {
            cout << up << "/" << down << endl;
        }
    }

};

int main() {
    fenshu num1(2, 3);
    fenshu num2(3, 4);

    fenshu num3 = num1 + num2;
    fenshu num4 = num1 - num2;
    fenshu num5 = num1 * num2;
    fenshu num6 = num1 / num2;
    
    num3.print();
    num4.print(); 
    num5.print(); 
    num6.print();
    return 0;
}