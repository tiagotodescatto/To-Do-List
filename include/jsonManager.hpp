#pragma once

#include "task.hpp"

#include <vector>
#include <string>

class Json {
public:
    Json();

    void loadTasks(std::vector<Task>& tasks);
    void saveTasks(const std::vector<Task>& tasks);
};
