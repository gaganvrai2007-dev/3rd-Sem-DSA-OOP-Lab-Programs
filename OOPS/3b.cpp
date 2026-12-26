#include<iostream>
using namespace std;
class cube{
    public:
    int s, v, a;
    void read(){
        cout<<"Enter the side of cube: ";
        cin>>a;
    }
    void volume(){
        v = a*a*a;
        cout<<"\nVolume of cube: "<<v;
    }
    void area(){
        s = 6*a*a;
        cout<<"\nArea of cube: "<<s;
    }
};

int main(){
    cube c1 ,c2,c3;
    c1.read();
    c2.read();
    c3.read();
    c1.volume();
    c2.volume();    
    c3.volume();
    c1.area();
    c2.area();
    c3.area();  
    return 0;
}