#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <cmath>
using namespace std;

void drawTriangle(double x[], double y[], int color) {
    setcolor(color);
    for (int i = 0; i < 3; ++i)
        line(round(x[i]), round(y[i]), round(x[(i+1)%3]), round(y[(i+1)%3]));
}

int main() {
    double x[3], y[3], tx, ty, sx, sy, angle;
    cout << "Enter triangle vertices (x y), one per line:\n";
    for (int i = 0; i < 3; ++i) cin >> x[i] >> y[i];
    cout << "Enter translation tx ty, scaling sx sy, rotation angle (degrees): ";
    cin >> tx >> ty >> sx >> sy >> angle;
    double originalX[3], originalY[3];
    for (int i = 0; i < 3; ++i) { originalX[i] = x[i]; originalY[i] = y[i]; }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    drawTriangle(originalX, originalY, WHITE);
    double a = angle * 3.141592653589793 / 180.0;
    double c = cos(a), s = sin(a);
    for (int i = 0; i < 3; ++i) {
        double u = x[i] * sx, v = y[i] * sy;
        x[i] = u * c - v * s + tx;
        y[i] = u * s + v * c + ty;
    }
    drawTriangle(x, y, GREEN);
    getch();
    closegraph();
    return 0;
}
