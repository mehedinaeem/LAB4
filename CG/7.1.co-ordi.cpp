
#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <cmath>
using namespace std;

int ox, oy;

void draw(double x[], double y[], int color)
{
    setcolor(color);
    for(int i=0; i<3; i++)
    {
        int j=(i+1)%3;
        line(ox+x[i], oy-y[i], ox+x[j], oy-y[j]);
    }
}

int main()
{
    double x[]={40,140,90}, y[]={40,40,120};
    double X[3], Y[3], a, b;
    int ch;

    cout<<"Which coordinate transformation do you want?\n";
    cout<<"1. Translation\n2. Scaling\n";
    cout<<"3. Rotation\n4. Reflection\n";
    cout<<"Enter choice: ";
    cin>>ch;

    switch(ch)
    {
    case 1:
        cout<<"Enter tx ty: ";
        cin>>a>>b;
        break;

    case 2:
        cout<<"Enter sx sy: ";
        cin>>a>>b;
        if(a==0 || b==0) return 1;
        break;

    case 3:
        cout<<"Enter angle: ";
        cin>>a;
        a=a*3.14159265/180;
        break;

    case 4:
        cout<<"1. X-axis\n2. Y-axis\n3. Origin\n";
        cin>>a;
        if(a!=1 && a!=2 && a!=3) return 1;
        break;

    default:
        return 1;
    }

    for(int i=0; i<3; i++)
    {
        switch(ch)
        {
        case 1:
            X[i]=x[i]-a;
            Y[i]=y[i]-b;
            break;

        case 2:
            X[i]=x[i]/a;
            Y[i]=y[i]/b;
            break;

        case 3:
            X[i]=x[i]*cos(a)+y[i]*sin(a);
            Y[i]=-x[i]*sin(a)+y[i]*cos(a);
            break;

        case 4:
            X[i]=(a==1)?x[i]:-x[i];
            Y[i]=(a==2)?y[i]:-y[i];
            break;
        }
    }

    int gd=DETECT, gm;
    initgraph(&gd,&gm,(char*)"");

    ox=getmaxx()/2;
    oy=getmaxy()/2;

    setcolor(DARKGRAY);
    line(0,oy,getmaxx(),oy);
    line(ox,0,ox,getmaxy());

    draw(x,y,WHITE);
    draw(X,Y,GREEN);

    getch();
    closegraph();
    return 0;
}
