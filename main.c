
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>

#define WIDTH 60
#define HEIGHT 20

int main(void)
{
    int playerX = 2;
    int playerY = 17;
    int oldY;
    int velocityY = 0;
    int grounded = 1;

    int score = 0;
    int gameOver = 0;
    int gameClear = 0;

    int platformX[3] = { 8, 23, 39 };
    int platformY[3] = { 14, 11, 8 };
    int platformLength[3] = { 11, 11, 11 };

    int coinX[3] = { 12, 28, 44 };
    int coinY[3] = { 13, 10, 7 };
    int coinCollected[3] = { 0, 0, 0 };

    int obstacleX[3] = { 20, 35, 52 };

    int i, x, y;
    int key;
    int running = 1;

    char screen[HEIGHT][WIDTH + 1];

    while (running)
    {
        system("cls");

        printf("====================================\n");
        printf("          JUMP ADVENTURE            \n");
        printf("====================================\n");
        printf("A/D: MOVE   SPACE: JUMP   Q: QUIT\n");

        while (!gameOver && !gameClear)
        {
            /* 키보드 입력 */
            if (_kbhit())
            {
                key = _getch();

                if (key == 'a' || key == 'A')
                {
                    if (playerX > 0)
                        playerX--;
                }

                if (key == 'd' || key == 'D')
                {
                    if (playerX < WIDTH - 1)
                        playerX++;
                }

                if (key == ' ' && grounded)
                {
                    velocityY = -3;
                    grounded = 0;
                }

                if (key == 'q' || key == 'Q')
                {
                    gameOver = 1;
                }
            }

            /* 캐릭터 이동 */
            oldY = playerY;

            if (!grounded)
            {
                velocityY++;

                if (velocityY > 3)
                    velocityY = 3;

                playerY += velocityY;
            }

            grounded = 0;

            /* 바닥 착지 */
            if (playerY >= 17)
            {
                playerY = 17;
                velocityY = 0;
                grounded = 1;
            }

            /* 발판 착지 */
            if (velocityY >= 0)
            {
                for (i = 0; i < 3; i++)
                {
                    if (oldY <= platformY[i] - 1 &&
                        playerY >= platformY[i] - 1 &&
                        playerX >= platformX[i] &&
                        playerX < platformX[i] + platformLength[i])
                    {
                        playerY = platformY[i] - 1;
                        velocityY = 0;
                        grounded = 1;
                    }
                }
            }

            /* 코인 획득 */
            for (i = 0; i < 3; i++)
            {
                if (!coinCollected[i] &&
                    playerX == coinX[i] &&
                    playerY == coinY[i])
                {
                    coinCollected[i] = 1;
                    score += 10;
                }
            }

            /* 장애물 충돌 */
            if (playerY == 17)
            {
                for (i = 0; i < 3; i++)
                {
                    if (playerX == obstacleX[i])
                        gameOver = 1;
                }
            }

            /* 도착 지점 */
            if (playerX >= 57)
                gameClear = 1;

            /* 화면 초기화 */
            for (y = 0; y < HEIGHT; y++)
            {
                for (x = 0; x < WIDTH; x++)
                {
                    screen[y][x] = ' ';
                }

                screen[y][WIDTH] = '\0';
            }

            /* 바닥 */
            for (x = 0; x < WIDTH; x++)
                screen[18][x] = '=';

            /* 발판 */
            for (i = 0; i < 3; i++)
            {
                for (x = platformX[i];
                    x < platformX[i] + platformLength[i]; x++)
                {
                    screen[platformY[i]][x] = '=';
                }
            }

            /* 코인 */
            for (i = 0; i < 3; i++)
            {
                if (!coinCollected[i])
                    screen[coinY[i]][coinX[i]] = 'O';
            }

            /* 장애물 */
            for (i = 0; i < 3; i++)
                screen[17][obstacleX[i]] = '^';

            /* 도착 지점 */
            screen[17][57] = 'E';

            /* 플레이어 */
            screen[playerY][playerX] = '@';

            /* 화면 출력 */
            COORD pos;
            pos.X = 0;
            pos.Y = 0;

            SetConsoleCursorPosition(
                GetStdHandle(STD_OUTPUT_HANDLE), pos
            );

            printf("========== JUMP ADVENTURE ==========\n");
            printf("SCORE: %d\n", score);
            printf("------------------------------------\n");

            for (y = 0; y < HEIGHT; y++)
                printf("%s\n", screen[y]);

            printf("------------------------------------\n");
            printf("A/D: MOVE | SPACE: JUMP | Q: QUIT\n");

            Sleep(100);
        }

        system("cls");

        if (gameClear)
        {
            printf("\n");
            printf("====================================\n");
            printf("             GAME CLEAR!\n");
            printf("====================================\n");
        }
        else
        {
            printf("\n");
            printf("====================================\n");
            printf("              GAME OVER\n");
            printf("====================================\n");
        }

        printf("FINAL SCORE: %d\n", score);
        printf("\nPress R to restart or any key to exit.\n");

        key = _getch();

        if (key == 'r' || key == 'R')
        {
            playerX = 2;
            playerY = 17;
            velocityY = 0;
            grounded = 1;

            score = 0;
            gameOver = 0;
            gameClear = 0;

            for (i = 0; i < 3; i++)
                coinCollected[i] = 0;
        }
        else
        {
            running = 0;
        }
    }

    return 0;
}
