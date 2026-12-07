#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

long long choose(int n,int k) {
    long long v=1;
    for(int i=1;i<=k;++i) v=v*(n-i+1)/i;
    return v;
}
int main() {
    int n;
    cout<<"Number of control points (at least 2): "; cin>>n;
    if(n<2) return 1;
    vector<double> x(n),y(n);
    cout<<"Enter control points (x y):\n";
    for(int i=0;i<n;++i) cin>>x[i]>>y[i];
    int gd=DETECT,gm; initgraph(&gd,&gm,"");
    setcolor(YELLOW);
    for(int k=0;k<n;++k) {
        circle(x[k],y[k],3);
        if(k) line(x[k-1],y[k-1],x[k],y[k]);
    }
    for(double t=0;t<=1.0001;t+=0.001) {
        double px=0,py=0;
        for(int i=0;i<n;++i) {
            double b=choose(n-1,i)*pow(t,i)*pow(1-t,n-1-i);
            px+=b*x[i]; py+=b*y[i];
        }
        putpixel(round(px),round(py),WHITE);
    }
    getch(); closegraph(); return 0;
}
