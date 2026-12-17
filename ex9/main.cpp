#include <iostream>
#include <limits>

using namespace std;

class TicTacToe {
private:
    char board[9];
    int currentPlayer;

    void printBoard() const {
        cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
        cout << "Player 1 (X)  -  Player 2 (O)" << endl;
        cout << endl;

        cout << "     ██     ██     " << endl;
        cout << "  " << board[0] << "  ██  " << board[1] << "  ██  " << board[2] << "  " << endl;
        cout << "     ██     ██     " << endl;
        cout << "███████████████████" << endl;

        cout << "     ██     ██     " << endl;
        cout << "  " << board[3] << "  ██  " << board[4] << "  ██  " << board[5] << "  " << endl;
        cout << "     ██     ██     " << endl;
        cout << "███████████████████" << endl;

        cout << "     ██     ██     " << endl;
        cout << "  " << board[6] << "  ██  " << board[7] << "  ██  " << board[8] << "  " << endl;
        cout << "     ██     ██     " << endl;
        cout << endl;
    }

    char getCurrentMark() const {
        return (currentPlayer == 1) ? 'X' : 'O';
    }

    bool isValidMove(int choice) const {
        if (choice < 1 || choice > 9) {
            return false;
        }
        int index = choice - 1;
        return (board[index] != 'X' && board[index] != 'O');
    }

    bool checkWin() const {
        const int winLines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // rows
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // columns
            {0, 4, 8}, {2, 4, 6}             // diagonals
        };

        for (int i = 0; i < 8; i++) {
            int a = winLines[i][0];
            int b = winLines[i][1];
            int c = winLines[i][2];
            if (board[a] == board[b] && board[b] == board[c]) {
                return true;
            }
        }
        return false;
    }

    bool checkDraw() const {
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                return false;
            }
        }
        return true;
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

public:
    TicTacToe() {
        for (int i = 0; i < 9; i++) {
            board[i] = static_cast<char>('1' + i);
        }
        currentPlayer = 1;
    }

    void run() {
        while (true) {
            printBoard();

            int choice;
            cout << "Player " << currentPlayer << ", 請輸入『1~9』的數字：";
            if (!(cin >> choice)) {
                if (cin.eof()) {
                    break;
                }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "請重新輸入下一步" << endl << endl;
                continue;
            }

            if (!isValidMove(choice)) {
                cout << "請重新輸入下一步" << endl << endl;
                continue;
            }

            board[choice - 1] = getCurrentMark();

            if (checkWin()) {
                printBoard();
                cout << "==>Player " << currentPlayer << " win" << endl;
                break;
            }

            if (checkDraw()) {
                printBoard();
                cout << "==>Game draw" << endl;
                break;
            }

            switchPlayer();
        }
    }
};

int main() {
    TicTacToe game;
    game.run();
    return 0;
}
