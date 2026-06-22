#include <bits/stdc++.h>
using namespace std;

struct MoveNode {
    int col;
    int row;
    char player;
    MoveNode* next;
};

void flushLine() {
    char ch;
    while (true) {
        if (!cin.get(ch)) {
            break;
        }
        if (ch == '\n') {
            break;
        }
    }
}

int readInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            flushLine();
            cout << "Invalid input, please enter a number.\n";
            continue;
        }
        flushLine();
        break;
    }
    return value;
}

bool readYesNo(string prompt) {
    string answer;
    while (true) {
        cout << prompt;
        cin >> answer;
        flushLine();
        if (answer == "y" || answer == "Y") {
            return true;
        }
        if (answer == "n" || answer == "N") {
            return false;
        }
        cout << "Invalid input, please enter y or n.\n";
    }
}

MoveNode* makeMoveNode(int col, int row, char player) {
    MoveNode* node = new MoveNode();
    node->col = col;
    node->row = row;
    node->player = player;
    node->next = nullptr;
    return node;
}

void freeList(MoveNode* head) {
    while (head != nullptr) {
        MoveNode* next = head->next;
        delete head;
        head = next;
    }
}

void buildLogQueue(MoveNode* head, queue<string>& q) {
    int moveNum = 1;
    while (head != nullptr) {
        string msg = "Move " + to_string(moveNum) + ": Player " + string(1, head->player) + " -> column " + to_string(head->col + 1) + ", row " + to_string(head->row + 1);
        q.push(msg);
        head = head->next;
        moveNum++;
    }
}

vector<vector<char>> initBoard(int rows, int cols) {
    vector<vector<char>> board(rows, vector<char>(cols, '.'));
    return board;
}

void printBoard(vector<vector<char>>& board, int rows, int cols) {
    cout << "\n";
    int i = 0;
    while (i < rows) {
        int j = 0;
        while (j < cols) {
            cout << board[i][j] << " ";
            j++;
        }
        cout << "\n";
        i++;
    }
    int k = 0;
    while (k < cols) {
        cout << k + 1 << " ";
        k++;
    }
    cout << "\n";
}

bool dropPiece(vector<vector<char>>& board, vector<int>& colHeight, int rows, int col, char player, int& outRow) {
    if (colHeight[col] >= rows) {
        return false;
    }
    int row = rows - 1 - colHeight[col];
    board[row][col] = player;
    colHeight[col] = colHeight[col] + 1;
    outRow = row;
    return true;
}

bool checkWin(vector<vector<char>>& board, int rows, int cols, int row, int col, char player) {
    int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int i = 0;
    while (i < 4) {
        int dr = dirs[i][0];
        int dc = dirs[i][1];
        int count = 1;
        bool pruned = false;
        int r = row + dr;
        int c = col + dc;
        while (!pruned) {
            if (r < 0 || r >= rows || c < 0 || c >= cols || board[r][c] != player) {
                pruned = true;
            } else {
                count++;
                r = r + dr;
                c = c + dc;
            }
        }
        r = row - dr;
        c = col - dc;
        pruned = false;
        while (!pruned) {
            if (r < 0 || r >= rows || c < 0 || c >= cols || board[r][c] != player) {
                pruned = true;
            } 
            else {
                count++;
                r = r - dr;
                c = c - dc;
            }
        }
        if (count >= 4) {
            return true;
        }
        i++;
    }
    return false;
}

int main() {
    int rows = 6;
    int cols = 7;
    int scoreX = 0;
    int scoreO = 0;
    int draws = 0;
    bool keepPlaying = true;

    cout << "Welcome to Connect 4!\n";
    while (keepPlaying) {
        vector<vector<char>> board = initBoard(rows, cols);
        vector<int> colHeight(cols, 0);
        stack<int> moveStack;
        queue<string> logQueue;
        MoveNode* head = nullptr;
        MoveNode* tail = nullptr;

        char currentPlayer = 'X';
        bool gameOver = false;
        int totalMoves = 0;
        int maxMoves = rows * cols;

        while (!gameOver) {
            printBoard(board, rows, cols);
            int col;
            while (true) {
                string prompt = "Player ";
                prompt = prompt + currentPlayer + ", choose column (1-" + to_string(cols) + "): ";
                col = readInt(prompt);
                if (col < 1 || col > cols) {
                    cout << "Column out of range, try again.\n";
                    continue;
                }
                col = col - 1;
                if (colHeight[col] >= rows) {
                    cout << "Column full, try again.\n";
                    continue;
                }
                break;
            }

            int row = 0;
            dropPiece(board, colHeight, rows, col, currentPlayer, row);
            moveStack.push(col);
            totalMoves++;

            MoveNode* node = makeMoveNode(col, row, currentPlayer);
            if (head == nullptr) {
                head = node;
                tail = node;
            } 
            else {
                tail->next = node;
                tail = node;
            }

            if (checkWin(board, rows, cols, row, col, currentPlayer)) {
                printBoard(board, rows, cols);
                cout << "Player " << currentPlayer << " wins!\n";
                if (currentPlayer == 'X') {
                    scoreX++;
                } else {
                    scoreO++;
                }
                gameOver = true;
            } 
            else if (totalMoves >= maxMoves) {
                printBoard(board, rows, cols);
                cout << "Board full, it's a draw!\n";
                draws++;
                gameOver = true;
            } 
            else {
                if (currentPlayer == 'X') {
                    currentPlayer = 'O';
                }
                else {
                    currentPlayer = 'X';
                }
            }
        }

        buildLogQueue(head, logQueue);
        cout << "\nMove log:\n";
        while (!logQueue.empty()) {
            cout << logQueue.front() << "\n";
            logQueue.pop();
        }

        stack<int> reverseStack;
        while (!moveStack.empty()) {
            reverseStack.push(moveStack.top());
            moveStack.pop();
        }

        cout << "\nScore -> X: " << scoreX << "  O: " << scoreO << "  Draws: " << draws << "\n";
        freeList(head);
        keepPlaying = readYesNo("\nPlay again? (y/n): ");
    }

    cout << "\nFinal Score -> X: " << scoreX << "  O: " << scoreO << "  Draws: " << draws << "\n";
    cout << "Thanks for playing!\n";

    return 0;
}