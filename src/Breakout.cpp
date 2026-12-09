
#include "Breakout.h"
#include <iostream>
#include <string>
#include <conio.h>
#include <windows.h>

using namespace std;

int Breakout::play()
{
    const int WIDTH = 40;
    const int HEIGHT = 20;
    const int PADDLE_SIZE = 8;

    bool bricks[5][10];

    for (int r = 0; r < 5; r++)
        for (int c = 0; c < 10; c++)
            bricks[r][c] = true;

    int paddleX = WIDTH / 2 - PADDLE_SIZE / 2;

    int ballX = WIDTH / 2;
    int ballY = HEIGHT - 5;

    int dx = 1;
    int dy = -1;

    int score = 0;
    int lives = 3;

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursor;
    GetConsoleCursorInfo(console, &cursor);
    cursor.bVisible = FALSE;
    SetConsoleCursorInfo(console, &cursor);

    while (lives > 0)
    {
        // Read keyboard input
        if (_kbhit())
        {
            char key = _getch();

            if (key == 'a' || key == 'A')
                paddleX--;

            if (key == 'd' || key == 'D')
                paddleX++;

            if (key == 'q' || key == 'Q')
                break;
        }

        if (paddleX < 1)
            paddleX = 1;

        if (paddleX + PADDLE_SIZE >= WIDTH - 1)
            paddleX = WIDTH - 1 - PADDLE_SIZE;

        // Move ball
        ballX += dx;
        ballY += dy;

        // Left and right wall collision
        if (ballX <= 1 || ballX >= WIDTH - 2)
            dx = -dx;

        // Top wall collision
        if (ballY <= 1)
            dy = 1;

        // Paddle collision
        if (ballY == HEIGHT - 3 &&
            ballX >= paddleX &&
            ballX < paddleX + PADDLE_SIZE)
        {
            dy = -1;

            if (ballX < paddleX + PADDLE_SIZE / 2)
                dx = -1;
            else
                dx = 1;
        }

        // Brick collision
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 10; c++)
            {
                if (bricks[r][c] &&
                    ballY == r + 3 &&
                    ballX >= c * 4 + 1 &&
                    ballX <= c * 4 + 3)
                {
                    bricks[r][c] = false;
                    dy = -dy;
                    score += 10;
                }
            }
        }

        // Ball falls below paddle
        if (ballY >= HEIGHT - 1)
        {
            lives--;

            ballX = WIDTH / 2;
            ballY = HEIGHT - 5;

            dx = 1;
            dy = -1;
        }

        // Check whether all bricks are destroyed
        bool remaining = false;

        for (int r = 0; r < 5; r++)
            for (int c = 0; c < 10; c++)
                if (bricks[r][c])
                    remaining = true;

        if (!remaining)
            break;

        // Draw complete frame
        string screen = "";

        screen += "          BREAKOUT GAME\n";
        screen += "Score: " + to_string(score);
        screen += "   Lives: " + to_string(lives) + "\n";
        screen += "Controls: A = Left | D = Right | Q = Quit\n";

        char board[HEIGHT][WIDTH];

        for (int y = 0; y < HEIGHT; y++)
            for (int x = 0; x < WIDTH; x++)
                board[y][x] = ' ';

        // Walls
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

        // Bricks
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 10; c++)
            {
                if (bricks[r][c])
                {
                    for (int k = 0; k < 3; k++)
                        board[r + 3][c * 4 + 1 + k] = '=';
                }
            }
        }

        // Paddle
        for (int x = 0; x < PADDLE_SIZE; x++)
            board[HEIGHT - 3][paddleX + x] = '_';

        // Ball
        board[ballY][ballX] = 'O';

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

        Sleep(100);
    }

    cursor.bVisible = TRUE;
    SetConsoleCursorInfo(console, &cursor);

    system("cls");

    cout << "\nBREAKOUT GAME OVER!\n";
    cout << "Final Score: " << score << endl;

    return score;
}
