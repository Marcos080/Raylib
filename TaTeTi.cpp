#include "raylib.h"

const int screenWidth = 600;
const int screenHeight = 600;

int board[3][3] = {0}; 
int currentPlayer = 1;
bool gameOver = false;
int winner = 0;

int CheckWinner() {

    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 && board[i][0] == board[i][1] && board[i][1] == board[i][2]) return board[i][0];
        if (board[0][i] != 0 && board[0][i] == board[1][i] && board[1][i] == board[2][i]) return board[0][i];
    }
   
    if (board[0][0] != 0 && board[0][0] == board[1][1] && board[1][1] == board[2][2]) return board[0][0];
    if (board[0][2] != 0 && board[0][2] == board[1][1] && board[1][1] == board[2][0]) return board[0][2];


    bool full = true;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == 0) full = false;

    if (full) return -1; 
    return 0; 
}

int main() {
    InitWindow(screenWidth, screenHeight, "Ta-Te-Ti con raylib");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (!gameOver) {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mouse = GetMousePosition();
                int row = mouse.y / (screenHeight / 3);
                int col = mouse.x / (screenWidth / 3);

                if (board[row][col] == 0) {
                    board[row][col] = currentPlayer;
                    currentPlayer = (currentPlayer == 1) ? 2 : 1;
                }

                int result = CheckWinner();
                if (result != 0) {
                    gameOver = true;
                    winner = result;
                }
            }
        } else {
            if (IsKeyPressed(KEY_R)) {
               
                for (int i = 0; i < 3; i++)
                    for (int j = 0; j < 3; j++)
                        board[i][j] = 0;
                currentPlayer = 1;
                gameOver = false;
                winner = 0;
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        
        for (int i = 1; i < 3; i++) {
            DrawLine(i * (screenWidth / 3), 0, i * (screenWidth / 3), screenHeight, BLACK);
            DrawLine(0, i * (screenHeight / 3), screenWidth, i * (screenHeight / 3), BLACK);
        }

        
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int cell = board[i][j];
                int cellWidth = screenWidth / 3;
                int cellHeight = screenHeight / 3;
                int x = j * cellWidth;
                int y = i * cellHeight;

                if (cell == 1) {
                    
                    DrawLine(x + 20, y + 20, x + cellWidth - 20, y + cellHeight - 20, RED);
                    DrawLine(x + 20, y + cellHeight - 20, x + cellWidth - 20, y + 20, RED);
                } else if (cell == 2) {
                    
                    DrawCircle(x + cellWidth / 2, y + cellHeight / 2, cellWidth / 2 - 20, BLUE);
                }
            }
        }

        if (gameOver) {
            if (winner == -1) {
                DrawText("Empate!", screenWidth/2 - 80, screenHeight/2 - 20, 40, DARKGREEN);
            } else {
                DrawText(TextFormat("Gano jugador %d!", winner), screenWidth/2 - 150, screenHeight/2 - 20, 40, MAROON);
            }
            DrawText("Presiona R para reiniciar", screenWidth/2 - 180, screenHeight/2 + 40, 20, GRAY);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
