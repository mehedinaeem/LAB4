#include <graphics.h>
#include <vector>
#include <algorithm>
using namespace std;

struct Polygon
{
    int x1,y1,x2,y2,z,color;
};

void subdivide(int x1,int y1,int x2,int y2,
               vector<Polygon> p)
{
    if(x1>x2 || y1>y2) return;

    vector<Polygon> pvpl;

    // Construct potentially visible polygon list
    for(Polygon a:p)
    {
        // Disjoint polygon
        if(a.x2<x1 || a.x1>x2 ||
           a.y2<y1 || a.y1>y2)
            continue;

        pvpl.push_back(a);

        // Surrounding polygon
        if(a.x1<=x1 && a.x2>=x2 &&
           a.y1<=y1 && a.y2>=y2)
            break;
    }

    // Empty area
    if(pvpl.empty()) return;

    // One visible polygon
    if(pvpl.size()==1)
    {
        Polygon a=pvpl[0];

        setfillstyle(SOLID_FILL,a.color);

        bar(max(x1,a.x1),max(y1,a.y1),
            min(x2,a.x2),min(y2,a.y2));

        return;
    }

    // Single pixel
    if(x1==x2 && y1==y2)
    {
        putpixel(x1,y1,pvpl[0].color);
        return;
    }

    int mx=(x1+x2)/2;
    int my=(y1+y2)/2;

    // Divide area into four parts
    subdivide(x1,y1,mx,my,pvpl);
    subdivide(mx+1,y1,x2,my,pvpl);
    subdivide(x1,my+1,mx,y2,pvpl);
    subdivide(mx+1,my+1,x2,y2,pvpl);
}

int main()
{
    int gd=DETECT,gm;
    initgraph(&gd,&gm,(char*)"");

    vector<Polygon> p={
        {100,100,350,300,5,RED},
        {200,150,450,350,2,GREEN},
        {150,200,400,400,8,BLUE}
    };

    // Sort by increasing depth
    sort(p.begin(),p.end(),
        [](Polygon a,Polygon b){return a.z<b.z;});

    setbkcolor(BLACK);
    cleardevice();

    subdivide(0,0,getmaxx(),getmaxy(),p);

    getch();
    closegraph();
    return 0;
}