
#include "DoodleJump.h"
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>

using namespace std;

int DoodleJump::play()
{
    const int WIDTH = 40;
    const int HEIGHT = 20;

    vector<pair<int, int> > platforms;

    srand((unsigned int)time(NULL));

    // Starting platforms
    platforms.push_back(make_pair(5, 18));
    platforms.push_back(make_pair(15, 14));
    platforms.push_back(make_pair(25, 10));
    platforms.push_back(make_pair(8, 6));
    platforms.push_back(make_pair(20, 2));

    double playerX = 20;
    double playerY = 16;
    double velocityY = -3.0;

    int cameraY = 0;
    int score = 0;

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
                playerX -= 2;

            if (key == 'd' || key == 'D')
                playerX += 2;

            if (key == 'q' || key == 'Q')
                break;
        }

        // Keep player inside screen horizontally
        if (playerX < 1)
            playerX = WIDTH - 2;

        if (playerX >= WIDTH - 1)
            playerX = 1;

        double oldY = playerY;

        // Apply gravity and move player
        velocityY += 0.18;
        playerY += velocityY;

        // Check platform collision while falling
        if (velocityY > 0)
        {
            for (int i = 0; i < (int)platforms.size(); i++)
            {
                int platformX = platforms[i].first;
                int platformY = platforms[i].second;

                if (oldY + 1 <= platformY &&
                    playerY + 1 >= platformY &&
                    playerX >= platformX &&
                    playerX < platformX + 6)
                {
                    velocityY = -3.0;
                    playerY = platformY - 1;
                    break;
                }
            }
        }

        // Move camera upward as player climbs
        if (playerY < cameraY + 6)
            cameraY = (int)playerY - 6;

        // Update score
        int currentScore = 160 - (int)playerY * 10;

        if (currentScore > score)
            score = currentScore;

        // Generate new platforms above the player
        int minimumY = platforms[0].second;

        for (int i = 1; i < (int)platforms.size(); i++)
            if (platforms[i].second < minimumY)
                minimumY = platforms[i].second;

        while (minimumY > cameraY - 2)
        {
            int newY = minimumY - 4;
            int newX = rand() % (WIDTH - 7) + 1;

            platforms.push_back(make_pair(newX, newY));
            minimumY = newY;
        }

        // Remove platforms far below the camera
        for (int i = 0; i < (int)platforms.size(); )
        {
            if (platforms[i].second > cameraY + HEIGHT)
                platforms.erase(platforms.begin() + i);
            else
                i++;
        }

        // Check game over
        if (playerY > cameraY + HEIGHT - 1)
            break;

        // Draw frame
        char board[HEIGHT][WIDTH];

        for (int y = 0; y < HEIGHT; y++)
            for (int x = 0; x < WIDTH; x++)
                board[y][x] = ' ';

        // Draw side walls
        for (int y = 0; y < HEIGHT; y++)
        {
            board[y][0] = '|';
            board[y][WIDTH - 1] = '|';
        }

        // Draw platforms
        for (int i = 0; i < (int)platforms.size(); i++)
        {
            int screenY = platforms[i].second - cameraY;
            int platformX = platforms[i].first;

            if (screenY >= 0 && screenY < HEIGHT)
            {
                for (int x = 0; x < 6; x++)
                    board[screenY][platformX + x] = '=';
            }
        }

        // Draw player
        int screenPlayerY = (int)playerY - cameraY;
        int screenPlayerX = (int)playerX;

        if (screenPlayerY >= 0 && screenPlayerY < HEIGHT &&
            screenPlayerX > 0 && screenPlayerX < WIDTH - 1)
        {
            board[screenPlayerY][screenPlayerX] = 'A';
        }

        string screen = "";

        screen += "          DOODLE JUMP\n";
        screen += "Score: " + to_string(score) + "\n";
        screen += "Controls: A = Left | D = Right | Q = Quit\n";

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

        Sleep(70);
    }

    cursor.bVisible = TRUE;
    SetConsoleCursorInfo(console, &cursor);

    system("cls");

    cout << "\nDOODLE JUMP GAME OVER!\n";
    cout << "Final Score: " << score << endl;

    return score;
}
