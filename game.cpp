#include <iostream>
#include <windows.h>
#include <conio.h>

using namespace std;

// Maze Dimensions
const int WIDTH = 70;
const int HEIGHT = 22;

// Enemy Positions
int gX = 2, gY = 3, gDX = 1;          // Glitch (Back/Forth)
int aX = 35, aY = 2, aDY = 1;         // Anchor (Up/Down)
int mX = 55, mY = 18, mDX = -1;       // Mirror (Back/Forth)

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Open Maze with very few hurdles
void drawMaze() {
    gotoxy(0, 0);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Boundary Walls
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) 
                cout << "W";
            // Simple Hurdles (Kam hurdles)
            else if ((i == 7 && j > 10 && j < 25) || (i == 14 && j > 40 && j < 55))
                cout << "=";
            else if (j == 30 && i > 15 && i < 20)
                cout << "|";
            else 
                cout << " ";
        }
        cout << endl;
    }
}

// Enemy 1: The Glitch (Cube) - Horizontal Movement
void moveGlitch() {
    // Erase
    gotoxy(gX, gY); cout << "  "; gotoxy(gX, gY+1); cout << "  ";
    
    // Logic: Back and Forth across the whole maze
    if (gX >= WIDTH - 4 || gX <= 2) gDX *= -1;
    gX += gDX;

    // Draw //
    gotoxy(gX, gY);   cout << "[]"; 
    gotoxy(gX, gY+1); cout << "/\\"; 
}

// Enemy 2: The Anchor (Octahedron) - Vertical Movement
void moveAnchor() {
    // Erase
    gotoxy(aX, aY); cout << "  "; gotoxy(aX, aY+1); cout << "  ";
    
    // Logic: Up and Down across the whole maze 
    if (aY >= HEIGHT - 3 || aY <= 1) aDY *= -1;
    aY += aDY;

    // Draw 
    gotoxy(aX, aY);   cout << "<>"; 
    gotoxy(aX, aY+1); cout << "||"; 
}

// Enemy 3: The Mirror (Tetrahedron) - Back and Forth
void moveMirror() {
    // Erase
    gotoxy(mX, mY); cout << "   "; gotoxy(mX, mY+1); cout << "   ";
    
    // Logic: Horizontal Movement 
    if (mX >= WIDTH - 5 || mX <= 2) mDX *= -1;
    mX += mDX;

    // Draw [cite: 38]
    gotoxy(mX, mY);   cout << "o^o"; 
    gotoxy(mX, mY+1); cout << "/ \\"; 
}

int main() {
    // Hide cursor
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hOut, &cursorInfo);

    system("cls");
    drawMaze(); // Maze draw once

    while(true) {
        moveGlitch(); // Back/Forth
        moveAnchor(); // Up/Down 
        moveMirror(); // Back/Forth 

        Sleep(60); 

        if (_kbhit()) {
            if (_getch() == 27) break; 
        }
    }
    return 0;
}
