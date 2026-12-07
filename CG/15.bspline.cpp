#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int main() {
    int n;
    cout<<"Number of control points (at least 4): "; cin>>n;
    if(n<4) return 1;
    vector<double> x(n),y(n);
    cout<<"Enter control points (x y):\n";
    for(int i=0;i<n;++i) cin>>x[i]>>y[i];
    int gd=DETECT,gm; initgraph(&gd,&gm,"");
    setcolor(YELLOW);
    for(int i=0;i<n;++i) circle(round(x[i]),round(y[i]),3);
    for(int i=0;i<=n-4;++i) {
        for(double t=0;t<=1.0001;t+=0.005) {
            double t2=t*t,t3=t2*t;
            double b[4]={(1-3*t+3*t2-t3)/6.0,
                         (4-6*t2+3*t3)/6.0,
                         (1+3*t+3*t2-3*t3)/6.0,t3/6.0};
            double px=0,py=0;
            for(int j=0;j<4;++j) { px+=b[j]*x[i+j]; py+=b[j]*y[i+j]; }
            putpixel(round(px),round(py),WHITE);
        }
    }
    getch(); closegraph(); return 0;
}
