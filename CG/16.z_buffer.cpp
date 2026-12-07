#include <graphics.h>
#include <conio.h>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

struct Vertex { double x,y,z; };
vector<vector<double>> zbuf;
void triangle(Vertex a,Vertex b,Vertex c,int color) {
    int minx=max(0,(int)floor(min(a.x,min(b.x,c.x))));
    int maxx=min(getmaxx(),(int)ceil(max(a.x,max(b.x,c.x))));
    int miny=max(0,(int)floor(min(a.y,min(b.y,c.y))));
    int maxy=min(getmaxy(),(int)ceil(max(a.y,max(b.y,c.y))));
    double area=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
    if(fabs(area)<1e-9) return;
    for(int y=miny;y<=maxy;++y) for(int x=minx;x<=maxx;++x) {
        double u=((b.x-x)*(c.y-y)-(b.y-y)*(c.x-x))/area;
        double v=((c.x-x)*(a.y-y)-(c.y-y)*(a.x-x))/area;
        double w=1-u-v;
        if(u>=0&&v>=0&&w>=0) {
            double z=u*a.z+v*b.z+w*c.z;
            if(z>zbuf[y][x]) { zbuf[y][x]=z; putpixel(x,y,color); }
        }
    }
}
int main() {
    int gd=DETECT,gm; initgraph(&gd,&gm,"");
    zbuf.assign(getmaxy()+1,vector<double>(getmaxx()+1,-1e9));
    triangle({120,100,2},{500,120,8},{300,400,5},RED);
    triangle({150,350,9},{480,330,3},{320,80,6},GREEN);
    triangle({200,150,7},{450,200,7},{330,380,7},BLUE);
    getch(); closegraph(); return 0;
}
