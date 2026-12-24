
#include "taskManager.hpp"

#include <iostream>
#include <limits>

using namespace std;

void TaskManager::createTask() {
    Task newTask;

    cout << "\nTask name: ";
    getline(cin, newTask.name);

    cout << "Task description: ";
    getline(cin, newTask.description);

    newTask.isCompleted = false;

    tasks.push_back(newTask);

    cout << "\nTask created successfully!\n";
}

void TaskManager::editTask() {
    if (tasks.empty()) {
        cout << "\nThere are no tasks to edit!\n";
        return;
    }

    displayTask();

    cout << "\nEnter the task index: ";

    int index;
    cin >> index;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid input!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (index < 0 || index >= static_cast<int>(tasks.size())) {
        cout << "\nInvalid task index!\n";
        return;
    }

    Task& task = tasks[index];

    cout << "\nNew task name: ";
    getline(cin, task.name);

    cout << "New task description: ";
    getline(cin, task.description);

    cout << "\nTask updated successfully!\n";
}

void TaskManager::displayTask() {
    if (tasks.empty()) {
        cout << "\nThere are no tasks!\n";
        return;
    }

    cout << "\n========== TASKS ==========\n";

    for (size_t i = 0; i < tasks.size(); i++) {
        cout << "\nIndex: " << i << '\n';
        cout << "Name: " << tasks[i].name << '\n';
        cout << "Description: " << tasks[i].description << '\n';
        cout << "Status: "
             << (tasks[i].isCompleted ? "Completed" : "Pending")
             << '\n';
    }
}

void TaskManager::deleteTask() {
    if (tasks.empty()) {
        cout << "\nThere are no tasks to delete!\n";
        return;
    }

    displayTask();

    cout << "\nEnter the task index: ";

    int index;
    cin >> index;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid input!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (index < 0 || index >= static_cast<int>(tasks.size())) {
        cout << "\nInvalid task index!\n";
        return;
    }

    tasks.erase(tasks.begin() + index);

    cout << "\nTask deleted successfully!\n";
}

int TaskManager::stringToNumber(string input) {
    try {
        size_t position;
        int number = stoi(input, &position);

        if (position != input.size()) {
            return -1;
        }

        return number;
    }
    catch (const exception&) {
        return -1;
    }
}

std::vector<Task>& TaskManager::getTasks() {
    return tasks;
}

const std::vector<Task>& TaskManager::getTasks() const {
    return tasks;
}