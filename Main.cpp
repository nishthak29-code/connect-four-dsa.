
#include <iostream>
using namespace std;

const int ROWS = 6;
const int COLS = 7;

char board[ROWS][COLS];

// Initialize the board
void initializeBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
}

// Display the board
void displayBoard() {
    cout << "\n";

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cout << "| " << board[i][j] << " ";
        }
        cout << "|\n";
    }

    cout << "  1   2   3   4   5   6   7\n";
}

// Place a token in a column
bool dropDisc(int col, char player) {

    if (col < 0 || col >= COLS)
        return false;

    for (int row = ROWS - 1; row >= 0; row--) {

        if (board[row][col] == '.') {
            board[row][col] = player;
            return true;
        }
    }

    return false;
}

// Check winner
bool checkWinner(char player) {

    // Horizontal check
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j <= COLS - 4; j++) {

            if (board[i][j] == player &&
                board[i][j+1] == player &&
                board[i][j+2] == player &&
                board[i][j+3] == player)
                return true;
        }
    }

    // Vertical check
    for (int i = 0; i <= ROWS - 4; i++) {
        for (int j = 0; j < COLS; j++) {

            if (board[i][j] == player &&
                board[i+1][j] == player &&
                board[i+2][j] == player &&
                board[i+3][j] == player)
                return true;
        }
    }

    // Diagonal down-right
    for (int i = 0; i <= ROWS - 4; i++) {
        for (int j = 0; j <= COLS - 4; j++) {

            if (board[i][j] == player &&
                board[i+1][j+1] == player &&
                board[i+2][j+2] == player &&
                board[i+3][j+3] == player)
                return true;
        }
    }

    // Diagonal up-right
    for (int i = 3; i < ROWS; i++) {
        for (int j = 0; j <= COLS - 4; j++) {

            if (board[i][j] == player &&
                board[i-1][j+1] == player &&
                board[i-2][j+2] == player &&
                board[i-3][j+3] == player)
                return true;
        }
    }

    return false;
}

// Check draw
bool isDraw() {

    for (int j = 0; j < COLS; j++) {
        if (board[0][j] == '.')
            return false;
    }

    return true;
}

// Main function
int main() {

    initializeBoard();

    char currentPlayer = 'R';
    int column;

    cout << "===== CONNECT FOUR GAME =====\n";
    cout << "Player 1 = R (Red)\n";
    cout << "Player 2 = Y (Yellow)\n";

    while (true) {

        displayBoard();

        cout << "\nPlayer " << currentPlayer;
        cout << ", enter column (1-7): ";

        cin >> column;

        if (cin.fail()) {
            cout << "Please enter a valid number.\n";
            break;
        }

        if (!dropDisc(column - 1, currentPlayer)) {
            cout << "Invalid or full column! Try again.\n";
            continue;
        }

        if (checkWinner(currentPlayer)) {
            displayBoard();
            cout << "\nPlayer " << currentPlayer
                 << " WINS THE GAME!\n";
            break;
        }

        if (isDraw()) {
            displayBoard();
            cout << "\nGAME DRAW!\n";
            break;
        }

        currentPlayer =
            (currentPlayer == 'R') ? 'Y' : 'R';
    }

    return 0;
}
