#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define b_size 9
#define m_count 10

typedef struct {
    bool ism;
    bool isr;
    bool isf;
    int minenext;
} cell;


void startb                (cell board[b_size][b_size]);
void placem                (cell board[b_size][b_size]);
void calculateAdjacentMines(cell board[b_size][b_size]);
void showBoard           (cell board[b_size][b_size], bool showMines);
void revealCell            (cell board[b_size][b_size], int row, int col);
void toggleFlag            (cell board[b_size][b_size], int row, int col);
bool isValidMove           (int row, int col);
bool isMineClicked         (cell board[b_size][b_size], int row, int col);
bool checkWinCondition     (cell board[b_size][b_size]);
void revealAllMines        (cell board[b_size][b_size]);
void gameOverScreen     (bool won);

int main() {
    cell board[b_size][b_size];
    int row, col;
    char action;
    bool gameOver = false;
    bool won = false;

    
    startb(board);
    placem(board);
    calculateAdjacentMines(board);





printf("\n");
    printf("  __  __ _ _ __   ___  _____      _____  ___ _ __   ___ _ __ \n");
    printf(" |  \\/  (_) '_ \\ / _ \\/ __\\ \\ /\\ / / _ \\/ _ \\ '_ \\ / _ \\ '__|\n");
    printf(" | |\\/| | | | | |  __/\\__ \\\\ V  V /  __/  __/ |_) |  __/ |   \n");
    printf(" |_|  |_|_|_| |_|\\___||___/ \\_/\\_/ \\___|\\___| .__/ \\___|_|   \n");
    printf("                                            |_|              \n");
    printf("\n");


   
    printf(" _____________________________________________           \n");
    printf("|                                             |          \n");
    printf("|   ******* Welcome to Minesweeper *******    |          \n");
    printf("|-------------------------------------------- |          \n");
    printf("| Instructions:                               |          \n");  
    printf("|      Enter 'r' to reveal a cell             |          \n");
    printf("|      Enter 'f' to flag/unflag a cell        |          \n");
    printf("|      Enter row and column numbers (0-8)     |          \n");
    printf("|      The board is 9x9 with 10 mines         |          \n");
    printf("|_____________________________________________|          \n");
    
    while (!gameOver) {
        showBoard(board, false);

      
        printf("\nEnter action (r/f) followed by row and column (0-8): ");
        printf("r = reveal, f = flag\n");
        scanf(" %c %d %d", &action, &row, &col);

        
        if (!isValidMove(row, col)) {
            printf("Invalid input\n Row and column must be between 0 and 8.\n");
            continue;
        }

       
        if (action == 'r' || action == 'R') {
            if (board[row][col].isf) {
                printf("Cell is flagged. Unflag it first if you want to reveal.\n");
                continue;
            }

            if (isMineClicked(board, row, col)) {
                gameOver = true;
                won = false;
                revealAllMines(board);
            } else {
                revealCell(board, row, col);
                if (checkWinCondition(board)) {
                    gameOver = true;
                    won = true;
                    revealAllMines(board);
                }
            }
        } else if (action == 'f' || action == 'F') {
            toggleFlag(board, row, col);
        } else {
            printf("Invalid action \n Use 'r' to reveal or 'f' to flag.\n");
        }
    }

 
    showBoard(board, true);
    gameOverScreen(won);

    return 0;
}
void startb(cell board[b_size][b_size]) {
    for (int i = 0; i < b_size; i++) {
        for (int j = 0; j < b_size; j++) {
            board[i][j].ism = false;
            board[i][j].isr = false;
            board[i][j].isf = false;
            board[i][j].minenext = 0;
        }
    }
}


void placem(cell board[b_size][b_size]) {
    srand(time(NULL));
    int minesPlaced = 0;

    while (minesPlaced < m_count) {
        int row = rand() % b_size;
        int col = rand() % b_size;

        if (!board[row][col].ism) {
            board[row][col].ism = true;
            minesPlaced++;
        }
    }
}

void calculateAdjacentMines(cell board[b_size][b_size]) {
    for (int i = 0; i < b_size; i++) {
        for (int j = 0; j < b_size; j++) {
            if (board[i][j].ism) continue;

            int count = 0;
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    if (di == 0 && dj == 0) continue; // Skip the current cell
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < b_size && nj >= 0 && nj <b_size && board[ni][nj].ism) {
                        count++;
                    }
                }
            }
            board[i][j] . minenext = count;
        }
    }
}

void showBoard(cell board[b_size][b_size], bool showMines) {
    printf("\n   ");
    for (int j = 0; j < b_size; j++) {
        printf(" %d ", j);
    }
    printf("\n");

    for (int i = 0; i <b_size; i++) {
        printf(" %d ", i);
        for (int j = 0; j < b_size; j++) {
            if (board[i][j].isr || showMines) {
                if (board[i][j].ism) {
                    printf(" * ");
                } else {
                    printf(" %d ", board[i][j].minenext);
                }
            } else if (board[i][j].isf) {
                printf(" F ");
            } else {
                printf(" - ");
            }
        }
        printf("\n");
    }
}

void revealCell(cell board[b_size][b_size], int row, int col) {
    if (row < 0 || row >= b_size || col < 0 || col >= b_size || 
        board[row][col]. isr  || board[row][col].isf) {
        return;
    }

    board[row][col].isr = true;

  
    if (board[row][col].minenext == 0) {
        for (int di = -1; di <= 1; di++) {
            for (int dj = -1; dj <= 1; dj++) {
                if (di == 0 && dj == 0) continue;
                revealCell(board, row + di, col + dj);
            }
        }
    }
}

void toggleFlag(cell board[b_size][b_size], int row, int col) {
    if (board[row][col].isr) {
        printf("Cannot flag a revealed cell.\n");
        return;
    }
    board[row][col].isf = !board[row][col].isf;
}

bool isValidMove(int row, int col) {
    return row >= 0 && row < b_size && col >= 0 && col < b_size;
}

bool isMineClicked(cell board[b_size][b_size], int row, int col) {
    return board[row][col].ism;
}

bool checkWinCondition(cell board[b_size][b_size]) {
    for (int i = 0; i < b_size; i++) {
        for (int j = 0; j < b_size; j++) {
            if (!board[i][j].ism && !board[i][j].isr) {
                return false;
            }
        }
    }
    return true;
}

void revealAllMines(cell board[b_size][b_size]) {
    for (int i = 0; i < b_size; i++) {
        for (int j = 0; j <b_size; j++) {
            if (board[i][j].ism) {
                board[i][j].isr = true;
            }
        }
    }
}

void gameOverScreen(bool won) {
    if (won) {
        printf("\nCongratulations! You've won!\n");
    } else {
        printf("\nGame Over! You hit a mine.\n");
    }
}
