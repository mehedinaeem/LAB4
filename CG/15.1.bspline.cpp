#include <graphics.h>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int main()
{
    int n,x0,h;
    cout<<"Enter number of points: ";
    cin>>n;

    if(n<3) return 1;

    cout<<"Enter starting X and spacing: ";
    cin>>x0>>h;

    if(h<=0) return 1;

    vector<double> y(n),c(n),a(n),b(n);

    cout<<"Enter Y values: ";
    for(int i=0;i<n;i++) cin>>y[i];

    c[0]=y[0];
    c[n-1]=y[n-1];

    // Solve interpolation equations
    for(int i=1;i<n-1;i++)
    {
        double d=4-a[i-1];
        double v=6*y[i];

        if(i==1) v-=c[0];
        else v-=b[i-1];

        if(i==n-2) v-=c[n-1];

        a[i]=1/d;
        b[i]=v/d;
    }

    c[n-2]=b[n-2];

    for(int i=n-3;i>=1;i--)
        c[i]=b[i]-a[i]*c[i+1];

    int gd=DETECT,gm;
    initgraph(&gd,&gm,(char*)"");

    setcolor(YELLOW);
    for(int i=0;i<n;i++)
        circle(x0+i*h,y[i],3);

    // B-spline interpolation
    for(int i=0;i<n-1;i++)
    {
        double p0=(i==0)?2*c[0]-c[1]:c[i-1];
        double p1=c[i],p2=c[i+1];
        double p3=(i==n-2)?2*c[n-1]-c[n-2]:c[i+2];

        for(double t=0;t<=1.0001;t+=0.001)
        {
            double t2=t*t,t3=t2*t;

            double Y=((1-3*t+3*t2-t3)*p0
                    +(4-6*t2+3*t3)*p1
                    +(1+3*t+3*t2-3*t3)*p2
                    +t3*p3)/6;

            putpixel(round(x0+(i+t)*h),
                     round(Y),WHITE);
        }
    }

    getch();
    closegraph();
    return 0;
}