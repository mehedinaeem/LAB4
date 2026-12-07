#include <graphics.h>
#include <conio.h>
#include <iostream>
using namespace std;

const int LEFT=1, RIGHT=2, BOTTOM=4, TOP=8;
int code(double x, double y, double xmin, double ymin, double xmax, double ymax) {
    int c=0;
    if (x<xmin) c|=LEFT; else if (x>xmax) c|=RIGHT;
    if (y<ymin) c|=BOTTOM; else if (y>ymax) c|=TOP;
    return c;
}

int main() {
    double x1,y1,x2,y2,xmin,ymin,xmax,ymax;
    cout << "Enter line endpoints x1 y1 x2 y2: "; cin >> x1>>y1>>x2>>y2;
    cout << "Enter clipping window xmin ymin xmax ymax: ";
    cin >> xmin>>ymin>>xmax>>ymax;
    double ax=x1, ay=y1, bx=x2, by=y2;
    int c1=code(x1,y1,xmin,ymin,xmax,ymax), c2=code(x2,y2,xmin,ymin,xmax,ymax);
    bool accept=false;
    while (true) {
        if (!(c1|c2)) { accept=true; break; }
        if (c1&c2) break;
        int out=c1?c1:c2;
        double x,y;
        if (out&TOP) { x=x1+(x2-x1)*(ymax-y1)/(y2-y1); y=ymax; }
        else if (out&BOTTOM) { x=x1+(x2-x1)*(ymin-y1)/(y2-y1); y=ymin; }
        else if (out&RIGHT) { y=y1+(y2-y1)*(xmax-x1)/(x2-x1); x=xmax; }
        else { y=y1+(y2-y1)*(xmin-x1)/(x2-x1); x=xmin; }
        if (out==c1) { x1=x; y1=y; c1=code(x1,y1,xmin,ymin,xmax,ymax); }
        else { x2=x; y2=y; c2=code(x2,y2,xmin,ymin,xmax,ymax); }
    }

    int gd=DETECT, gm; initgraph(&gd,&gm,"");
    rectangle(xmin,ymin,xmax,ymax);
    setcolor(RED); line(ax,ay,bx,by);
    if (accept) { setcolor(GREEN); line(x1,y1,x2,y2); }
    else outtextxy(20,20,(char*)"Line is outside the window");
    getch(); closegraph(); return 0;
}
