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
