#include <graphics.h>
#include <conio.h>
#include <iostream>
using namespace std;

void plot8(int xc, int yc, int x, int y) {
    putpixel(xc+x, yc+y, WHITE); putpixel(xc-x, yc+y, WHITE);
    putpixel(xc+x, yc-y, WHITE); putpixel(xc-x, yc-y, WHITE);
    putpixel(xc+y, yc+x, WHITE); putpixel(xc-y, yc+x, WHITE);
    putpixel(xc+y, yc-x, WHITE); putpixel(xc-y, yc-x, WHITE);
}

int main() {
    int xc, yc, r;
    cout << "Enter center x y and radius: ";
    cin >> xc >> yc >> r;
    int x = 0, y = r, d = 3 - 2 * r;
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    while (x <= y) {
        plot8(xc, yc, x, y);
        if (d < 0) d += 4 * x + 6;
        else { d += 4 * (x - y) + 10; --y; }
        ++x;
    }
    getch();
    closegraph();
    return 0;
}
