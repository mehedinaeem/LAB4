#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

struct Point { int x,y; };
int main() {
    int n;
    cout<<"Number of polygon vertices: "; cin>>n;
    if(n<3) return 1;
    vector<Point> p(n);
    cout<<"Enter vertices (x y):\n";
    for(Point& v:p) cin>>v.x>>v.y;
    int gd=DETECT,gm; initgraph(&gd,&gm,"");
    int ymin=p[0].y,ymax=p[0].y;
    for(Point v:p) { ymin=min(ymin,v.y); ymax=max(ymax,v.y); }
    for(int y=ymin;y<ymax;++y) {
        vector<double> xints;
        for(int i=0;i<n;++i) {
            Point a=p[i],b=p[(i+1)%n];
            if((a.y<=y&&b.y>y)||(b.y<=y&&a.y>y))
                xints.push_back(a.x+(double)(y-a.y)*(b.x-a.x)/(b.y-a.y));
        }
        sort(xints.begin(),xints.end());
        for(int i=0;i+1<(int)xints.size();i+=2)
            for(int x=ceil(xints[i]);x<=floor(xints[i+1]);++x)
                putpixel(x,y,LIGHTBLUE);
    }
    setcolor(WHITE);
    for(int i=0;i<n;++i) line(p[i].x,p[i].y,p[(i+1)%n].x,p[(i+1)%n].y);
    getch(); closegraph(); return 0;
}
