#include <iostream>
#include<windows.h>
using namespace std;

class TicTacToe {
private:
    char board[3][3];
    char player;

public:
    TicTacToe() {
        char pos = '1';
        for (int i=0; i<3; i++)
            for (int j=0; j<3; j++)
                board[i][j] = pos++;
        player = 'X';
    }

    void drawBoard() {
        cout << "\n";
        for (int i=0; i<3; i++) {
            cout << " ";
            for (int j=0; j<3; j++) {
                cout << board[i][j];
                if (j < 2) cout << " | ";
            }
            cout << "\n";
            if (i < 2) cout << "---|---|---\n";
        }
        cout << "\n";
    }

    bool checkWin() {
        for (int i=0; i<3; i++) {
            if ((board[i][0]==player && board[i][1]==player && board[i][2]==player) ||
                (board[0][i]==player && board[1][i]==player && board[2][i]==player))
                return true;
        }
        if ((board[0][0]==player && board[1][1]==player && board[2][2]==player) ||
            (board[0][2]==player && board[1][1]==player && board[2][0]==player))
            return true;
        return false;
    }

    bool checkDraw() {
        for (int i=0; i<3; i++)
            for (int j=0; j<3; j++)
                if (board[i][j] != 'X' && board[i][j] != 'O')
                    return false;
        return true;
    }

    void play() {
        int move;
        while (true) {
            drawBoard();
            cout << "Player " << player << ", enter your move (1-9): ";
            cin >> move;

            int r = (move-1)/3, c = (move-1)%3;
            if (move < 1 || move > 9 || board[r][c]=='X' || board[r][c]=='O') {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            board[r][c] = player;

            if (checkWin()) {
                drawBoard();
                cout << "Player " << player << " WINS! \n";
                break;
            }
            if (checkDraw()) {
                drawBoard();
                cout << "It's a DRAW! \n";
                break;
            }

            player = (player=='X') ? 'O' : 'X';
        }
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}

