// Tic Tac Toe - console game in C++17
// Concepts: 2D arrays, loops, conditionals, functions, input validation.
// Build:  g++ -std=c++17 -Wall -o tictactoe tictactoe.cpp
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

const int N = 3;
char board[N][N];

// ---------- Board ----------
void resetBoard() {
    char c = '1';
    for (int r = 0; r < N; ++r)
        for (int col = 0; col < N; ++col)
            board[r][col] = c++;          // cells show their number 1-9
}

void drawBoard() {
    cout << "\n";
    for (int r = 0; r < N; ++r) {
        cout << "     ";
        for (int c = 0; c < N; ++c) {
            cout << ' ' << board[r][c] << ' ';
            if (c < N - 1) cout << '|';
        }
        cout << '\n';
        if (r < N - 1) cout << "     ---+---+---\n";
    }
    cout << "\n";
}

bool isFree(int r, int c) { return board[r][c] != 'X' && board[r][c] != 'O'; }

bool placeMark(int cell, char mark) {      // cell is 1..9
    if (cell < 1 || cell > 9) return false;
    int r = (cell - 1) / N, c = (cell - 1) % N;
    if (!isFree(r, c)) return false;
    board[r][c] = mark;
    return true;
}

// ---------- Win / draw detection ----------
bool hasWon(char m) {
    for (int i = 0; i < N; ++i) {
        if (board[i][0] == m && board[i][1] == m && board[i][2] == m) return true;  // row
        if (board[0][i] == m && board[1][i] == m && board[2][i] == m) return true;  // column
    }
    if (board[0][0] == m && board[1][1] == m && board[2][2] == m) return true;      // diagonal
    if (board[0][2] == m && board[1][1] == m && board[2][0] == m) return true;      // anti-diagonal
    return false;
}

bool boardFull() {
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            if (isFree(r, c)) return false;
    return true;
}

// ---------- Computer player ----------
// Priority: win now > block opponent > centre > random corner > any free cell.
int findWinningCell(char m) {
    for (int cell = 1; cell <= 9; ++cell) {
        int r = (cell - 1) / N, c = (cell - 1) % N;
        if (!isFree(r, c)) continue;
        char saved = board[r][c];
        board[r][c] = m;
        bool win = hasWon(m);
        board[r][c] = saved;                // undo the trial move
        if (win) return cell;
    }
    return 0;
}

int computerMove(char me, char opp) {
    int cell = findWinningCell(me);
    if (cell) return cell;
    cell = findWinningCell(opp);
    if (cell) return cell;
    if (isFree(1, 1)) return 5;
    int corners[4] = {1, 3, 7, 9};
    int start = rand() % 4;
    for (int i = 0; i < 4; ++i) {
        int c = corners[(start + i) % 4];
        if (isFree((c - 1) / N, (c - 1) % N)) return c;
    }
    for (int c = 1; c <= 9; ++c)
        if (isFree((c - 1) / N, (c - 1) % N)) return c;
    return 0;
}

// ---------- Input ----------
int readCell(const string& who) {
    while (true) {
        cout << who << ", choose a cell (1-9): ";
        string s;
        if (!getline(cin, s)) exit(0);
        if (s.size() == 1 && s[0] >= '1' && s[0] <= '9') {
            int cell = s[0] - '0';
            if (isFree((cell - 1) / N, (cell - 1) % N)) return cell;
            cout << "  That cell is taken.\n";
        } else {
            cout << "  Enter a single digit from 1 to 9.\n";
        }
    }
}

bool askYesNo(const string& q) {
    while (true) {
        cout << q << " (y/n): ";
        string s;
        if (!getline(cin, s)) return false;
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
    }
}

int askMode() {
    while (true) {
        cout << "1. Two players\n2. Play against computer\nChoose mode: ";
        string s;
        if (!getline(cin, s)) exit(0);
        if (s == "1") return 1;
        if (s == "2") return 2;
        cout << "  Enter 1 or 2.\n";
    }
}

// ---------- One round ----------
// Returns 'X' or 'O' for a win, 'D' for a draw.
char playRound(int mode, string names[2]) {
    resetBoard();
    char marks[2] = {'X', 'O'};
    int turn = 0;                          // X always starts
    while (true) {
        drawBoard();
        char m = marks[turn];
        int cell;
        if (mode == 2 && turn == 1) {
            cell = computerMove('O', 'X');
            cout << names[1] << " plays " << cell << ".\n";
        } else {
            cell = readCell(names[turn] + " (" + string(1, m) + ")");
        }
        placeMark(cell, m);
        if (hasWon(m)) { drawBoard(); return m; }
        if (boardFull()) { drawBoard(); return 'D'; }
        turn = 1 - turn;
    }
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    cout << "===== TIC TAC TOE =====\n";
    int mode = askMode();

    string names[2] = {"Player 1", "Player 2"};
    if (mode == 2) names[1] = "Computer";

    int wins[2] = {0, 0}, draws = 0;
    do {
        char result = playRound(mode, names);
        if (result == 'D') {
            cout << "It's a draw!\n";
            ++draws;
        } else {
            int w = (result == 'X') ? 0 : 1;
            ++wins[w];
            if (mode == 2) cout << (w == 0 ? "You win! Congratulations!\n" : "Computer wins. You lose!\n");
            else           cout << names[w] << " wins!\n";
        }
        cout << "\nScore -> " << names[0] << " (X): " << wins[0]
             << " | " << names[1] << " (O): " << wins[1]
             << " | Draws: " << draws << "\n\n";
    } while (askYesNo("Play again?"));

    cout << "Thanks for playing!\n";
    return 0;
}
