#include <graphics.h>
#include <conio.h>
#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int x1, y1, x2, y2;
    cout << "Enter x1 y1 x2 y2: ";
    cin >> x1 >> y1 >> x2 >> y2;

    int steps = max(abs(x2 - x1), abs(y2 - y1));
    double x = x1, y = y1;
    double dx = steps ? double(x2 - x1) / steps : 0;
    double dy = steps ? double(y2 - y1) / steps : 0;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    initwindow(getmaxwidth(), getmaxheight(), "DDA Line Drawing");
    for (int i = 0; i <= steps; ++i) {
        putpixel(round(x), round(y), WHITE);
        cout << "(" << round(x) << ", " << round(y) << ")" << endl;
        x += dx;
        y += dy;
    }
    getch();
    closegraph();
    return 0;
}
