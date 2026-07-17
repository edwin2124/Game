/*
    Tic Tac Toe - Console Mini Game (C++)
    --------------------------------------
    Demonstrates: arrays, loops, conditional logic, functions, replay loop.

    Modes:
      1. Two Player (Player X vs Player O)
      2. Single Player (Player X vs Computer O - random valid move)

    Compile:
      g++ -std=c++11 -o tictactoe main.cpp
    Run:
      ./tictactoe
*/

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const char EMPTY = ' ';
const char PLAYER_X = 'X';
const char PLAYER_O = 'O';

// ---------- Board display ----------
void printBoard(char board[3][3]) {
    cout << "\n";
    for (int row = 0; row < 3; row++) {
        cout << "   " << board[row][0] << " | " << board[row][1] << " | " << board[row][2] << "\n";
        if (row < 2) cout << "  ---+---+---\n";
    }
    cout << "\n";
}

void printPositionGuide() {
    cout << "Positions are numbered 1-9, left to right, top to bottom:\n";
    cout << "   1 | 2 | 3\n";
    cout << "  ---+---+---\n";
    cout << "   4 | 5 | 6\n";
    cout << "  ---+---+---\n";
    cout << "   7 | 8 | 9\n\n";
}

// ---------- Board setup ----------
void resetBoard(char board[3][3]) {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            board[r][c] = EMPTY;
}

// Convert a 1-9 position to row/col
void positionToRowCol(int pos, int &row, int &col) {
    pos -= 1;
    row = pos / 3;
    col = pos % 3;
}

bool isValidMove(char board[3][3], int pos) {
    if (pos < 1 || pos > 9) return false;
    int row, col;
    positionToRowCol(pos, row, col);
    return board[row][col] == EMPTY;
}

// ---------- Win / Draw detection ----------
bool checkWin(char board[3][3], char player) {
    // Rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }
    // Diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;

    return false;
}

bool isBoardFull(char board[3][3]) {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] == EMPTY) return false;
    return true;
}

// ---------- Move input ----------
int getPlayerMove(char board[3][3], char player) {
    int pos;
    while (true) {
        cout << "Player " << player << ", enter your move (1-9): ";
        if (!(cin >> pos)) {
            if (cin.eof()) {
                cout << "\nNo more input detected. Exiting game.\n";
                exit(0);
            }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        if (!isValidMove(board, pos)) {
            cout << "That move is invalid or already taken. Try again.\n";
            continue;
        }
        return pos;
    }
}

int getComputerMove(char board[3][3]) {
    int pos;
    do {
        pos = (rand() % 9) + 1;
    } while (!isValidMove(board, pos));
    return pos;
}

void applyMove(char board[3][3], int pos, char player) {
    int row, col;
    positionToRowCol(pos, row, col);
    board[row][col] = player;
}

// ---------- Game loop ----------
void playGame(bool vsComputer) {
    char board[3][3];
    resetBoard(board);

    char currentPlayer = PLAYER_X;
    bool gameOver = false;

    printPositionGuide();
    printBoard(board);

    while (!gameOver) {
        int move;

        if (vsComputer && currentPlayer == PLAYER_O) {
            move = getComputerMove(board);
            cout << "Computer (O) plays position " << move << ".\n";
        } else {
            move = getPlayerMove(board, currentPlayer);
        }

        applyMove(board, move, currentPlayer);
        printBoard(board);

        if (checkWin(board, currentPlayer)) {
            if (vsComputer && currentPlayer == PLAYER_O)
                cout << "Computer (O) wins! Better luck next time.\n";
            else
                cout << "Player " << currentPlayer << " wins! Congratulations!\n";
            gameOver = true;
        } else if (isBoardFull(board)) {
            cout << "It's a draw! The board is full.\n";
            gameOver = true;
        } else {
            currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }
}

int chooseMode() {
    int choice;
    while (true) {
        cout << "Choose game mode:\n";
        cout << "  1. Two Player (X vs O)\n";
        cout << "  2. Single Player (X vs Computer)\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid choice. Please enter 1 or 2.\n\n";
            continue;
        }
        if (choice != 1 && choice != 2) {
            cout << "Invalid choice. Please enter 1 or 2.\n\n";
            continue;
        }
        return choice;
    }
}

bool askReplay() {
    char answer;
    while (true) {
        cout << "Play again? (y/n): ";
        if (!(cin >> answer)) {
            if (cin.eof()) return false;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        answer = tolower(answer);
        if (answer == 'y') return true;
        if (answer == 'n') return false;
        cout << "Please enter 'y' or 'n'.\n";
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    cout << "=====================================\n";
    cout << "        TIC TAC TOE - CONSOLE\n";
    cout << "=====================================\n\n";

    bool playAgain = true;
    while (playAgain) {
        int mode = chooseMode();
        bool vsComputer = (mode == 2);

        playGame(vsComputer);

        playAgain = askReplay();
        cout << "\n";
    }

    cout << "Thanks for playing! Goodbye.\n";
    return 0;
}
