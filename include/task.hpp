#pragma once

#include <string>

using namespace std;

struct Task {
    string name;
    string description;
    bool isCompleted = false;
};