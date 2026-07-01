#include <bits/stdc++.h>
using namespace std;

void flushLine(){
    char ch;
    while (true){
        if (!cin.get(ch)) break;
        if (ch == '\n') break;
    }
}

int readInt(string prompt, int lo, int hi){
    int value;
    bool pruned;
    while (true) {
        pruned = false;
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            flushLine();
            cout << "Invalid input. Please enter a number." << endl;
            pruned = true;
        }
        else {
            flushLine();
            if (value < lo || value > hi) {
                cout << "Value must be between " << lo << " and " << hi << "." << endl;
                pruned = true;
            }
        }
        if (!pruned) break;
    }
    return value;
}

char readMove(string prompt, string allowed){
    string line;
    bool pruned;
    while (true){
        pruned = false;
        cout << prompt;
        cin >> line;
        flushLine();
        if (line.size() != 1){
            cout << "Invalid input. Please enter exactly one character." << endl;
            pruned = true;
        }
        else if (allowed.find(line[0]) == string::npos) {
            cout << "Invalid move. Allowed: " << allowed << endl;
            pruned = true;
        }
        if (!pruned) break;
    }
    return line[0];
}

class Paddle {
public:
    int y, height, score;
    Paddle(int yy, int hh){
        y = yy;
        height = hh;
        score = 0;
    }
    void moveUp(){
        if (y > 1) y--;
    }
    void moveDown(int maxY){
        if (y + height < maxY - 1) y++;
    }
};

class Ball{
public:
    int x, y, dx, dy;
    Ball(int xx, int yy){
        x = xx;
        y = yy;
        dx = 1;
        dy = 1;
    }
    void reset(int xx, int yy, int direction){
        x = xx;
        y = yy;
        dx = direction;
        dy = 1;
    }
};

class Board{
public:
    int width, height;
    vector<vector<char>> grid;
    Board(int w, int h){
        width = w;
        height = h;
        grid.assign(height, vector<char>(width, ' '));
    }
    void clear(){
        for (int i = 0; i < height; i++){
            for (int j = 0; j < width; j++){
                grid[i][j] = ' ';
            }
        }
    }
    void drawBorder(){
        for (int j = 0; j < width; j++){
            grid[0][j] = '-';
            grid[height - 1][j] = '-';
        }
        for (int i = 0; i < height; i++){
            grid[i][0] = '|';
            grid[i][width - 1] = '|';
        }
        grid[0][0] = '+';
        grid[0][width - 1] = '+';
        grid[height - 1][0] = '+';
        grid[height - 1][width - 1] = '+';
    }
    void drawPaddle(int x, Paddle &p) {
        for (int i = 0; i < p.height; i++) {
            int yy = p.y + i;
            if (yy > 0 && yy < height - 1)  grid[yy][x] = '|';
        }
    }
    void drawBall(Ball &b) {
        if (b.y > 0 && b.y < height - 1 && b.x >= 0 && b.x < width) grid[b.y][b.x] = 'O';
    }
    void render(int scoreLeft, int scoreRight){
        cout << endl;
        cout << "  PLAYER 1 [" << scoreLeft << "]      PONG      [" << scoreRight << "] PLAYER 2" << endl;
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++){
                cout << grid[i][j];
            }
            cout << endl;
        }
    }
};

class Game {
public:
    int width, height, winScore, leftX, rightX;
    Board board;
    Paddle left, right;
    Ball ball;
    bool running;

    Game(int w, int h, int ws) : board(w, h), left(0, 4), right(0, 4), ball(w / 2, h / 2) {
        width = w;
        height = h;
        winScore = ws;
        leftX = 1;
        rightX = w - 2;
        running = true;
        int paddleHeight = h / 4;
        if (paddleHeight < 2) paddleHeight = 2;

        int playable = height - 3;
        if (paddleHeight > playable) paddleHeight = playable;

        left.height = paddleHeight;
        right.height = paddleHeight;
        left.y = (height - paddleHeight) / 2;
        right.y = (height - paddleHeight) / 2;
    }

    void applyMove(char mv, Paddle &p) {
        if (mv == 'w' || mv == 'i')  p.moveUp();
        else if (mv == 's' || mv == 'k') p.moveDown(height);
    }

    void updateBall() {
        ball.x += ball.dx;
        ball.y += ball.dy;

        if (ball.y <= 1) {
            ball.y = 1;
            ball.dy = -ball.dy;
        }
        else if (ball.y >= height - 2){
            ball.y = height - 2;
            ball.dy = -ball.dy;
        }

        if (ball.dx < 0 && ball.x <= leftX + 1 && ball.y >= left.y && ball.y < left.y + left.height){
            ball.x = leftX + 1;
            ball.dx = -ball.dx;
        }

        if (ball.dx > 0 && ball.x >= rightX - 1 && ball.y >= right.y && ball.y < right.y + right.height){
            ball.x = rightX - 1;
            ball.dx = -ball.dx;
        }

        if (ball.x < 0){
            right.score++;
            ball.reset(width / 2, height / 2, 1);
        }

        else if (ball.x >= width){
            left.score++;
            ball.reset(width / 2, height / 2, -1);
        }
    }

    void draw() {
        board.clear();
        board.drawBorder();
        board.drawPaddle(leftX, left);
        board.drawPaddle(rightX, right);
        board.drawBall(ball);
        board.render(left.score, right.score);
    }

    void play(){
        draw();
        while (running){
            char m1 = readMove("Player 1 move (w=up, s=down, n=stay, q=quit): ", "wsnq");
            if (m1 == 'q') {
                running = false;
                break;
            }
            char m2 = readMove("Player 2 move (i=up, k=down, n=stay, q=quit): ", "iknq");
            if (m2 == 'q'){
                running = false;
                break;
            }
            applyMove(m1, left);
            applyMove(m2, right);
            updateBall();
            draw();

            if (left.score >= winScore || right.score >= winScore){
                cout << (left.score >= winScore ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!") << endl;
                running = false;
            }
        }
    }
};

int main(){
    cout << "=== TWO PLAYER PONG (TURN-BASED) ===" << endl;
    int w = readInt("Enter board width (20-60): ", 20, 60);
    int h = readInt("Enter board height (10-30): ", 10, 30);
    int ws = readInt("Enter winning score (1-20): ", 1, 20);

    Game game(w, h, ws);
    game.play();

    cout << "Final Score -> Player1: " << game.left.score << "  Player2: " << game.right.score << endl;
    cout << "Thanks for playing!" << endl;
    return 0;
}