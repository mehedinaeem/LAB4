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
    int x = 0, y = r, p = 1 - r;
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    while (x <= y) {
        plot8(xc, yc, x, y);
        ++x;
        if (p < 0) p += 2 * x + 1;
        else { --y; p += 2 * (x - y) + 1; }
    }
    getch();
    closegraph();
    return 0;
}
