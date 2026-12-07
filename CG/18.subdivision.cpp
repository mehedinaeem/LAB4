#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <vector>
using namespace std;

struct Point { double x,y; };
void draw(const vector<Point>& p,int color) {
    setcolor(color);
    for(int i=0;i<(int)p.size();++i)
        line(p[i].x,p[i].y,p[(i+1)%p.size()].x,p[(i+1)%p.size()].y);
}
int main() {
    int n;
    cout<<"Number of polygon vertices (at least 3): "; cin>>n;
    if(n<3) return 1;
    vector<Point> p(n);
    cout<<"Enter vertices (x y):\n";
    for(Point& v:p) cin>>v.x>>v.y;
    int gd=DETECT,gm; initgraph(&gd,&gm,"");
    draw(p,WHITE);
    int colors[]={GREEN,CYAN,YELLOW,LIGHTGREEN};
    for(int step=0;step<4;++step) {
        vector<Point> q;
        for(int i=0;i<(int)p.size();++i) {
            Point a=p[i],b=p[(i+1)%p.size()];
            q.push_back({0.75*a.x+0.25*b.x,0.75*a.y+0.25*b.y});
            q.push_back({0.25*a.x+0.75*b.x,0.25*a.y+0.75*b.y});
        }
        p=q;
        draw(p,colors[step]);
    }
    getch(); closegraph(); return 0;
}
