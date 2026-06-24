#include<iostream>
#include<cmath>
using namespace std;
class cirle{
private:
float radius;
public:
cirle(float r){
radius=r;}
float chang(){
   return 2*M_PI*radius;
}
float area(){
   return M_PI*radius*radius;
}
};
int main(){
cirle c(5);
cout<<"chang="<<c.chang()<<endl;
cout<<"area="<<c.area()<<endl;
}