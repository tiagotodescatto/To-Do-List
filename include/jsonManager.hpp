#pragma once

#include "task.hpp"

#include <vector>

class TaskManager {
public:
    void createTask();
    void editTask();
    void displayTask() const;
    void deleteTask();

    std::vector<Task>& getTasks();
    const std::vector<Task>& getTasks() const;

private:
    std::vector<Task> tasks;
};