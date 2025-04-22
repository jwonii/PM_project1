#include <cstdio>
#include <iostream>
#include <vector>
#include <utility>
#include <cmath>

#include "player.h"
#include "board.h"

using std::endl;
using std::cin;
using std::cout;
using std::vector;
using std::pair;
using std::max;
using std::min;
using std::pow;

class Game {
public:
    Game(int gameMode); 
    void turnPass();
    void printBoard();
    void printBombMap();
    bool move(int newRow, int newCol);
    void bomb(int bombType, int depth);
    bool checkEndCondition();

    bool canKihunMove();
    bool canGuardMove();

    void bomb1 (int row, int col, int depth);
    void bomb2 (int row, int col, int depth);
    void bomb3 (int row, int col, int depth);

    // Mutators (setters)
    void setTurn(int nextTurn);
    void setBoard(int gameMode);

    // Accessors (getters)
    int getTurn();
    int getWinner();
    Board& getBoard();
    Player& getKihun();
    Player& getGuard();

private:
    const int MAX_TURN = 20;
    int gameMode;
    int turn;
    Board mainGameBoard;
    Player Kihun;
    Player Guard;
    int winner;
};

Game::Game(int gameMode) : gameMode(gameMode) {
    Game::setTurn(0);
    Game::setBoard(gameMode);
    // Set the player initialization
    Kihun = Player(0,0);
    Guard = Player(mainGameBoard.getBoardSize()-1, mainGameBoard.getBoardSize()-1);
    return;
}

int Game::getTurn() { 
    return turn;
}

Player& Game::getGuard() {
    return Guard;
}

Player& Game::getKihun() {
    return Kihun;
}

Board& Game::getBoard() {
    return mainGameBoard;
}

int Game::getWinner() {
    return winner;
}

void Game::turnPass() {
    setTurn(turn + 1);
    return; 
}

void Game::printBoard() {
    /* Change this code as you need */
    /* Do not break empty blocks for foramt or endl */

    for(int i=0;i<mainGameBoard.getBoardSize();i++){
        for(int j=0;j<mainGameBoard.getBoardSize();j++){
            if (Kihun.getRow() == i && Kihun.getCol() == j){
                cout << 'K' << " ";
            }
            else if (Guard.getRow() == i && Guard.getCol() == j){
                cout << 'G' << " ";
            }
            else {
                cout << mainGameBoard.getBlockArray()[i][j].getHeight() << " ";
            }
        }
        cout << endl;
    }
}

void Game::setTurn(int nextTurn){
    // Set the turn functions
    if (nextTurn >= 0 && nextTurn <= MAX_TURN){
        turn = nextTurn;
    }
    else {
        cout << "Turn should be not negative" << endl;
    }    
    return; 
}

void Game::setBoard(int gameMode){
    // Game mode dependent
    if (gameMode == 1){
        mainGameBoard = Board(9);

    }
    else if(gameMode == 2){
        mainGameBoard = Board(15);
    }

    else if(gameMode == 3){
        mainGameBoard = Board(21);
    }

    else if(gameMode == 4){
        mainGameBoard = Board(27);
    }

    else {
        cout << "Game mode not expected number input";
    }    
    return; 
}

bool Game::move(int newRow, int newCol){
    /* Your code needs to start here*/
    /*
    Movement
    Kihun: Chess knight
    Guard: Directly Around (8-direction)

    Please refer to the slide for each movement

    if newRow, newCol that user gives are not available, return false
    else, move the Player and set to the newRow, newCol. Then return true
    
    */
    

    if (newRow < 0 || newRow >= getBoard().getBoardSize() || newCol < 0 || newCol >= getBoard().getBoardSize()) {
        return false;
    }
    else if (mainGameBoard.getBlockArray()[newRow][newCol].getHeight() == 0) {
        return false;
    }
    else {
        if (turn % 2 == 0) {
            int dr = abs(Kihun.getRow() - newRow);
            int dc = abs(Kihun.getCol() - newCol);
            if (((dr == 1 && dc == 2) || (dr == 2 && dc == 1)) && (newRow != Guard.getRow() || newCol != Guard.getCol())) {
                Kihun.setRow(newRow);
                Kihun.setCol(newCol);
                return true;
            }
            else {
                return false;
            }

        }
        else {
            int dr = abs(Guard.getRow() - newRow);
            int dc = abs(Guard.getCol() - newCol);
            if (((dr == 1 && dc == 0) || (dr == 0 && dc == 1) || (dr == 1 && dc == 1)) && (newRow != Kihun.getRow() || newCol != Kihun.getCol())) {
                Guard.setRow(newRow);
                Guard.setCol(newCol);
                return true;
            }
            else {
                return false;
            }

        }
    }
}

bool Game::canKihunMove() {
    vector<pair<int, int>> kmoves = {
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}
    };
    int kcurrow = Kihun.getRow(), kcurcol = Kihun.getCol();
    int gcurrow = Guard.getRow(), gcurcol = Guard.getCol();
    for (auto [i, j] : kmoves) {
        if (kcurrow + i < 0 || kcurcol + j < 0 || kcurrow + i >= getBoard().getBoardSize() || kcurcol + j >= getBoard().getBoardSize() || mainGameBoard.getBlockArray()[kcurrow + i][kcurcol + j].getHeight() == 0 || (kcurrow + i == gcurrow && kcurcol + j == gcurcol)) {
            continue;
        }
        else {
            return true;
        }
    }
    return false;
}

bool Game::canGuardMove() {
    vector<pair<int, int>> gmoves = {
        {-1, -1}, {-1, 1}, {1, -1}, {1, 1}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}  
    };
    int kcurrow = Kihun.getRow(), kcurcol = Kihun.getCol();
    int gcurrow = Guard.getRow(), gcurcol = Guard.getCol();
    for (auto [i, j] : gmoves) {
        if (gcurrow + i < 0 || gcurcol + j < 0 || gcurrow + i >= getBoard().getBoardSize() || gcurcol + j >= getBoard().getBoardSize() || mainGameBoard.getBlockArray()[gcurrow + i][gcurcol + j].getHeight() == 0 || (gcurrow + i == kcurrow && gcurcol + j == kcurcol)) {
            continue;
        }
        else {
            return true;
        }
    }
    return false;
}

bool Game::checkEndCondition(){
    /* Your code needs to start here*/
    /* 
    You need to check conditions to decide whether the game ended or not

    1) A player reached the ground(0)
    2) A player cannot move anymore
    3) The turn reached MAX_TURN(20)

    If the both of the player reach to the end condition
    We need to compare the score

    If the game ended we need to set winner at here
    -1: Draw
    0: Kihun win
    1: Guard win
    */
    if (turn >= 20) {
        if (Kihun.getScore() > Guard.getScore()) winner = 0;
        else if (Kihun.getScore() < Guard.getScore()) winner = 1;
        else winner = -1;
        return true;
    }
    else {
        int kcurrow = Kihun.getRow(), kcurcol = Kihun.getCol();
        int gcurrow = Guard.getRow(), gcurcol = Guard.getCol();
        int kheight = mainGameBoard.getBlockArray()[kcurrow][kcurcol].getHeight();
        int gheight = mainGameBoard.getBlockArray()[gcurrow][gcurcol].getHeight();
        if (kheight == 0 && gheight != 0) {
            if (canKihunMove() && !canGuardMove()) {
                if (Kihun.getScore() > Guard.getScore()) winner = 0;
                else if (Kihun.getScore() < Guard.getScore()) winner = 1;
                else winner = -1;
                return true;
            }
            else if (!canKihunMove() && !canGuardMove()) {
                if (Kihun.getScore() > Guard.getScore()) winner = 0;
                else if (Kihun.getScore() < Guard.getScore()) winner = 1;
                else winner = -1;
                return true;
            }
            winner = 1;
            return true;
        }
        else if (kheight != 0 && gheight == 0) {
            if (!canKihunMove() && canGuardMove()) {
                if (Kihun.getScore() > Guard.getScore()) winner = 0;
                else if (Kihun.getScore() < Guard.getScore()) winner = 1;
                else winner = -1;
                return true;
            }
            else if (!canKihunMove() && !canGuardMove()) {
                if (Kihun.getScore() > Guard.getScore()) winner = 0;
                else if (Kihun.getScore() < Guard.getScore()) winner = 1;
                else winner = -1;
                return true;
            }
            winner = 0;
            return true;
        }
        else if (kheight == 0 && gheight == 0) {
            if (Kihun.getScore() > Guard.getScore()) winner = 0;
            else if (Kihun.getScore() < Guard.getScore()) winner = 1;
            else winner = -1;
            return true;
        }
        return false;
    }    
}

void Game::bomb1(int row, int col, int depth) {
    if (depth == 0) return;
    if (depth == 1) {
        if (row >= 0 && row < getBoard().getBoardSize() && col >= 0 && col < getBoard().getBoardSize()) {
            int before = mainGameBoard.getBlockArray()[row][col].getHeight();
            if (mainGameBoard.getBombMap()[row][col] == 0) {
                mainGameBoard.setBombMap(row, col, max(0,depth));
                int tempBomb = mainGameBoard.getBombMap()[row][col];
                int tempMain = mainGameBoard.getBlockArray()[row][col].getHeight();
                mainGameBoard.setBlockArray(row, col, max(0, tempMain - tempBomb));
            }
            else {
                int was = mainGameBoard.getBombMap()[row][col];
                if (was >= depth) {
                    return;
                }
                else {
                    mainGameBoard.setBombMap(row, col, depth);
                    int tempBomb = mainGameBoard.getBombMap()[row][col];
                    int tempMain = mainGameBoard.getBlockArray()[row][col].getHeight();
                    mainGameBoard.setBlockArray(row, col, max(0, tempMain + was - tempBomb));
                }
                //score update 가 두번됨 -> 이전 blockarray 와 현재 blockarray 값을 비교해서 하면 될 듯
            }
            int after = mainGameBoard.getBlockArray()[row][col].getHeight();
            if (turn % 2 == 0) Kihun.setScore(Kihun.getScore() + before - after);
            else Guard.setScore(Guard.getScore() + before - after);
        }    
    }
    else {
        for (int i = row - depth + 1; i < row + depth; i++) {
            for (int j = col - depth + 1; j < col + depth; j++) {
                if (i < 0 || i >= getBoard().getBoardSize() || j < 0 || j >= getBoard().getBoardSize()) continue;
                int before = mainGameBoard.getBlockArray()[i][j].getHeight();
                if (mainGameBoard.getBombMap()[i][j] == 0) {
                    mainGameBoard.setBombMap(i, j, max(0,depth));
                    int tempBomb = mainGameBoard.getBombMap()[i][j];
                    int tempMain = mainGameBoard.getBlockArray()[i][j].getHeight();
                    mainGameBoard.setBlockArray(i, j, max(0,tempMain - tempBomb));
                }
                else {
                    int was = mainGameBoard.getBombMap()[i][j];
                    if (was >= depth) {
                        continue;
                    }
                    else {
                        mainGameBoard.setBombMap(i, j, depth);
                        int tempBomb = mainGameBoard.getBombMap()[i][j];
                        int tempMain = mainGameBoard.getBlockArray()[i][j].getHeight();
                        mainGameBoard.setBlockArray(i, j, max(0, tempMain + was - tempBomb));
                    }
                }
                int after = mainGameBoard.getBlockArray()[i][j].getHeight();
                if (turn % 2 == 0) Kihun.setScore(Kihun.getScore() + before - after);
                else Guard.setScore(Guard.getScore() + before - after);
            }
        }
        bomb1(row - 2*(depth-1), col, depth - 1);
        bomb1(row + 2*(depth-1), col, depth - 1);
        bomb1(row, col - 2*(depth-1), depth - 1);
        bomb1(row, col + 2*(depth-1), depth - 1);
    }
}

void Game::bomb2(int row, int col, int depth) {
    if (depth == 0) return;
    if (row >= 0 && row < getBoard().getBoardSize() && col >= 0 && col < getBoard().getBoardSize()) {
        if (mainGameBoard.getBombMap()[row][col] == 0) {
            mainGameBoard.setBombMap(row, col, max(0, depth));
            int tempBomb = mainGameBoard.getBombMap()[row][col];
            int tempMain = mainGameBoard.getBlockArray()[row][col].getHeight();
            mainGameBoard.setBlockArray(row, col, max(0, tempMain - tempBomb));
            if (turn % 2 == 0) Kihun.setScore(Kihun.getScore() + tempMain - mainGameBoard.getBlockArray()[row][col].getHeight());
            else Guard.setScore(Guard.getScore() + tempMain - mainGameBoard.getBlockArray()[row][col].getHeight());
        }
    }
    int step = (int)pow(3, depth - 2);
    bomb2(row + step, col + step, depth - 1);
    bomb2(row + step, col - step, depth - 1);
    bomb2(row - step, col + step, depth - 1);
    bomb2(row - step, col - step, depth - 1);

}

void Game::bomb3(int row, int col, int depth) {
    if (depth == 0) return;
    if (depth == 1) {
        vector<pair<int, int>> cross {
            {row-1, col+0}, {row+1, col+0}, {row+0, col-1}, {row+0, col+1}
        };
        for (auto [i,j] : cross) {
            if (i >= 0 && i < getBoard().getBoardSize() && j >= 0 && j < getBoard().getBoardSize()) {
                if (mainGameBoard.getBombMap()[i][j] == 0) {
                    mainGameBoard.setBombMap(i, j, depth);
                    int tempBomb = mainGameBoard.getBombMap()[i][j];
                    int tempMain = mainGameBoard.getBlockArray()[i][j].getHeight();
                    mainGameBoard.setBlockArray(i, j, max(0, tempMain - tempBomb));
                    if (turn % 2 == 0) Kihun.setScore(Kihun.getScore() + min(tempBomb, tempMain));
                    else Guard.setScore(Guard.getScore() + min(tempBomb, tempMain));
                }
            }
        }
    }
    else {
        bomb3(row-pow(3, depth -1), col, depth -1);
        bomb3(row+pow(3, depth -1), col, depth -1);
        bomb3(row, col-pow(3, depth -1), depth -1);
        bomb3(row, col+pow(3, depth -1), depth -1);
    }
}

void Game::bomb(int bombType, int depth){
    /* Your code needs to start here*/
    /* Implement each bomb type and modify the board accordingly*/
    /*
    bomb type 0: square 
    bomb type 1: Recursively calling left, top, right, down
    bomb type 2: Recurisvely calling but diagonal
    bomb type 3: Recursively calling left, top, right, down but, damage 1

    Please refer to the slide for each bomb type

    After bomb function, mainBoard should be modified accordingly
    Also, the score should be updated after bomb damage
    
    If depth <= 0 there would be no damage
    (It will be regarded as passing the turn)
    Don't forget to reset the bombMap to 0
    */
    int kcurrow = Kihun.getRow(), kcurcol = Kihun.getCol();
    int gcurrow = Guard.getRow(), gcurcol = Guard.getCol();
    switch (bombType)
    {
    case 0:
        for (int i = 0; i < getBoard().getBoardSize(); i++) {
            for (int j = 0; j < getBoard().getBoardSize(); j++) {
                mainGameBoard.setBombMap(i, j, 0);
            }
        }    
        if (turn % 2 == 0) {
            if (depth == 0) return;
            for (int i = -(depth -1); i < depth; i++) {
                for (int j = -(depth -1); j < depth; j++) {
                    if (kcurrow + i >= 0 && kcurrow + i < getBoard().getBoardSize() && kcurcol + j >= 0 && kcurcol + j < getBoard().getBoardSize()) {
                        mainGameBoard.setBombMap(kcurrow + i, kcurcol + j, max(0,depth));
                    }
                }
            }
            for (int i = 0; i < getBoard().getBoardSize(); i++) {
                for (int j = 0; j < getBoard().getBoardSize(); j++) {
                    int tempMain;
                    int tempBomb;
                    tempBomb = mainGameBoard.getBombMap()[i][j];
                    tempMain = mainGameBoard.getBlockArray()[i][j].getHeight();
                    mainGameBoard.setBlockArray(i, j, max(0,tempMain - tempBomb));
                    Kihun.setScore(Kihun.getScore() + tempMain - mainGameBoard.getBlockArray()[i][j].getHeight());
                }
            }
        }
        else {
            if (depth == 0) return;
            for (int i = -(depth -1); i < depth; i++) {
                for (int j = -(depth -1); j < depth; j++) {
                    if (gcurrow + i >= 0 && gcurrow + i < getBoard().getBoardSize() && gcurcol + j >= 0 && gcurcol + j < getBoard().getBoardSize()) {
                        mainGameBoard.setBombMap(gcurrow + i, gcurcol + j, max(0,depth));
                    }
                }
            }
            for (int i = 0; i < getBoard().getBoardSize(); i++) {
                for (int j = 0; j < getBoard().getBoardSize(); j++) {
                    int tempMain;
                    int tempBomb;
                    tempBomb = mainGameBoard.getBombMap()[i][j];
                    tempMain = mainGameBoard.getBlockArray()[i][j].getHeight();
                    mainGameBoard.setBlockArray(i, j, max(0,tempMain - tempBomb));
                    Guard.setScore(Guard.getScore() + tempMain - mainGameBoard.getBlockArray()[i][j].getHeight());
                }
            }
        }
        break;
    case 1:
        for (int i = 0; i < getBoard().getBoardSize(); i++) {
            for (int j = 0; j < getBoard().getBoardSize(); j++) {
                mainGameBoard.setBombMap(i, j, 0);
            }
        }    
        if (turn % 2 == 0) bomb1(kcurrow, kcurcol, depth);
        else bomb1(gcurrow, gcurcol, depth);
        break;
    case 2:
        for (int i = 0; i < getBoard().getBoardSize(); i++) {
            for (int j = 0; j < getBoard().getBoardSize(); j++) {
                mainGameBoard.setBombMap(i, j, 0);
            }
        } 
        if (turn % 2 == 0) bomb2(kcurrow, kcurcol, depth);
        else bomb2(gcurrow, gcurcol, depth);
        break;
    case 3:
        for (int i = 0; i < getBoard().getBoardSize(); i++) {
            for (int j = 0; j < getBoard().getBoardSize(); j++) {
                mainGameBoard.setBombMap(i, j, 0);
            }
        }
        if (turn % 2 == 0) bomb3(kcurrow, kcurcol, depth);
        else bomb3(gcurrow, gcurcol, depth);
        break;
    }
}

void Game::printBombMap(){
    /* Change this code as you need */
    /* Do not break empty blocks for foramt or endl */
    int curBoardSize = mainGameBoard.getBoardSize();
    for(int i=0;i<curBoardSize; i++){
        for(int j=0;j<curBoardSize; j++){
            if (mainGameBoard.getBombMap()[i][j] > 0){
                cout << mainGameBoard.getBombMap()[i][j] << " ";
            }
            else {
                cout << 0 << " ";
            }
        }
        cout << "          " ;

        for(int j=0;j<curBoardSize; j++){
            if (Kihun.getRow() == i && Kihun.getCol() == j){
                cout << 'K' << " ";
            }
            else if (Guard.getRow() == i && Guard.getCol() == j){
                cout << 'G' << " ";
            }
            else {
                cout << mainGameBoard.getBlockArray()[i][j].getHeight() << " ";
            }
        }
        cout << endl;
    }
    return;
}


