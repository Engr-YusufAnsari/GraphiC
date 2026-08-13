#include <graphics.h>
#include <conio.h>
#include <dos.h>
#include <math.h>
#include <stdio.h>

#define PI 3.14159265f
#define ROAD_Y 220
#define WHEEL_R 18
#define HILL_SPACING 260
#define CLOUD_SPACING 220

void drawCar(int x, int y, float wheelAngle)
{
    int i, j;
    float a;
    int roof[10];

    /* body - flat red base + lighter painted highlight strip + crisp outline */
    setfillstyle(SOLID_FILL, RED);
    setcolor(RED);
    bar(x, y, x + 140, y + 40);

    setfillstyle(SOLID_FILL, LIGHTRED);
    setcolor(LIGHTRED);
    bar(x, y, x + 140, y + 10);

    setcolor(BLACK);
    rectangle(x, y, x + 140, y + 40);

    /* roof / cabin */
    roof[0] = x + 25;  roof[1] = y;
    roof[2] = x + 55;  roof[3] = y - 35;
    roof[4] = x + 95;  roof[5] = y - 35;
    roof[6] = x + 115; roof[7] = y;
    roof[8] = x + 25;  roof[9] = y;

    setfillstyle(SOLID_FILL, LIGHTRED);
    setcolor(LIGHTRED);
    fillpoly(5, roof);
    setcolor(BLACK);
    drawpoly(5, roof);

    /* windows with dark frame */
    setfillstyle(SOLID_FILL, LIGHTCYAN);
    setcolor(LIGHTCYAN);
    bar(x + 32, y - 30, x + 58, y - 5);
    bar(x + 62, y - 30, x + 92, y - 5);
    setcolor(BLACK);
    rectangle(x + 32, y - 30, x + 58, y - 5);
    rectangle(x + 62, y - 30, x + 92, y - 5);

    /* side mirror */
    setfillstyle(SOLID_FILL, BLACK);
    setcolor(BLACK);
    bar(x + 20, y - 20, x + 24, y - 14);

    /* antenna */
    setcolor(BLACK);
    line(x + 100, y - 35, x + 108, y - 48);

    /* license plate */
    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);
    bar(x + 58, y + 14, x + 82, y + 26);
    setcolor(BLACK);
    rectangle(x + 58, y + 14, x + 82, y + 26);

    /* wheels with rotating, alternating-shade spokes */
    for (i = 0; i < 2; i++) {
        int wx = x + 30 + i * 80;
        int wy = y + 40;

        setfillstyle(SOLID_FILL, BLACK);
        setcolor(BLACK);
        fillellipse(wx, wy, WHEEL_R, WHEEL_R);

        setcolor(LIGHTGRAY);
        circle(wx, wy, WHEEL_R - 3);

        for (j = 0; j < 5; j++) {
            a = j * (2 * PI / 5) + wheelAngle;
            setcolor((j % 2 == 0) ? LIGHTGRAY : DARKGRAY);
            line(wx, wy,
                 wx + (int)((WHEEL_R - 3) * cos(a)),
                 wy + (int)((WHEEL_R - 3) * sin(a)));
        }

        setfillstyle(SOLID_FILL, LIGHTGRAY);
        setcolor(LIGHTGRAY);
        fillellipse(wx, wy, 4, 4);
        setcolor(BLACK);
        circle(wx, wy, 4);
    }

    /* headlight / taillight */
    setfillstyle(SOLID_FILL, YELLOW);
    setcolor(YELLOW);
    fillellipse(x + 138, y + 15, 4, 4);

    setfillstyle(SOLID_FILL, LIGHTRED);
    setcolor(LIGHTRED);
    fillellipse(x + 2, y + 15, 3, 3);
}

void drawCarShadow(int x, int y)
{
    setfillstyle(SOLID_FILL, BLACK);
    setcolor(BLACK);
    fillellipse(x + 70, y, 78, 6);
}

void drawSky(void)
{
    int mx, band;
    mx = getmaxx();
    band = ROAD_Y / 3;

    setfillstyle(SOLID_FILL, LIGHTBLUE);
    setcolor(LIGHTBLUE);
    bar(0, 0, mx, band);

    setfillstyle(SOLID_FILL, LIGHTCYAN);
    setcolor(LIGHTCYAN);
    bar(0, band, mx, band * 2);

    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);
    bar(0, band * 2, mx, ROAD_Y);
}
void drawSun(void)
{
    setfillstyle(SOLID_FILL, YELLOW);
    setcolor(YELLOW);
    fillellipse(560, 50, 28, 28);

    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);
    fillellipse(560, 50, 15, 15);
}

void drawClouds(int offset)
{
    int mx, wrapW, i, cx;

    mx = getmaxx();
    wrapW = mx + CLOUD_SPACING;

    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);

    for (i = -CLOUD_SPACING; i < mx + CLOUD_SPACING; i += CLOUD_SPACING) {
        cx = (i - offset / 6) % wrapW;
        if (cx < 0) cx += wrapW;

        fillellipse(cx, 55, 20, 12);
        fillellipse(cx - 16, 58, 14, 10);
        fillellipse(cx + 16, 58, 14, 10);
    }
}

void drawHills(int offset)
{
    int mx, wrapW, i, hx;

    mx = getmaxx();
    wrapW = mx + HILL_SPACING;

    setfillstyle(SOLID_FILL, LIGHTGREEN);
    setcolor(LIGHTGREEN);

    for (i = -HILL_SPACING; i < mx + HILL_SPACING; i += HILL_SPACING) {
        hx = (i - offset / 4) % wrapW;
        if (hx < 0) hx += wrapW;
        fillellipse(hx, ROAD_Y, 110, 30);
    }
}

void drawGrassTexture(void)
{
    int mx, x;
    mx = getmaxx();

    setcolor(DARKGRAY);
    for (x = 0; x < mx; x += 16) {
        line(x, ROAD_Y + 50 + (x % 3) * 5, x + 3, ROAD_Y + 40 + (x % 3) * 5);
    }
}

void drawRoad(int offset)
{
    int mx, i, sx;
    mx = getmaxx();

    setfillstyle(SOLID_FILL, DARKGRAY);
    setcolor(DARKGRAY);
    bar(0, ROAD_Y, mx, ROAD_Y + 40);

    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);
    bar(0, ROAD_Y + 2, mx, ROAD_Y + 4);
    bar(0, ROAD_Y + 36, mx, ROAD_Y + 38);

    for (i = -40; i < mx + 40; i += 40) {
        sx = (i - offset) % (mx + 40);
        if (sx < 0) sx += mx + 40;
        bar(sx, ROAD_Y + 19, sx + 20, ROAD_Y + 21);
    }
}

void drawGrass(void)
{
    int mx, my;
    mx = getmaxx();
    my = getmaxy();

    setfillstyle(SOLID_FILL, GREEN);
    setcolor(GREEN);
    bar(0, ROAD_Y + 40, mx, my);
}

void drawBackground(int offset)
{
    cleardevice();
    drawSky();
    drawSun();
    drawClouds(offset);
    drawHills(offset);
    drawGrass();
    drawRoad(offset);
    drawGrassTexture();
}

int main(void)
{
    /* Force VGA + VGAMED (640x350, 16-color) instead of DETECT.
       Reason: DETECT auto-picks VGAHI (640x480), and that mode's BGI
       driver only exposes 1 video page -> no real double buffering
       is possible there, which is what was causing the flicker/"glitch".
       VGAMED gives 2 pages, so we can draw off-screen and flip. */
    int gd = VGA, gm = VGAMED;
    int carX = -150;
    int offset = 0;
    int bob;
    float wheelAngle = 0;
    int page = 0;

    initgraph(&gd, &gm, "C:\\TURBOC3\\BGI"); /* adjust BGI driver path to match your setup */

    if (graphresult() != grOk) {
        printf("Graphics init failed. Check the BGI driver path passed to initgraph()\n");
        printf("and make sure EGAVGA.BGI actually lives there.\n");
        return 1;
    }

    /* clear both pages before the loop so page 1 isn't garbage on first flip */
    setactivepage(0); cleardevice();
    setactivepage(1); cleardevice();

    while (carX < getmaxx() + 150) {
        bob = (int)(2 * sin(carX * 0.05));

        setactivepage(page);           /* draw the next frame off-screen */
        drawBackground(offset);
        drawCarShadow(carX, ROAD_Y + 36);
        drawCar(carX, ROAD_Y - 40 + bob, wheelAngle);
        setvisualpage(page);           /* swap it in as one instant step - no flicker */
        page = 1 - page;

        carX += 8;
        offset += 8;
        wheelAngle += 0.4f;
        if (wheelAngle > 2 * PI) wheelAngle -= 2 * PI;

        delay(40);
        if (kbhit()) { getch(); break; } /* any key aborts early */
    }

    closegraph();
    return 0;
}