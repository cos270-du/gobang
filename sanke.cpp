#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <deque>
#include <cstdlib>
#include <ctime>
using namespace std;

const int WIDTH = 20;
const int HEIGHT = 15;
int foodX, foodY;
int score = 0;
bool gameOver = false;

enum Direction { STOP = 0, UP, DOWN, LEFT, RIGHT };
Direction dir;

struct Point {
    int x, y;
};
deque<Point> snake;

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void draw() {
    gotoxy(0, 0);
    for (int i = 0; i <= WIDTH + 1; i++) cout << "#";
    cout << endl;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j <= WIDTH + 1; j++) {
            if (j == 0 || j == WIDTH + 1) cout << "#";
            else {
                bool printed = false;
                for (auto &p : snake) {
                    if (p.x == j && p.y == i) {
                        cout << "@";
                        printed = true;
                        break;
                    }
                }
                if (!printed && foodX == j && foodY == i) cout << "F";
                else if (!printed) cout << " ";
            }
        }
        cout << endl;
    }

    for (int i = 0; i <= WIDTH + 1; i++) cout << "#";
    cout << endl;
    cout << "Score: " << score << endl;
}

void input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'w': if (dir != DOWN) dir = UP; break;
            case 's': if (dir != UP) dir = DOWN; break;
            case 'a': if (dir != RIGHT) dir = LEFT; break;
            case 'd': if (dir != LEFT) dir = RIGHT; break;
            case 'x': gameOver = true; break;
        }
    }
}

void generateFood() {
    bool onSnake;
    do {
        onSnake = false;
        foodX = rand() % WIDTH + 1;
        foodY = rand() % HEIGHT;
        for (auto &p : snake) {
            if (p.x == foodX && p.y == foodY) {
                onSnake = true;
                break;
            }
        }
    } while (onSnake);
}

void logic() {
    Point newHead = snake.front();
    switch (dir) {
        case UP:    newHead.y--; break;
        case DOWN:  newHead.y++; break;
        case LEFT:  newHead.x--; break;
        case RIGHT: newHead.x++; break;
        default: break;
    }

    // 撞墙或撞自身
    if (newHead.x <= 0 || newHead.x > WIDTH || newHead.y < 0 || newHead.y >= HEIGHT) {
        gameOver = true;
        return;
    }
    for (auto &p : snake) {
        if (p.x == newHead.x && p.y == newHead.y) {
            gameOver = true;
            return;
        }
    }

    snake.push_front(newHead);
    if (newHead.x == foodX && newHead.y == foodY) {
        score++;
        generateFood();
    } else {
        snake.pop_back();
    }
}

int main() {
    srand(time(0));
    hideCursor();
    dir = RIGHT;
    snake.push_front({WIDTH / 2, HEIGHT / 2});
    generateFood();

    while (!gameOver) {
        draw();
        input();
        logic();
        Sleep(200);
    }

    gotoxy(0, HEIGHT + 3);
    cout << "Game Over! Final Score: " << score << endl;
    system("pause");
    return 0;
}