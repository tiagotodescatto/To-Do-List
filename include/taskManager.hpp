#pragma once

#include "task.hpp"

#include <string>
#include <vector>
#include <cstddef>

using namespace std;

class TaskManager {
    private:
        vector<Task> tasks;
        
    public:
        void createTask();
        void editTask();
        void displayTask();
        void deleteTask();
        int stringToNumber(string string);
        vector<Task>& getTasks();
        const vector<Task>& getTasks() const;
};