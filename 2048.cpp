#include <conio.h>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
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
        } else {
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
 
