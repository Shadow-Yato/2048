#include <conio.h>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <chrono>
#include <thread>
#include <random>
#include <string>
#include <vector>

using Board = std::vector<std::vector<int>>;

enum Direction { UP, DOWN, LEFT, RIGHT };

struct State {
    Board board;
    long long score;
    std::mt19937 generator;
};
// Сдвигает одну линию к её началу и складывает одинаковые плитки
bool slideLine(std::vector<int>& line, long long& score) {
    std::vector<int> result;
    bool canMerge = false;
    for (int value : line) {
        if (value == 0) {
            continue;
        }
        if (canMerge && result.back() == value) {
            result.back() *= 2;
            score += result.back();
            canMerge = false;
        }
        else {
            result.push_back(value);
            canMerge = true;
        }
    }
    result.resize(line.size(), 0);
    bool changed = result != line;
    line = result;
    return changed;
}
// Возвращает клетку с номером position в линии index, считая от края сдвига
int& cellAt(Board& board, Direction direction, int index, int position) {
    int height = static_cast<int>(board.size());
    int width = static_cast<int>(board[0].size());
    if (direction == LEFT) {
        return board[index][position];
    }
    if (direction == RIGHT) {
        return board[index][width - 1 - position];
    }
    if (direction == UP) {
        return board[position][index];
    }
    return board[height - 1 - position][index];
}

bool makeMove(Board& board, Direction direction, long long& score) {
    bool horizontal = direction == LEFT || direction == RIGHT;
    int height = static_cast<int>(board.size());
    int width = static_cast<int>(board[0].size());
    int lines = horizontal ? height : width;
    int length = horizontal ? width : height;
    bool changed = false;

    for (int i = 0; i < lines; ++i) {
        std::vector<int> line(length);
        for (int j = 0; j < length; ++j) {
            line[j] = cellAt(board, direction, i, j);
        }
        if (slideLine(line, score)) {
            changed = true;
        }
        for (int j = 0; j < length; ++j) {
            cellAt(board, direction, i, j) = line[j];
        }
    }
    return changed;
}
void addTile(Board& board, std::mt19937& generator) {
    std::vector<int*> empty;
    for (auto& row : board) {
        for (int& value : row) {
            if (value == 0) {
                empty.push_back(&value);
            }
        }
    }
    if (empty.empty()) {
        return;
    }
    std::uniform_int_distribution<std::size_t> pick(0, empty.size() - 1);
    *empty[pick(generator)] = 2;
}

bool hasTile(const Board& board, int target) {
    for (const auto& row : board) {
        for (int value : row) {
            if (value >= target) {
                return true;
            }
        }
    }
    return false;
}
bool hasMoves(const Board& board) {
    const Direction all[] = { UP, DOWN, LEFT, RIGHT };
    for (Direction direction : all) {
        Board copy = board;
        long long unused = 0;
        if (makeMove(copy, direction, unused)) {
            return true;
        }
    }
    return false;
}

void draw(const State& state, int target) {
    std::system("cls");
    int cellWidth = static_cast<int>(std::to_string(target).size()) + 1;
    if (cellWidth < 3) {
        cellWidth = 3;
    }
    std::string border(state.board[0].size() * cellWidth, '-');

    std::cout << "SCORE: " << state.score << "   TARGET: " << target << '\n';
    std::cout << '+' << border << "+\n";
    for (const auto& row : state.board) {
        std::cout << '|';
        for (int value : row) {
            std::string text = value == 0 ? "." : std::to_string(value);
            std::cout << std::setw(cellWidth) << text;
        }
        std::cout << "|\n";
    }
    std::cout << '+' << border << "+\n";
    std::cout << "Arrows - move, Z - undo, Esc - quit\n";
}
bool isValidSize(int height, int width) {
    return height >= 1 && height <= 20 && width >= 1 && width <= 20
        && height * width >= 2;
}

bool isPowerOfTwo(int value) {
    return value >= 2 && (value & (value - 1)) == 0;
}

void resetInput() {
    if (std::cin.eof()) {
        std::exit(1);
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    int height = 0;
    int width = 0;

    std::cout << "You need to enter 3 numbers: height, width and target.\n";
    std::cout << "Press Enter after each number.\n\n";

    while (true) {
        std::cout << "1/3. Field height (1-20): ";
        while (!(std::cin >> height) || height < 1 || height > 20) {
            resetInput();
            std::cout << "Invalid height! Enter a number from 1 to 20: ";
        }

        std::cout << "2/3. Field width (1-20): ";
        while (!(std::cin >> width) || width < 1 || width > 20) {
            resetInput();
            std::cout << "Invalid width! Enter a number from 1 to 20: ";
        }

        if (isValidSize(height, width)) {
            break;
        }
        std::cout << "Field 1x1 is too small! Try again.\n";
    }

    int target = 0;
    std::cout << "3/3. Target tile (power of two, e.g. 2048): ";
    while (!(std::cin >> target) || !isPowerOfTwo(target)) {
        resetInput();
        std::cout << "Invalid target! Enter 2, 4, 8, ..., 2048: ";
    }

    std::cout << "\nLoading field, please wait..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));
    

    State state = { Board(height, std::vector<int>(width, 0)), 0,
                   std::mt19937(std::random_device{}()) };
    addTile(state.board, state.generator);
    addTile(state.board, state.generator);

    State previous = state;
    bool canUndo = false;
    bool quit = false;
    draw(state, target);

    while (!quit && !hasTile(state.board, target) && hasMoves(state.board)) {
        int key = _getch();

        if (key == 27) {
            quit = true;
        }
        else if (key == 'z' || key == 'Z') {
            if (canUndo) {
                state = previous;
                canUndo = false;
                draw(state, target);
            }
        }
        else if (key == 0 || key == 224) {
            int arrow = _getch();
            Direction direction;
            if (arrow == 72) {
                direction = UP;
            }
            else if (arrow == 80) {
                direction = DOWN;
            }
            else if (arrow == 75) {
                direction = LEFT;
            }
            else if (arrow == 77) {
                direction = RIGHT;
            }
            else {
                continue;
            }

            State before = state;
            if (makeMove(state.board, direction, state.score)) {
                previous = before;
                canUndo = true;
                addTile(state.board, state.generator);
                draw(state, target);
            }
        }
    }
    if (hasTile(state.board, target)) {
        std::cout << "You win! ";
    }
    else if (!quit) {
        std::cout << "Game over! ";
    }
    std::cout << "Score: " << state.score << '\n';
    std::system("pause");
    return 0;
}
