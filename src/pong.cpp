
#include "pong.h"
#include <iostream>
#include <windows.h>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

static void gotoXY(int x, int y)
{
    COORD pos = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

Pong::Pong()
{
    srand((unsigned)time(0));

    width = 60;
    height = 24;

    paddleH = 5;
    maxScore = 5;

    score1 = 0;
    score2 = 0;

    ballX = width / 2;
    ballY = height / 2;

    ballDX = (rand() % 2 == 0) ? 1 : -1;
    ballDY = (rand() % 2 == 0) ? 1 : -1;

    paddle1Y = height / 2 - paddleH / 2;
    paddle2Y = height / 2 - paddleH / 2;
}

Pong::~Pong()
{
    cout << "\n Pong ended!\n";
}

// DRAW GAME SCREEN
void Pong::draw()
{
    string board[24];

    // Clear board
    for (int y = 0; y < height; y++)
        board[y] = string(width, ' ');

    // Top and bottom borders
    board[1] = string(width, '-');
    board[height - 1] = string(width, '-');

    // Center dotted line
    for (int y = 2; y < height - 1; y += 2)
        board[y][width / 2] = '|';

    // Left paddle
    for (int i = 0; i < paddleH; i++)
        board[paddle1Y + i][2] = '|';

    // Right paddle
    for (int i = 0; i < paddleH; i++)
        board[paddle2Y + i][width - 3] = '|';

    // Ball
    board[ballY][ballX] = 'O';

    // Scoreboard at top
    string scoreText =
        "P1: " + to_string(score1) +
        "       P2: " + to_string(score2);

    int scorePosition = (width - (int)scoreText.length()) / 2;

    for (int i = 0; i < (int)scoreText.length(); i++)
        board[0][scorePosition + i] = scoreText[i];

    // Print complete game screen
    gotoXY(0, 0);

    for (int y = 0; y < height; y++)
        cout << board[y] << '\n';

    cout << "\n P1: W / S     P2: UP / DOWN     ESC: QUIT";
    cout << "\n First player to " << maxScore << " points wins!";

    cout.flush();
}

// MOVE BALL
void Pong::moveBall()
{
    ballX += ballDX;
    ballY += ballDY;

    // Bounce from top and bottom
    if (ballY <= 2)
    {
        ballY = 2;
        ballDY = 1;
    }

    if (ballY >= height - 2)
    {
        ballY = height - 2;
        ballDY = -1;
    }
}

// CHECK PADDLE COLLISION
bool Pong::checkPaddleHit()
{
    // LEFT PADDLE COLLISION
    if (ballDX < 0 && ballX == 3 &&
        ballY >= paddle1Y &&
        ballY < paddle1Y + paddleH)
    {
        ballDX = 1;

        int rel = ballY - paddle1Y;

        if (rel < 2)
            ballDY = -1;
        else if (rel >= paddleH - 2)
            ballDY = 1;

        return true;
    }

    // RIGHT PADDLE COLLISION
    if (ballDX > 0 && ballX == width - 4 &&
        ballY >= paddle2Y &&
        ballY < paddle2Y + paddleH)
    {
        ballDX = -1;

        int rel = ballY - paddle2Y;

        if (rel < 2)
            ballDY = -1;
        else if (rel >= paddleH - 2)
            ballDY = 1;

        return true;
    }

    // PLAYER 2 SCORES
    if (ballX <= 1)
    {
        score2++;

        ballX = width / 2;
        ballY = height / 2;

        ballDX = -1;
        ballDY = (rand() % 2 == 0) ? 1 : -1;

        Sleep(500);
        return false;
    }

    // PLAYER 1 SCORES
    if (ballX >= width - 2)
    {
        score1++;

        ballX = width / 2;
        ballY = height / 2;

        ballDX = 1;
        ballDY = (rand() % 2 == 0) ? 1 : -1;

        Sleep(500);
        return false;
    }

    return true;
}

// MAIN GAME FUNCTION
int Pong::play()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    // Hide cursor
    CONSOLE_CURSOR_INFO cursor;
    GetConsoleCursorInfo(hOut, &cursor);

    cursor.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursor);

    system("cls");

    // MAIN GAME LOOP
    while (score1 < maxScore && score2 < maxScore)
    {
        // EXIT GAME
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            break;

        // PLAYER 1 CONTROLS
        if ((GetAsyncKeyState('W') & 0x8000) &&
            paddle1Y > 2)
        {
            paddle1Y--;
        }

        if ((GetAsyncKeyState('S') & 0x8000) &&
            paddle1Y + paddleH < height - 1)
        {
            paddle1Y++;
        }

        // PLAYER 2 CONTROLS
        if ((GetAsyncKeyState(VK_UP) & 0x8000) &&
            paddle2Y > 2)
        {
            paddle2Y--;
        }

        if ((GetAsyncKeyState(VK_DOWN) & 0x8000) &&
            paddle2Y + paddleH < height - 1)
        {
            paddle2Y++;
        }

        // MOVE BALL
        moveBall();

        // CHECK COLLISION
        checkPaddleHit();

        // DRAW UPDATED SCREEN
        draw();

        Sleep(65);
    }

    // RESTORE CURSOR
    cursor.bVisible = TRUE;
    SetConsoleCursorInfo(hOut, &cursor);

    system("cls");

    // WINNER SCREEN
    cout << "\n\n";
    cout << "       =============================\n";

    if (score1 >= maxScore)
        cout << "          PLAYER 1 WINS!\n";
    else if (score2 >= maxScore)
        cout << "          PLAYER 2 WINS!\n";
    else
        cout << "          GAME EXITED!\n";

    cout << "       =============================\n";

    cout << "\n          FINAL SCORE\n";
    cout << "          PLAYER 1: " << score1 << "\n";
    cout << "          PLAYER 2: " << score2 << "\n";

    cout << "\n";

    return score1;
}
