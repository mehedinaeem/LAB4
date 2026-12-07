#include <graphics.h>
#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main()
{
    int x1, y1, x2, y2;
    cout << "Enter x1 y1 x2 y2: ";
    cin >> x1 >> y1 >> x2 >> y2;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    int dx = x2-x1, dy = y2-y1;
    int steps = max(abs(dx), abs(dy));

    // Direct Line Equation
    for(int i=0; i<=steps; i++)
    {
        double t = steps ? (double)i/steps : 0;
        putpixel(round(x1+t*dx),
                 round(y1+t*dy), WHITE);
    }

    // DDA Algorithm
    double x=x1, y=y1;
    double xi=steps ? (double)dx/steps : 0;
    double yi=steps ? (double)dy/steps : 0;

    for(int i=0; i<=steps; i++)
    {
        putpixel(round(x), round(y)+100, YELLOW);
        x += xi;
        y += yi;
    }

    getch();
    closegraph();
    return 0;
}
