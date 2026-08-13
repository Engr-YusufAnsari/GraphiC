#include <graphics.h>
#include <conio.h>
#include <dos.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define PI 3.14159265f
#define GLYPH_COLS 5
#define GLYPH_ROWS 7

#define MAX_PARTICLES   400
#define MAX_ROCKETS     4
#define TOTAL_ROCKETS   12

typedef struct {
    float x, y;
    float vx, vy;
    int   color;
    int   fadeColor;
    int   life;
    int   maxLife;
    float gravity;
    int   active;
} Particle;

typedef struct {
    float x, y;
    float vy;
    int   burstY;
    int   type;
    int   active;
} Rocket;

Particle particles[MAX_PARTICLES];
Rocket   rockets[MAX_ROCKETS];
int rocketsLaunched = 0;
int launchTimer = 0;

/* ---- Blocky 5x7 letter font (each row: 5 bits, MSB = leftmost column) ---- */
typedef struct {
    char ch;
    unsigned char rows[GLYPH_ROWS];
} Glyph;

static const Glyph FONT[] = {
    {'C', {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}},
    {'G', {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F}},
    {'R', {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}},
    {'A', {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'P', {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}},
    {'H', {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'I', {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x1F}},
    {'S', {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}},
    {'O', {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
    {'N', {0x11, 0x19, 0x15, 0x15, 0x13, 0x11, 0x11}},
    {'L', {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}},
    {'E', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}}
};
#define FONT_COUNT (sizeof(FONT) / sizeof(FONT[0]))

void getGlyphRows(char c, unsigned char rows[GLYPH_ROWS]) {
    int i, r;
    char uc = (char)toupper((unsigned char)c);
    for (r = 0; r < GLYPH_ROWS; r++) rows[r] = 0;
    for (i = 0; i < (int)FONT_COUNT; i++) {
        if (FONT[i].ch == uc) {
            for (r = 0; r < GLYPH_ROWS; r++) rows[r] = FONT[i].rows[r];
            return;
        }
    }
}

void drawBlockChar(int x, int y, int block, int color, const unsigned char rows[GLYPH_ROWS]) {
    int r, c;
    setfillstyle(SOLID_FILL, color);
    setcolor(color);
    for (r = 0; r < GLYPH_ROWS; r++) {
        for (c = 0; c < GLYPH_COLS; c++) {
            if (rows[r] & (1 << (GLYPH_COLS - 1 - c))) {
                bar(x + c * block, y + r * block,
                    x + c * block + block - 1, y + r * block + block - 1);
            }
        }
    }
}

void drawBlockText(const char *text, int color) {
    int len = (int)strlen(text);
    int totalCols = len * (GLYPH_COLS + 1) - 1;
    int block = (getmaxx() * 9) / (10 * totalCols);
    int totalWidth, totalHeight, startX, startY, i, cx;
    unsigned char rows[GLYPH_ROWS];

    if (block < 3) block = 3;
    totalWidth = totalCols * block;
    totalHeight = GLYPH_ROWS * block;
    startX = (getmaxx() - totalWidth) / 2;
    startY = (getmaxy() - totalHeight) / 2;

    cx = startX;
    for (i = 0; i < len; i++) {
        getGlyphRows(text[i], rows);
        drawBlockChar(cx, startY, block, color, rows);
        cx += (GLYPH_COLS + 1) * block;
    }
}

/* ---- Chunky 5-pixel spark, bigger than a single putpixel dot ---- */
void drawSpark(int x, int y, int color) {
    putpixel(x, y, color);
    putpixel(x + 1, y, color);
    putpixel(x - 1, y, color);
    putpixel(x, y + 1, color);
    putpixel(x, y - 1, color);
}

int findFreeParticle(void) {
    int i;
    for (i = 0; i < MAX_PARTICLES; i++)
        if (!particles[i].active) return i;
    return -1;
}

/* Spawn a burst of the given style at (ox, oy) */
void spawnBurst(float ox, float oy, int type) {
    int i, slot, count;
    float angle, speed;
    int ringColor = 9 + rand() % 7; /* single bright hue for ring bursts */

    /* quick bright flash at the burst point */
    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);
    circle((int)ox, (int)oy, 4);
    floodfill((int)ox, (int)oy, WHITE);

    if (type == 0) count = 70 + rand() % 30;       /* classic */
    else if (type == 1) count = 60 + rand() % 20;  /* ring */
    else count = 45 + rand() % 20;                 /* willow */

    for (i = 0; i < count; i++) {
        slot = findFreeParticle();
        if (slot < 0) break;

        if (type == 1)
            angle = i * (2 * PI / count);
        else
            angle = (float)(rand() % 360) * PI / 180.0f;

        if (type == 0) {
            speed = 1.5f + (rand() % 40) / 10.0f;
            particles[slot].color = 1 + rand() % 15;
            particles[slot].fadeColor = DARKGRAY;
            particles[slot].maxLife = 35 + rand() % 25;
            particles[slot].gravity = 0.035f;
        } else if (type == 1) {
            speed = 2.6f + (rand() % 8) / 10.0f;
            particles[slot].color = ringColor;
            particles[slot].fadeColor = DARKGRAY;
            particles[slot].maxLife = 40 + rand() % 15;
            particles[slot].gravity = 0.02f;
        } else {
            speed = 1.0f + (rand() % 20) / 10.0f;
            particles[slot].color = (rand() % 2) ? YELLOW : BROWN;
            particles[slot].fadeColor = RED;
            particles[slot].maxLife = 60 + rand() % 25;
            particles[slot].gravity = 0.05f;
        }

        particles[slot].x = ox;
        particles[slot].y = oy;
        particles[slot].vx = (float)cos(angle) * speed;
        particles[slot].vy = (float)sin(angle) * speed;
        particles[slot].life = particles[slot].maxLife;
        particles[slot].active = 1;
    }
}

void updateParticles(void) {
    int i, drawColor;
    for (i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) continue;

        drawSpark((int)particles[i].x, (int)particles[i].y, BLACK);

        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vy += particles[i].gravity;
        particles[i].life--;

        if (particles[i].life <= 0 || particles[i].y > getmaxy() ||
            particles[i].x < 0 || particles[i].x > getmaxx()) {
            particles[i].active = 0;
            continue;
        }

        drawColor = (particles[i].life < particles[i].maxLife / 4)
                        ? particles[i].fadeColor
                        : particles[i].color;
        drawSpark((int)particles[i].x, (int)particles[i].y, drawColor);
    }
}

int anyParticleActive(void) {
    int i;
    for (i = 0; i < MAX_PARTICLES; i++)
        if (particles[i].active) return 1;
    return 0;
}

int anyRocketActive(void) {
    int i;
    for (i = 0; i < MAX_ROCKETS; i++)
        if (rockets[i].active) return 1;
    return 0;
}

void tryLaunchRocket(void) {
    int i;
    if (rocketsLaunched >= TOTAL_ROCKETS || launchTimer > 0) return;

    for (i = 0; i < MAX_ROCKETS; i++) {
        if (!rockets[i].active) {
            rockets[i].x = (float)(80 + rand() % (getmaxx() - 160));
            rockets[i].y = (float)(getmaxy() - 20);
            rockets[i].vy = -(4.5f + (rand() % 15) / 10.0f);
            rockets[i].burstY = 50 + rand() % 180;
            rockets[i].type = rand() % 3;
            rockets[i].active = 1;
            rocketsLaunched++;
            launchTimer = 15 + rand() % 20;
            break;
        }
    }
}

void updateRockets(void) {
    int i;
    for (i = 0; i < MAX_ROCKETS; i++) {
        if (!rockets[i].active) continue;

        drawSpark((int)rockets[i].x, (int)rockets[i].y, BLACK);
        rockets[i].y += rockets[i].vy;

        if (rockets[i].y <= rockets[i].burstY) {
            spawnBurst(rockets[i].x, rockets[i].y, rockets[i].type);
            rockets[i].active = 0;
        } else {
            drawSpark((int)rockets[i].x, (int)rockets[i].y, WHITE);
        }
    }
}

int main(void) {
    int gd = DETECT, gm;
    int frame = 0;

    initgraph(&gd, &gm, "C:\\TURBOC3\\BGI"); /* adjust BGI driver path to match your setup */
    srand((unsigned)time(NULL));

    setbkcolor(BLACK);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(WHITE);
    outtextxy(getmaxx() / 2 - 70, 10, "WELCOME");

    drawBlockText("C GRAPHICS ONLINE", WHITE);

    while (rocketsLaunched < TOTAL_ROCKETS || anyRocketActive() || anyParticleActive()) {
        if (launchTimer > 0) launchTimer--;
        tryLaunchRocket();
        updateRockets();
        updateParticles();

        frame++;
        if (frame % 90 == 0) drawBlockText("C GRAPHICS ONLINE", WHITE); /* repair banner */

        delay(15);
    }

    drawBlockText("C GRAPHICS ONLINE", WHITE); /* final clean redraw */

    setcolor(WHITE);
    outtextxy(getmaxx() / 2 - 90, getmaxy() - 20, "Press any key to exit");
    getch();
    closegraph();
    return 0;
}