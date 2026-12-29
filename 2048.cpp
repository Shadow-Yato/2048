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
