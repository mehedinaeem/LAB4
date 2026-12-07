#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <cmath>
using namespace std;

void eightPoints(int cx, int cy, int x, int y, int color) {
    putpixel(cx + x, cy + y, color); putpixel(cx - x, cy + y, color);
    putpixel(cx + x, cy - y, color); putpixel(cx - x, cy - y, color);
    putpixel(cx + y, cy + x, color); putpixel(cx - y, cy + x, color);
    putpixel(cx + y, cy - x, color); putpixel(cx - y, cy - x, color);
}

int main() {
    int r;
    cout << "Enter radius (maximum about 100): ";
    cin >> r;
    if (r <= 0) return 1;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    int cy = getmaxy() / 2;
    int centers[] = {getmaxx() / 4, getmaxx() / 2, 3 * getmaxx() / 4};
    outtextxy(centers[0] - 45, 20, (char*)"Symmetric point");
    outtextxy(centers[1] - 50, 20, (char*)"Second-order");
    outtextxy(centers[2] - 35, 20, (char*)"Trigonometric");

    for (int x = 0; x <= r; ++x) {
        int y = int(sqrt(double(r) * r - x * x) + 0.5);
        if (x > y) break;
        eightPoints(centers[0], cy, x, y, WHITE);
    }
    for (int x = 0; x <= r; ++x) {
        int y = int(sqrt(double(r) * r - x * x) + 0.5);
        eightPoints(centers[1], cy, x, y, GREEN);
    }
    for (double a = 0; a <= 3.141592653589793 / 4; a += 1.0 / r)
        eightPoints(centers[2], cy, int(r * cos(a) + 0.5),
                    int(r * sin(a) + 0.5), YELLOW);

    getch();
    closegraph();
    return 0;
}
