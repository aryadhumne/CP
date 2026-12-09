
#include "SpaceInvaders.h"
#include <iostream>
#include <string>
#include <conio.h>
#include <windows.h>

using namespace std;

int SpaceInvaders::play()
{
    const int WIDTH = 40;
    const int HEIGHT = 20;
    const int ENEMY_ROWS = 3;
    const int ENEMY_COLS = 8;

    bool enemies[ENEMY_ROWS][ENEMY_COLS];

    // Create enemies
    for (int r = 0; r < ENEMY_ROWS; r++)
        for (int c = 0; c < ENEMY_COLS; c++)
            enemies[r][c] = true;

    int playerX = WIDTH / 2;
    int playerY = HEIGHT - 2;

    int bulletX = -1;
    int bulletY = -1;

    int enemyX = 4;
    int enemyY = 2;

    int direction = 1;
    int score = 0;
    int frame = 0;

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursor;
    GetConsoleCursorInfo(console, &cursor);
    cursor.bVisible = FALSE;
    SetConsoleCursorInfo(console, &cursor);

    while (true)
    {
        // Keyboard input
        if (_kbhit())
        {
            char key = _getch();

            if (key == 'a' || key == 'A')
                playerX--;

            if (key == 'd' || key == 'D')
                playerX++;

            if (key == ' ')
            {
                // Shoot only when no bullet is active
                if (bulletY == -1)
                {
                    bulletX = playerX;
                    bulletY = playerY - 1;
                }
            }

            if (key == 'q' || key == 'Q')
                break;
        }

        // Keep player inside the screen
        if (playerX < 1)
            playerX = 1;

        if (playerX > WIDTH - 2)
            playerX = WIDTH - 2;

        // Move bullet upward
        if (bulletY != -1)
        {
            bulletY--;

            if (bulletY < 1)
            {
                bulletY = -1;
                bulletX = -1;
            }
        }

        // Move enemies after every few frames
        frame++;

        if (frame % 5 == 0)
        {
            enemyX += direction;

            // Change direction at the walls
            if (enemyX <= 1 || enemyX >= 6)
            {
                direction = -direction;
                enemyY++;
            }
        }

        // Check bullet collision with enemies
        if (bulletY != -1)
        {
            for (int r = 0; r < ENEMY_ROWS; r++)
            {
                for (int c = 0; c < ENEMY_COLS; c++)
                {
                    int currentEnemyX = enemyX + c * 4;
                    int currentEnemyY = enemyY + r * 2;

                    if (enemies[r][c] &&
                        bulletY == currentEnemyY &&
                        bulletX >= currentEnemyX &&
                        bulletX <= currentEnemyX + 1)
                    {
                        enemies[r][c] = false;
                        score += 10;

                        bulletY = -1;
                        bulletX = -1;
                    }
                }
            }
        }

        // Check whether enemies remain
        bool enemiesRemaining = false;

        for (int r = 0; r < ENEMY_ROWS; r++)
            for (int c = 0; c < ENEMY_COLS; c++)
                if (enemies[r][c])
                    enemiesRemaining = true;

        if (!enemiesRemaining)
            break;

        // Check whether enemies reached the player
        bool gameOver = false;

        for (int r = 0; r < ENEMY_ROWS; r++)
        {
            for (int c = 0; c < ENEMY_COLS; c++)
            {
                int currentEnemyY = enemyY + r * 2;

                if (enemies[r][c] && currentEnemyY >= playerY - 1)
                    gameOver = true;
            }
        }

        if (gameOver)
            break;

        // Create game board
        char board[HEIGHT][WIDTH];

        for (int y = 0; y < HEIGHT; y++)
            for (int x = 0; x < WIDTH; x++)
                board[y][x] = ' ';

        // Draw walls
        for (int x = 0; x < WIDTH; x++)
        {
            board[0][x] = '#';
            board[HEIGHT - 1][x] = '#';
        }

        for (int y = 0; y < HEIGHT; y++)
        {
            board[y][0] = '#';
            board[y][WIDTH - 1] = '#';
        }

        // Draw enemies
        for (int r = 0; r < ENEMY_ROWS; r++)
        {
            for (int c = 0; c < ENEMY_COLS; c++)
            {
                if (enemies[r][c])
                {
                    int x = enemyX + c * 4;
                    int y = enemyY + r * 2;

                    if (y > 0 && y < HEIGHT - 1 &&
                        x > 0 && x + 1 < WIDTH - 1)
                    {
                        board[y][x] = 'V';
                        board[y][x + 1] = 'V';
                    }
                }
            }
        }

        // Draw player
        board[playerY][playerX] = '^';

        // Draw bullet
        if (bulletY > 0 && bulletY < HEIGHT - 1)
            board[bulletY][bulletX] = '|';

        // Prepare complete screen
        string screen = "";

        screen += "          SPACE INVADERS\n";
        screen += "Score: " + to_string(score) + "\n";
        screen += "Controls: A = Left | D = Right | SPACE = Shoot | Q = Quit\n";

        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
                screen += board[y][x];

            screen += '\n';
        }

        COORD position = {0, 0};
        SetConsoleCursorPosition(console, position);

        DWORD written;
        WriteConsoleA(console, screen.c_str(),
                      (DWORD)screen.size(), &written, NULL);

        Sleep(60);
    }

    cursor.bVisible = TRUE;
    SetConsoleCursorInfo(console, &cursor);

    system("cls");

    cout << "\nSPACE INVADERS GAME OVER!\n";
    cout << "Final Score: " << score << endl;

    return score;
}
