#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <cmath>
using namespace std;

int main() {
    double x[3], y[3], tx, ty, sx, sy, angle;
    cout << "Enter three vertices (x y), one per line:\n";
    for (int i = 0; i < 3; ++i) cin >> x[i] >> y[i];
    cout << "Enter tx ty sx sy and rotation angle (degrees): ";
    cin >> tx >> ty >> sx >> sy >> angle;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    double a = angle * 3.141592653589793 / 180.0, c = cos(a), s = sin(a);
    for (int i = 0; i < 3; ++i) {
        double p[3] = {x[i], y[i], 1};
        double m[3][3] = {{sx*c, -sy*s, tx}, {sx*s, sy*c, ty}, {0, 0, 1}};
        x[i] = m[0][0]*p[0] + m[0][1]*p[1] + m[0][2]*p[2];
        y[i] = m[1][0]*p[0] + m[1][1]*p[1] + m[1][2]*p[2];
    }
    setcolor(GREEN);
    for (int i = 0; i < 3; ++i)
        line(round(x[i]), round(y[i]), round(x[(i+1)%3]), round(y[(i+1)%3]));
    getch();
    closegraph();
    return 0;
}
