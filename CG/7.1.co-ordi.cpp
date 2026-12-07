#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <cmath>
using namespace std;

int ox, oy;

void L(double x1,double y1,double x2,double y2)
{
    line(ox+round(x1),oy-round(y1),
         ox+round(x2),oy-round(y2));
}

void axes(double tx,double ty,double sx,double sy,
          double a,int color,bool transformed)
{
    setcolor(color);

    double c=cos(a),s=sin(a);

    double ux=sx*c, uy=sx*s;
    double vx=-sy*s, vy=sy*c;

    double u=hypot(ux,uy),v=hypot(vx,vy);

    // X and Y axes
    L(tx-200*ux/u,ty-200*uy/u,
      tx+200*ux/u,ty+200*uy/u);

    L(tx-200*vx/v,ty-200*vy/v,
      tx+200*vx/v,ty+200*vy/v);

    // Axis labels
    outtextxy(ox+tx+210*ux/u,oy-ty-210*uy/u,
              transformed?(char*)"X'":(char*)"X");

    outtextxy(ox+tx+210*vx/v,oy-ty-210*vy/v,
              transformed?(char*)"Y'":(char*)"Y");

    // Tick marks showing coordinate units
    for(int i=-4;i<=4;i++)
    {
        double x=tx+i*40*ux;
        double y=ty+i*40*uy;

        L(x-4*uy/u,y+4*ux/u,
          x+4*uy/u,y-4*ux/u);

        x=tx+i*40*vx;
        y=ty+i*40*vy;

        L(x-4*vy/v,y+4*vx/v,
          x+4*vy/v,y-4*vx/v);
    }

    // Positive axis direction
    L(tx+200*ux/u,ty+200*uy/u,
      tx+190*ux/u+5*uy/u,ty+190*uy/u-5*ux/u);

    L(tx+200*ux/u,ty+200*uy/u,
      tx+190*ux/u-5*uy/u,ty+190*uy/u+5*ux/u);

    L(tx+200*vx/v,ty+200*vy/v,
      tx+190*vx/v+5*vy/v,ty+190*vy/v-5*vx/v);

    L(tx+200*vx/v,ty+200*vy/v,
      tx+190*vx/v-5*vy/v,ty+190*vy/v+5*vx/v);
}

int main()
{
    int ch,k;
    double tx=0,ty=0,sx=1,sy=1,a=0;

    cout<<"Which coordinate transformation do you want?\n";
    cout<<"1. Translation\n2. Scaling\n";
    cout<<"3. Rotation\n4. Mirror Reflection\n";
    cout<<"Enter choice: ";
    cin>>ch;

    switch(ch)
    {
    case 1:
        cout<<"Enter tx ty: ";
        cin>>tx>>ty;
        break;

    case 2:
        cout<<"Enter sx sy: ";
        cin>>sx>>sy;
        if(sx<=0 || sy<=0) return 1;
        break;

    case 3:
        cout<<"Enter angle: ";
        cin>>a;
        a=a*3.14159265/180;
        break;

    case 4:
        cout<<"1. X-axis\n2. Y-axis\n";
        cin>>k;
        if(k==1) sy=-1;
        else if(k==2) sx=-1;
        else return 1;
        break;

    default:
        return 1;
    }

    int gd=DETECT,gm;
    initgraph(&gd,&gm,(char*)"");

    ox=getmaxx()/2;
    oy=getmaxy()/2;

    // Original coordinate system
    axes(0,0,1,1,0,DARKGRAY,false);

    // Transformed coordinate system
    axes(tx,ty,sx,sy,a,GREEN,true);

    // Fixed triangle
    setcolor(WHITE);
    L(40,40,140,40);
    L(140,40,90,120);
    L(90,120,40,40);

    getch();
    closegraph();
    return 0;
}
