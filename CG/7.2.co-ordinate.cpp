#include <graphics.h>
#include <iostream>
#include <cmath>
using namespace std;

int ox,oy;

void drawLine(double x,double y,double X,double Y)
{
    line(ox+x,oy-y,ox+X,oy-Y);
}

int main()
{
    double x[]={40,140,90},y[]={40,40,120};
    double tx=0,ty=0,sx=1,sy=1,a=0;
    int ch,k;

    cout<<"1. Translation\n2. Scaling\n";
    cout<<"3. Rotation\n4. Reflection\n";
    cin>>ch;

    switch(ch)
    {
        case 1: cin>>tx>>ty; break;
        case 2: cin>>sx>>sy; break;
        case 3: cin>>a; a*=3.14159265/180; break;
        case 4:
            cout<<"1. X-axis  2. Y-axis  3. Origin\n";
            cin>>k;
            if(k<1 || k>3) return 1;
            if(k!=1) sx=-1;
            if(k!=2) sy=-1;
            break;
        default: return 1;
    }

    if(sx==0 || sy==0) return 1;

    int gd=DETECT,gm;
    initgraph(&gd,&gm,(char*)"");

    ox=getmaxx()/2;
    oy=getmaxy()/2;

    double c=cos(a),s=sin(a);

    // Original axes
    setcolor(DARKGRAY);
    drawLine(-300,0,300,0);
    drawLine(0,-300,0,300);

    // Fixed triangle
    setcolor(WHITE);
    for(int i=0;i<3;i++)
        drawLine(x[i],y[i],x[(i+1)%3],y[(i+1)%3]);

    // New coordinate axes
    setcolor(GREEN);
    drawLine(tx-200*c,ty-200*s,tx+200*c,ty+200*s);
    drawLine(tx+200*s,ty-200*c,tx-200*s,ty+200*c);

    // New unit marks
    for(int i=-5;i<=5;i++)
    {
        circle(ox+tx+i*20*sx*c,
               oy-ty-i*20*sx*s,2);

        circle(ox+tx-i*20*sy*s,
               oy-ty-i*20*sy*c,2);
    }

    outtextxy(ox+tx+180*c*(sx>0?1:-1),
              oy-ty-180*s*(sx>0?1:-1),(char*)"X'");

    outtextxy(ox+tx-180*s*(sy>0?1:-1),
              oy-ty-180*c*(sy>0?1:-1),(char*)"Y'");

    // New coordinates
    for(int i=0;i<3;i++)
    {
        double u=x[i]-tx,v=y[i]-ty;
        double X=(u*c+v*s)/sx;
        double Y=(-u*s+v*c)/sy;
        cout<<"("<<X<<","<<Y<<")\n";
    }

    getch();
    closegraph();
    return 0;
}