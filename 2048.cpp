#include <iostream>
#include <Windows.h>
#include <random>
#include <thread>
#include <chrono>
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

short screenWidth = 80;
short screenHeight = 30;
int fieldWidth;
int fieldHeight;
int* field = nullptr;