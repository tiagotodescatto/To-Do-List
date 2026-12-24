#pragma once

#include "task.hpp"

#include <vector>

class Json {
public:
    Json();

    bool loadTasks(std::vector<Task>& tasks);
    bool saveTasks(const std::vector<Task>& tasks) const;
};