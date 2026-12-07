#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <vector>
using namespace std;

struct Point { double x,y; };
vector<Point> clipEdge(vector<Point> in,int edge,double bound) {
    vector<Point> out;
    if (in.empty()) return out;
    auto inside=[&](Point p) {
        if(edge==0) return p.x>=bound;
        if(edge==1) return p.x<=bound;
        if(edge==2) return p.y>=bound;
        return p.y<=bound;
    };
    auto intersect=[&](Point a,Point b) {
        double t;
        if(edge<2) t=(bound-a.x)/(b.x-a.x);
        else t=(bound-a.y)/(b.y-a.y);
        return Point{a.x+t*(b.x-a.x),a.y+t*(b.y-a.y)};
    };
    Point prev=in.back();
    for(Point cur:in) {
        if(inside(cur)) {
            if(!inside(prev)) out.push_back(intersect(prev,cur));
            out.push_back(cur);
        } else if(inside(prev)) out.push_back(intersect(prev,cur));
        prev=cur;
    }
    return out;
}
int main() {
    int n; double xmin,ymin,xmax,ymax;
    cout<<"Number of polygon vertices: "; cin>>n;
    vector<Point> p(n);
    cout<<"Enter vertices (x y):\n";
    for(Point& v:p) cin>>v.x>>v.y;
    cout<<"Enter clipping window xmin ymin xmax ymax: ";
    cin>>xmin>>ymin>>xmax>>ymax;
    vector<Point> q=p;
    q=clipEdge(q,0,xmin); q=clipEdge(q,1,xmax);
    q=clipEdge(q,2,ymin); q=clipEdge(q,3,ymax);
    int gd=DETECT,gm; initgraph(&gd,&gm,"");
    rectangle(xmin,ymin,xmax,ymax);
    setcolor(LIGHTGRAY);
    for(int i=0;i<n;++i) line(p[i].x,p[i].y,p[(i+1)%n].x,p[(i+1)%n].y);
    setcolor(GREEN);
    for(int i=0;i<(int)q.size();++i) line(q[i].x,q[i].y,q[(i+1)%q.size()].x,q[(i+1)%q.size()].y);
    getch(); closegraph(); return 0;
}
