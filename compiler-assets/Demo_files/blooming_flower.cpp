#include <graphics.h>
#include <conio.h>
#include <dos.h>
#include <math.h>

#define PI 3.14159265f
#define POT_Y 400
#define GROUND_Y 400
#define STEM_H 150
#define BRANCH_RISE 70
#define BRANCH_SPREAD 90
#define PETAL_LEN 30
#define PETAL_W 10

void rotatePt(int x, int y, float ang, int ox, int oy, int *rx, int *ry)
{
    float c, s;
    c = (float)cos(ang);
    s = (float)sin(ang);
    *rx = ox + (int)(x * c - y * s);
    *ry = oy + (int)(x * s + y * c);
}

void drawSky(void)
{
    int mx, band;
    mx = getmaxx();
    band = GROUND_Y / 3;

    setfillstyle(SOLID_FILL, LIGHTBLUE);
    setcolor(LIGHTBLUE);
    bar(0, 0, mx, band);

    setfillstyle(SOLID_FILL, LIGHTCYAN);
    setcolor(LIGHTCYAN);
    bar(0, band, mx, band * 2);

    setfillstyle(SOLID_FILL, CYAN);
    setcolor(CYAN);
    bar(0, band * 2, mx, GROUND_Y);
}

void drawGround(void)
{
    int mx, my, x;
    mx = getmaxx();
    my = getmaxy();

    setfillstyle(SOLID_FILL, LIGHTGREEN);
    setcolor(LIGHTGREEN);
    bar(0, GROUND_Y, mx, GROUND_Y + 20);

    setfillstyle(SOLID_FILL, GREEN);
    setcolor(GREEN);
    bar(0, GROUND_Y + 20, mx, my);

    setcolor(DARKGRAY);
    for (x = 0; x < mx; x += 14) {
        line(x, GROUND_Y + 25 + (x % 3) * 4, x + 3, GROUND_Y + 15 + (x % 3) * 4);
    }
}

void drawPot(int cx)
{
    int pot[10];

    pot[0] = cx - 40; pot[1] = POT_Y;
    pot[2] = cx + 40; pot[3] = POT_Y;
    pot[4] = cx + 30; pot[5] = POT_Y + 50;
    pot[6] = cx - 30; pot[7] = POT_Y + 50;
    pot[8] = cx - 40; pot[9] = POT_Y;

    setfillstyle(SOLID_FILL, LIGHTGRAY);
    setcolor(LIGHTGRAY);
    fillellipse(cx, GROUND_Y + 40, 46, 10);

    setfillstyle(SOLID_FILL, BROWN);
    setcolor(BROWN);
    fillpoly(5, pot);

    setcolor(DARKGRAY);
    line(cx - 38, POT_Y + 4, cx - 29, POT_Y + 46);

    setfillstyle(SOLID_FILL, DARKGRAY);
    setcolor(DARKGRAY);
    bar(cx - 45, POT_Y - 8, cx + 45, POT_Y);

    setcolor(LIGHTGRAY);
    line(cx - 44, POT_Y - 8, cx + 44, POT_Y - 8);
}

#define LEAF_LEN 38
#define LEAF_W 16

void drawLeaf(int x, int y, int side)
{
    int outer[16], inner[16];
    int lx[8], ly[8];
    float ang, k;
    int i, rx, ry, tipx, tipy;

    /* local outline: base (0,0) up to tip (0,-LEAF_LEN), bulging out to
       +/-LEAF_W around the middle - a smooth tapered leaf, not a kite */
    lx[0] = 0;                    ly[0] = 0;
    lx[1] = -LEAF_W / 2;          ly[1] = -(LEAF_LEN * 15) / 100;
    lx[2] = -LEAF_W;              ly[2] = -(LEAF_LEN * 45) / 100;
    lx[3] = -(LEAF_W * 35) / 100; ly[3] = -(LEAF_LEN * 80) / 100;
    lx[4] = 0;                    ly[4] = -LEAF_LEN;
    lx[5] = (LEAF_W * 35) / 100;  ly[5] = -(LEAF_LEN * 80) / 100;
    lx[6] = LEAF_W;               ly[6] = -(LEAF_LEN * 45) / 100;
    lx[7] = LEAF_W / 2;           ly[7] = -(LEAF_LEN * 15) / 100;

    ang = side * 1.15f; /* tilt leaf outward and slightly upward from stem */

    for (i = 0; i < 8; i++) {
        rotatePt(lx[i], ly[i], ang, x, y, &rx, &ry);
        outer[i * 2] = rx;
        outer[i * 2 + 1] = ry;
    }
    setfillstyle(SOLID_FILL, GREEN);
    setcolor(GREEN);
    fillpoly(8, outer);

    /* inner highlight strip, scaled toward the vein - gives the leaf a
       shaded, curved look instead of a flat single-color fill */
    k = 0.55f;
    for (i = 0; i < 8; i++) {
        rotatePt((int)(lx[i] * k), ly[i], ang, x, y, &rx, &ry);
        inner[i * 2] = rx;
        inner[i * 2 + 1] = ry;
    }
    setfillstyle(SOLID_FILL, LIGHTGREEN);
    setcolor(LIGHTGREEN);
    fillpoly(8, inner);

    rotatePt(0, -LEAF_LEN, ang, x, y, &tipx, &tipy);
    setcolor(GREEN);
    line(x, y, tipx, tipy);
}

void drawLilyPetal(int cx, int cy, float ang)
{
    int base[12];
    int px[6] = {0, -4, -PETAL_W, 0, PETAL_W, 4};
    int py[6] = {-4, -12, -(PETAL_LEN * 3) / 5, -PETAL_LEN, -(PETAL_LEN * 3) / 5, -12};
    int i, rx, ry, tipx, tipy;

    for (i = 0; i < 6; i++) {
        rotatePt(px[i], py[i], ang, cx, cy, &rx, &ry);
        base[i * 2] = rx;
        base[i * 2 + 1] = ry;
    }
    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);
    fillpoly(6, base);

    /* faint crease down the middle - real lily petals have this rib,
       and it reads as shading even in flat white */
    rotatePt(0, -PETAL_LEN, ang, cx, cy, &tipx, &tipy);
    setcolor(LIGHTGRAY);
    line(cx, cy - 2, tipx, tipy);
}

void drawLilyCenter(int cx, int cy)
{
    int i, ex, ey;
    float ang;

    setcolor(BROWN);
    for (i = 0; i < 5; i++) {
        ang = i * (2 * PI / 5);
        ex = cx + (int)(10 * cos(ang));
        ey = cy + (int)(10 * sin(ang));
        line(cx, cy, ex, ey);
        setfillstyle(SOLID_FILL, RED);
        setcolor(RED);
        fillellipse(ex, ey, 2, 2);
        setcolor(BROWN);
    }

    setfillstyle(SOLID_FILL, YELLOW);
    setcolor(YELLOW);
    fillellipse(cx, cy, 6, 6);
}

void drawLily(int cx, int cy)
{
    int i;
    float ang;

    for (i = 0; i < 6; i++) {
        ang = i * (2 * PI / 6);
        drawLilyPetal(cx, cy, ang);
    }
    drawLilyCenter(cx, cy);
}

void growBranch(int sx, int sy, int dir, int *ex, int *ey)
{
    int steps = 18;
    int i, px, py, nx, ny;
    int ctrlX, ctrlY, endX, endY;
    float t;

    ctrlX = sx + dir * (BRANCH_SPREAD / 2);
    ctrlY = sy - (BRANCH_RISE / 2) - 10;
    endX  = sx + dir * BRANCH_SPREAD;
    endY  = sy - BRANCH_RISE;

    px = sx;
    py = sy;

    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    for (i = 1; i <= steps; i++) {
        t = (float)i / steps;
        nx = (int)((1 - t) * (1 - t) * sx + 2 * (1 - t) * t * ctrlX + t * t * endX);
        ny = (int)((1 - t) * (1 - t) * sy + 2 * (1 - t) * t * ctrlY + t * t * endY);

        setcolor(GREEN);
        line(px, py, nx, ny);
        setcolor(LIGHTGREEN);
        line(px - 1, py, nx - 1, ny);

        px = nx;
        py = ny;
        delay(25);
    }
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);

    *ex = endX;
    *ey = endY;
}

int main(void)
{
    int gd = DETECT, gm;
    int cx = 300;
    int h;
    int leafSide = -1;
    int topY;
    int leftX, leftY, rightX, rightY;

    initgraph(&gd, &gm, "C:\\TURBOC3\\BGI"); /* adjust BGI driver path to match your setup */

    drawSky();
    drawGround();
    drawPot(cx);

    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    for (h = 0; h <= STEM_H; h += 3) {
        setcolor(GREEN);
        line(cx, POT_Y, cx, POT_Y - h);
        setcolor(LIGHTGREEN);
        line(cx - 1, POT_Y, cx - 1, POT_Y - h);

        if (h % 36 == 0 && h > 0) {
            drawLeaf(cx, POT_Y - h, leafSide);
            leafSide = -leafSide;
        }
        delay(20);
    }
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);

    topY = POT_Y - STEM_H;

    growBranch(cx, topY, -1, &leftX, &leftY);
    growBranch(cx, topY, 1, &rightX, &rightY);

    drawLeaf(cx, topY - 4, -1);
    drawLeaf(cx, topY - 4, 1);

    drawLily(leftX, leftY);
    drawLily(rightX, rightY);

    setcolor(BLACK);
    outtextxy(cx - 130, 20, "Your white lily has bloomed!");
    getch();
    closegraph();
    return 0;
}