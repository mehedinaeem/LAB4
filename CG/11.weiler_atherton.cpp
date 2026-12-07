#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

struct Point { double x,y; };
double cross(Point a, Point b, Point c) {
    return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
}
double area(const vector<Point>& p) {
    double s=0;
    for (int i=0;i<(int)p.size();++i)
        s+=p[i].x*p[(i+1)%p.size()].y-p[(i+1)%p.size()].x*p[i].y;
    return s/2;
}
bool inside(Point p,const vector<Point>& poly) {
    bool in=false;
    for (int i=0,j=(int)poly.size()-1;i<(int)poly.size();j=i++)
        if (((poly[i].y>p.y)!=(poly[j].y>p.y)) &&
            p.x<(poly[j].x-poly[i].x)*(p.y-poly[i].y)/(poly[j].y-poly[i].y)+poly[i].x)
            in=!in;
    return in;
}
struct Node { Point p; int next, neighbor; bool intersection, entry, visited; };

int main() {
    int n;
    cout << "Number of subject polygon vertices: "; cin >> n;
    if (n<3) return 1;
    vector<Point> subject(n), clip(4);
    cout << "Enter subject polygon vertices (x y):\n";
    for (Point& p:subject) cin>>p.x>>p.y;
    double xmin,ymin,xmax,ymax;
    cout << "Enter clipping rectangle xmin ymin xmax ymax: ";
    cin >> xmin >> ymin >> xmax >> ymax;
    clip={{xmin,ymin},{xmax,ymin},{xmax,ymax},{xmin,ymax}};
    if (area(subject)<0) reverse(subject.begin(),subject.end());

    vector<Node> s,c;
    vector<vector<pair<double,int>>> si(n),ci(4);
    for (Point p:subject) s.push_back({p,-1,-1,false,false,false});
    for (Point p:clip) c.push_back({p,-1,-1,false,false,false});
    for (int i=0;i<n;++i) {
        Point a=subject[i], b=subject[(i+1)%n];
        for (int j=0;j<4;++j) {
            Point q=clip[j], r=clip[(j+1)%4];
            double den=(b.x-a.x)*(r.y-q.y)-(b.y-a.y)*(r.x-q.x);
            if (fabs(den)<1e-9) continue;
            double t=((q.x-a.x)*(r.y-q.y)-(q.y-a.y)*(r.x-q.x))/den;
            double u=((q.x-a.x)*(b.y-a.y)-(q.y-a.y)*(b.x-a.x))/den;
            if (t<=1e-9 || t>=1-1e-9 || u<=1e-9 || u>=1-1e-9) continue;
            Point p={a.x+t*(b.x-a.x),a.y+t*(b.y-a.y)};
            int sn=(int)s.size(),cn=(int)c.size();
            s.push_back({p,-1,cn,true,false,false});
            c.push_back({p,-1,sn,true,false,false});
            si[i].push_back({t,sn}); ci[j].push_back({u,cn});
        }
    }
    for (int i=0;i<n;++i) {
        sort(si[i].begin(),si[i].end());
        int prev=i;
        for (auto v:si[i]) { s[prev].next=v.second; prev=v.second; }
        s[prev].next=(i+1)%n;
    }
    for (int i=0;i<4;++i) {
        sort(ci[i].begin(),ci[i].end());
        int prev=i;
        for (auto v:ci[i]) { c[prev].next=v.second; prev=v.second; }
        c[prev].next=(i+1)%4;
    }
    int intersections=0;
    for (int i=n;i<(int)s.size();++i) {
        int edge=-1;
        for (int j=0;j<n;++j)
            for (auto v:si[j]) if(v.second==i) edge=j;
        Point end=subject[(edge+1)%n];
        Point test={s[i].p.x+(end.x-s[i].p.x)*1e-5,
                    s[i].p.y+(end.y-s[i].p.y)*1e-5};
        s[i].entry=inside(test,clip);
        c[s[i].neighbor].entry=s[i].entry;
        ++intersections;
    }

    vector<vector<Point>> result;
    if (!intersections) {
        if (inside(subject[0],clip)) result.push_back(subject);
        else if (inside(clip[0],subject)) result.push_back(clip);
    } else {
        for (int start=n;start<(int)s.size();++start) {
            if (!s[start].entry || s[start].visited) continue;
            vector<Point> poly;
            int cur=start; bool onSubject=true; int guard=0;
            while (++guard<10000) {
                if (onSubject && cur==start && guard>1) break;
                Node& listNode=onSubject?s[cur]:c[cur];
                poly.push_back(listNode.p);
                if (listNode.intersection) listNode.visited=true;
                if (onSubject && listNode.intersection && !listNode.entry) {
                    cur=c[listNode.neighbor].next; onSubject=false;
                } else if (!onSubject && listNode.intersection && listNode.entry) {
                    cur=listNode.neighbor; onSubject=true;
                } else cur=listNode.next;
            }
            if (poly.size()>=3) result.push_back(poly);
        }
    }

    int gd=DETECT,gm; initgraph(&gd,&gm,"");
    setcolor(WHITE);
    for (int i=0;i<4;++i) line(clip[i].x,clip[i].y,clip[(i+1)%4].x,clip[(i+1)%4].y);
    setcolor(LIGHTGRAY);
    for (int i=0;i<n;++i) line(subject[i].x,subject[i].y,subject[(i+1)%n].x,subject[(i+1)%n].y);
    setcolor(GREEN);
    for (const auto& poly:result)
        for (int i=0;i<(int)poly.size();++i)
            line(poly[i].x,poly[i].y,poly[(i+1)%poly.size()].x,poly[(i+1)%poly.size()].y);
    if (result.empty()) outtextxy(20,20,(char*)"No clipped polygon");
    getch(); closegraph(); return 0;
}
