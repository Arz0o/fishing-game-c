
#include <graphics.h>
#include <conio.h>
#include <stdlib.h>
#include <dos.h>
#include <stdio.h>

#define FISH_COUNT 5

int fishX[FISH_COUNT];
int fishY[FISH_COUNT];
int fishSpeed[FISH_COUNT];
int fishDir[FISH_COUNT];

int hookX = 545;
int hookY = 170;
int hookState = 0;
int score = 0;

void drawFish(int x, int y, int dir)
{
    int tail[6];

    setcolor(LIGHTCYAN);
    setfillstyle(SOLID_FILL, LIGHTCYAN);
    fillellipse(x, y, 17, 9);

    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);

    if (dir == 1)
    {
        tail[0] = x-15; tail[1] = y;
        tail[2] = x-29; tail[3] = y-10;
        tail[4] = x-29; tail[5] = y+10;
        fillellipse(x+9, y-2, 2, 2);
    }
    else
    {
        tail[0] = x+15; tail[1] = y;
        tail[2] = x+29; tail[3] = y-10;
        tail[4] = x+29; tail[5] = y+10;
        fillellipse(x-9, y-2, 2, 2);
    }

    fillpoly(3, tail);
}

void drawScene()
{
    int i;
    char text[30];

    cleardevice();

    setbkcolor(LIGHTBLUE);

    /* Sun */
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(75, 65, 28, 28);

    /* Clouds */
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(190, 70, 22, 12);
    fillellipse(210, 63, 20, 15);
    fillellipse(230, 70, 22, 12);

    /* Ground */
    setfillstyle(SOLID_FILL, BROWN);
    bar(0, 205, 640, 245);

    /* Water */
    setfillstyle(SOLID_FILL, BLUE);
    bar(0, 245, 640, 480);

    /* Water waves */
    setcolor(LIGHTCYAN);
    for (i = 0; i < 640; i += 45)
        arc(i, 253, 0, 180, 13);

    /* Fisherman */
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(500, 112, 13, 13);

    setcolor(LIGHTRED);
    setfillstyle(SOLID_FILL, LIGHTRED);
    bar(488, 126, 512, 169);

    setcolor(WHITE);
    line(493, 169, 485, 199);
    line(507, 169, 515, 199);

    /* Hat */
    setcolor(LIGHTGREEN);
    setfillstyle(SOLID_FILL, LIGHTGREEN);
    pieslice(500, 103, 0, 180, 18);
    line(480, 103, 520, 103);

    /* Fishing rod */
    setcolor(WHITE);
    line(510, 135, 545, 72);

    /* Fish */
    for (i = 0; i < FISH_COUNT; i++)
        drawFish(fishX[i], fishY[i], fishDir[i]);

    /* Fishing line and hook */
    setcolor(WHITE);
    line(545, 72, hookX, hookY);
    line(hookX, hookY, hookX, hookY+12);
    arc(hookX+4, hookY+12, 180, 270, 5);

    /* Score */
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(15, 15, "FISHING GAME");

    sprintf(text, "SCORE: %d", score);
    outtextxy(15, 35, text);

    outtextxy(15, 55, "SPACE: CAST");
    outtextxy(15, 75, "ESC: QUIT");
}

void resetFish(int i)
{
    fishX[i] = random(580) + 30;
    fishY[i] = 290 + random(160);
    fishSpeed[i] = random(3) + 2;
    fishDir[i] = random(2) == 0 ? -1 : 1;
}

void moveFish()
{
    int i;

    for (i = 0; i < FISH_COUNT; i++)
    {
        fishX[i] += fishSpeed[i] * fishDir[i];

        if (fishX[i] > 615)
            fishDir[i] = -1;

        if (fishX[i] < 25)
            fishDir[i] = 1;
    }
}

void updateHook()
{
    int i;

    if (hookState == 1)
    {
        hookY += 5;

        if (hookY >= 420)
            hookState = 2;
    }
    else if (hookState == 2)
    {
        for (i = 0; i < FISH_COUNT; i++)
        {
            if (abs(fishX[i] - hookX) < 23 &&
                abs(fishY[i] - hookY) < 18)
            {
                score += 10;
                resetFish(i);
            }
        }

        hookY -= 5;

        if (hookY <= 170)
        {
            hookY = 170;
            hookState = 0;
        }
    }
}

int main()
{
    int gd = DETECT, gm;
    int key;
    int running = 1;

    initgraph(&gd, &gm, "C:\\TC\\BGI");

    if (graphresult() != grOk)
    {
        printf("Graphics initialization failed!");
        getch();
        return 1;
    }

    randomize();

    {
        int i;
        for (i = 0; i < FISH_COUNT; i++)
            resetFish(i);
    }

    while (running)
    {
        if (kbhit())
        {
            key = getch();

            if (key == 27)
                running = 0;

            if (key == 32 && hookState == 0)
                hookState = 1;
        }

        moveFish();
        updateHook();
        drawScene();

        delay(35);
    }

    cleardevice();
    setbkcolor(BLACK);
    setcolor(YELLOW);

    settextstyle(TRIPLEX_FONT, HORIZ_DIR, 4);
    outtextxy(185, 175, "GAME OVER");

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    {
        char finalScore[40];
        sprintf(finalScore, "FINAL SCORE: %d", score);
        outtextxy(190, 245, finalScore);
    }

    getch();
    closegraph();

    return 0;
}
