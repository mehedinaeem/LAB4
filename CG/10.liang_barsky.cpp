#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    double x1,y1,x2,y2,xmin,ymin,xmax,ymax;
    cout << "Enter line endpoints x1 y1 x2 y2: "; cin >> x1>>y1>>x2>>y2;
    cout << "Enter clipping window xmin ymin xmax ymax: ";
    cin >> xmin>>ymin>>xmax>>ymax;
    double ax=x1,ay=y1,bx=x2,by=y2, dx=x2-x1,dy=y2-y1;
    double p[4]={-dx,dx,-dy,dy}, q[4]={x1-xmin,xmax-x1,y1-ymin,ymax-y1};
    double u1=0,u2=1;
    bool accept=true;
    for (int i=0;i<4;++i) {
        if (p[i]==0 && q[i]<0) { accept=false; break; }
        if (p[i]<0) u1=max(u1,q[i]/p[i]);
        else if (p[i]>0) u2=min(u2,q[i]/p[i]);
    }
    if (u1>u2) accept=false;
    int gd=DETECT,gm; initgraph(&gd,&gm,"");
    rectangle(xmin,ymin,xmax,ymax);
    setcolor(RED); line(ax,ay,bx,by);
    if (accept) {
        setcolor(GREEN);
        line(ax+u1*dx,ay+u1*dy,ax+u2*dx,ay+u2*dy);
    } else outtextxy(20,20,(char*)"Line is outside the window");
    getch(); closegraph(); return 0;
}
