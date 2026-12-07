#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <cmath>
using namespace std;

void draw(double x[], double y[], double hx, double hy, int color) {
    double cx = 250, cy = 200, X[3], Y[3];
    for (int i = 0; i < 3; ++i) {
        double u = x[i] - cx, v = y[i] - cy;
        X[i] = cx + u + hx * v;
        Y[i] = cy + v + hy * u;
    }
    setcolor(color);
    for (int i = 0; i < 3; ++i)
        line(round(X[i]), round(Y[i]), round(X[(i+1)%3]), round(Y[(i+1)%3]));
}

int main() {
    double hx, hy;
    cout << "Enter X-shear and Y-shear factors: ";
    cin >> hx >> hy;
    double x[3] = {200, 300, 250}, y[3] = {150, 150, 250};
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    setcolor(WHITE);
    line(200,150,300,150); line(300,150,250,250); line(250,250,200,150);
    draw(x, y, hx, 0, GREEN);
    draw(x, y, 0, hy, CYAN);
    draw(x, y, hx, hy, YELLOW);
    getch();
    closegraph();
    return 0;
}
