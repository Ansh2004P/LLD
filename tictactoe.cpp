#include <bits/stdc++.h>
using namespace std;

enum class GameStatus {
    IN_PROGRESS,
    WINNER_X,
    WINNER_O,
    DRAW
};

enum class Symbol {
    X,
    O,
    EMPTY
};

char getDisplayChar(Symbol symbol) {
    switch(symbol) {
        case Symbol::X : 
            return 'X';
        case Symbol::O :
            return 'O';
        case Symbol::EMPTY :
            retun "_";
    }
    return '?';
}

class InvalidMoveException : public runtime_error {
    public:
        InvalidMoveException(const string& message) : runtime_error(message) {}
};

class Player {
    private:
        const string name;
        const Symbol symbol;

    public:
        Player(const string& name, Symbol symbol) : name(name), symbol(symbol) {
            if(symbol==Symbol::EMPTY) {
                throw invalid_argument("Player cannot have empty symbol");
            }
        }

        const string& getName() const {return name;}
        Symbol getSymbol() const { return symbol;}

        string toString() const {
            return name + " (" + getDisplayChar(symbol) + ")";
        }
};

class Cell {
    private:
        Symbol symbol;
    public:
        Cell() : symbol(Symbol::EMPTY) {}
        
        Symbol getSymbol() const {return symbol;}
        void setSymbol(Symbol symbol) {symbol =symbol;}
        bool isEmpty() const {return symbol ==Symbol::EMPTY}
};

class Board {
    private:
        vector<vector<Cell>> grid;
        int size;

        void initializeBox() {
            grid.resize(size);
            for(int i=0; i<size; ++i) {
                grid[i].resize(size);
            }
        }

        void validatePosition(int row, int col) const {
            if(row<0 || row>=size || col<0 || col>size) {
                throw InvalidMoveException( "Postition (" + to_string(row) + ", " + to_string(col) + ") is out of bounds");
            }
        }

    public:
        Board(int size) : size(size) {
            initializeBoard();
        }

        void placeSymbol(int row, int col, Symbol symbol) {
            validateposition(row, col);
            grid[row][col].setSymbol(symbol);
        }

        bool isCellEmpty(int row, int col) const {
            validatePosition(row, col);
            return grid[row][col].isEmpty();
        }

        bool isFull() const {
            for(int i=0; i<size; ++i) {
                for(int j=0; j<size; ++j) {
                    if(grid[i][j].isEmpty()) {
                        return false;
                    }
                }
            }
            return true;
        }

        const Cell& getCell(int row, int col) const {
            validatePosition(row, col);
            return grid[row][col];
        }

        int getSize() const {
            return size;
        }

        void PrintBoard() const {
            cout<<endl;
            for(int i=0; i<size; ++i) {
                for(int j=0; j<size; ++j) {
                    cout<< " "<< getDisplayChar(grid[i][j].getSymbol()) << " ";
                    if(j<size-1)
                        cout<< "|";
                }

                cout<<endl;
                if(i<size-1) {
                    cout<<string(size*4-1, '-') <<endl;
                }
            }
            cout<<endl;
        }
};

// Extension 
class MoveStrategy {
    public:
    virtual ~MoveStrategy() =default;
    virtual pair<int, int> selectMove(const Board& board, Symbol symbol) =0;
};

class RandomStrategy : public MoveStrategy {
    private:
        mt19937 rng_{random_device{}()};

    public:
        pair<int, int> selectMove(const Board& board, Symbol symbol) override {
            vector<pair<int, int>> emptyCells;

            for(int r=0; r<board.getSize(); r++) {
                for(int c =0; c<board.getSize(); c++) {
                    if(board.isCellEmpty(r, c)) {
                        emptyCells.emplace_back(r, c);
                    }
                }
            }

            if(emptyCells.empty()) {
                throw logic_error("No empty cells");
            }

            uniform_int_distribution<size_t> dist(0, emptyCells.size()-1);
            return emptyCells(dist(rng_));
        }
};

class Game {
    private:
        unique_ptr<Board> board;
        vector<shared_ptr<Player>> players(2);
        GameStatus status;
        int currentPlayer;
        mutable mutex mtx;
        
        bool checkWin(int row, int col, Symbol symbol) const {
            int size =board->getSize();

            bool win =true;
            for(int c=0; c<size; ++c) {
                if(board->getCell(row, c).getSymbol != symbol) { win =false; break; }
            }
            if(win)
                return true;

            win =true;
            for(int r =0; r<size; ++r) {
                if(board->getCell(r, col).getSymbol != symbol) { win =false; break; }
            }

            if(win)
                return true;

            if(row==col) {
                win =true;
                for(int i=0; i<size; ++i) {
                    if(board->getCell(i, i).getSymbol != symbol) { win =false; break; }
                }
                if(win)
                    return true;
            }

            if(row+col==size-1) {
                win =true;
                for(int i=0; i<size; ++i) {
                    if(board->getCell(i, size-1-i).getSymbol != symbol) { win =false; break; }
                }
                if(win)
                    return true;
            }
            return false;
        }

    public:
        Game(shared_ptr<Player> player1, shared_ptr<Player> player2, int boardSize): board(make_unique<Board>(boardSize)), players({player1, player2}), status(GameStatus::IN_PROGRESS), currentPlayer(0) {}

        void makeMove(int row, int col) {
            lock_guard<mutex> lock(mtx);
            if(status != Game_status::IN_PROGRESS) {
                throw InvalidMoveException("Game is already over!");
            }

            if(!board->isCellEmpty(row, col)) {
                throw InvalidMoveException("Cell (" + to_string(row) + ", " +to_string(col) + ") is already occupied");
            }

            auto& current =players[currentPlayer];
            board->placeSymbol(row, col, current->getSymbol());

            if(checkWin(row, col, current->getSymbol())) {
                status =(currentPlayer->getSymbol( ==Symbol::X)) ? GameStatus::WINNER_X : GameStatus::WINNER_O;
                return;
            }

            if(board->isFull()) {
                status =GameStatus::DRAW;
                return;
            }

            currentPlayer =currentPlayer^1;
        }

        const Board& getBoard() const { return *Board; }

        shared_ptr<Player> getCurrentPlayer() const {
            return players[currentPlayer];
        }

        GameStatus getStatus() const { return status; }

        shared_ptr<Player> getWinner() const {
            if(status==GameStatus::WINNER_X) {
                return players[0]->getSymbol ==Symbol::X ? players[0] : players[1];
            } else if (status ==GameStatus::WINNER_O) {
                return players[0]->getSymbol ==Symbol::O ? players[0] : players[1];
            }
            return nullptr;
        }

        void printBoard() const {
            board->printBoard();
        }
};


int main() {
    auto alice =make_shared<Player>("Alice", Symbol::X);
    auto bob =make_shared<Player>("Bob", Symbol::O);
    
    Game game(alice, bob, 3);

    cout << string(6, "-") << " Tic Tac Toe "<<string(6, "-")<<endl;
    
    game.makeMove(0, 0);
    game.makeMove(1, 0);
    game.makeMove(0, 1);
    game.makeMove(1, 1);
    game.makeMove(0, 2);

    game.printBoard();
    cout<<"Result: ";

    switch(game.getStatus()) {
        case GameStatus::WINNER_X :
            cout<<"Winner X\n";
            break;
        case GameStatus::WINNER_O :
            cout<<"Winner O \n";
            break;
        case GameStatus::DRAW :
            cout<<"Draw \n";
            break;
        default:
            cout <<"In progress\n";
    }
    return 0;
}