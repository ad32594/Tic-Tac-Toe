// Tic Tac Toe.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

const int BOARD_SIZE = 3;
const char EMPTY_CELL = '*';
const char PLAYER_1_TOKEN = 'X';
const char PLAYER_2_TOKEN = 'O';

enum GameState { PLAY, TIE, X_WIN, O_WIN };

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void displayBoard(const char board[BOARD_SIZE][BOARD_SIZE]);
void getLocation(int& row, int& col, const char board[BOARD_SIZE][BOARD_SIZE]);
void placeToken(char token, char board[BOARD_SIZE][BOARD_SIZE]);
string checkForWinner(char token, const char board[BOARD_SIZE][BOARD_SIZE]);
GameState getBoardState(char token, const char board[BOARD_SIZE][BOARD_SIZE]);


int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);

    char currentToken = PLAYER_1_TOKEN;
    GameState state = PLAY;

    while (state == PLAY) {
        displayBoard(board);
        cout << "Player " << currentToken << "'s turn." << endl;

        placeToken(currentToken, board);

        state = getBoardState(currentToken, board);

        if (state == PLAY) {
            currentToken = (currentToken == PLAYER_1_TOKEN) ? PLAYER_2_TOKEN : PLAYER_1_TOKEN;
        }
    }

    displayBoard(board);
    if (state == X_WIN) cout << "Player X wins!" << endl;
    else if (state == O_WIN) cout << "Player O wins!" << endl;
    else if (state == TIE) cout << "It's a tie!" << endl;

    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            board[r][c] = EMPTY_CELL;
        }
    }
}

void displayBoard(const char board[BOARD_SIZE][BOARD_SIZE]) {
    cout << "\n  1 2 3" << endl; 
    for (int r = 0; r < BOARD_SIZE; ++r) {
        cout << r + 1 << " "; 
        for (int c = 0; c < BOARD_SIZE; ++c) {
            cout << board[r][c] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

void placeToken(char token, char board[BOARD_SIZE][BOARD_SIZE]) {
    int row, col;
    getLocation(row, col, board);
    board[row - 1][col - 1] = token;
}

void getLocation(int& row, int& col, const char board[BOARD_SIZE][BOARD_SIZE]) {
    bool locationIsValid = false;

    while (!locationIsValid) {
        cout << "Enter row (1-3) and column (1-3) separated by space: ";
        if (!(cin >> row >> col)) {
            cout << "Invalid input. Please enter numbers only." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (row < 1 || row > 3 || col < 1 || col > 3) {
            cout << "Location out of bounds. Row and column must be between 1 and 3." << endl;
        }
        else if (board[row - 1][col - 1] != EMPTY_CELL) {
            cout << "That cell is already occupied. Try again." << endl;
        }
        else {
            locationIsValid = true;
        }
    }
    
}

GameState getBoardState(char token, const char board[BOARD_SIZE][BOARD_SIZE]) {
    string checkResult = checkForWinner(token, board);

    if (checkResult == "WINNER") {
        return (token == PLAYER_1_TOKEN) ? X_WIN : O_WIN;
    }
    else if (checkResult == "SPACE_LEFT") {
        return PLAY; 
    }
    else { 
        return TIE; 
    }
}

string checkForWinner(char token, const char board[BOARD_SIZE][BOARD_SIZE]) {
    bool winnerFound = false;

    for (int i = 0; i < BOARD_SIZE; ++i) {
        if (board[i][0] == token && board[i][1] == token && board[i][2] == token) {
            winnerFound = true;
            break;
        }
        if (board[0][i] == token && board[1][i] == token && board[2][i] == token) {
            winnerFound = true;
            break;
        }
    }

    if (!winnerFound) {
        if (board[0][0] == token && board[1][1] == token && board[2][2] == token) {
            winnerFound = true;
        }
        else if (board[0][2] == token && board[1][1] == token && board[2][0] == token) {
            winnerFound = true;
        }
    }

    if (winnerFound) {
        return "WINNER";
    }

    bool spaceLeft = false;
    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            if (board[r][c] == EMPTY_CELL) {
                spaceLeft = true;
                break;
            }
        }
        if (spaceLeft) break;
    }

    if (spaceLeft) {
        return "SPACE_LEFT";
    }
    else {
        return "NO_SPACE";
    }
}
