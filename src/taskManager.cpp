#include "..\include\jsonManager.hpp"

#include <exception>
#include <iostream>
#include <string>

using std::cout;
using std::getline;
using std::cin;
using std::string;

namespace {

// Reads a task number as shown to the user (1-based) and returns
// the vector index (0-based), or -1 if the input is not a valid number
int askTaskIndex(size_t count) {
    cout << "Enter the task number: ";

    string line;
    if (!getline(cin, line))
        return -1;

    try {
        size_t position = 0;
        int number = std::stoi(line, &position);

        if (position != line.size() || number < 1 || static_cast<size_t>(number) > count)
            return -1;

        return number - 1;
    }
    catch (const std::exception&) {
        return -1;
    }
}

}

void TaskManager::createTask() {
    Task newTask;

    cout << "\nTask name: ";
    getline(cin, newTask.name);

    if (newTask.name.empty()) {
        cout << "\nThe name can't be empty!\n";
        return;
    }

    cout << "Task description: ";
    getline(cin, newTask.description);

    tasks.push_back(newTask);

    cout << "\nTask created successfully!\n";
}

void TaskManager::editTask() {
    if (tasks.empty()) {
        cout << "\nThere are no tasks to edit!\n";
        return;
    }

    displayTask();

    int index = askTaskIndex(tasks.size());
    if (index < 0) {
        cout << "\nInvalid task number!\n";
        return;
    }

    Task& task = tasks[index];
    string input;

    cout << "\nNew name (Enter keeps \"" << task.name << "\"): ";
    getline(cin, input);
    if (!input.empty())
        task.name = input;

    cout << "New description (Enter keeps the current one): ";
    getline(cin, input);
    if (!input.empty())
        task.description = input;

    cout << "Status: 1 - Pending, 2 - Completed (Enter keeps \""
         << (task.isCompleted ? "Completed" : "Pending") << "\"): ";
    getline(cin, input);
    if (input == "1")
        task.isCompleted = false;
    else if (input == "2")
        task.isCompleted = true;
    else if (!input.empty())
        cout << "Invalid status, keeping the current one.\n";

    cout << "\nTask updated successfully!\n";
}

void TaskManager::displayTask() const {
    if (tasks.empty()) {
        cout << "\nThere are no tasks!\n";
        return;
    }

    cout << "\n========== TASKS ==========\n";

    for (size_t i = 0; i < tasks.size(); ++i) {
        cout << "\nNumber: " << i + 1 << '\n';
        cout << "Name: " << tasks[i].name << '\n';
        cout << "Description: " << tasks[i].description << '\n';
        cout << "Status: " << (tasks[i].isCompleted ? "Completed" : "Pending") << '\n';
    }
}

void TaskManager::deleteTask() {
    if (tasks.empty()) {
        cout << "\nThere are no tasks to delete!\n";
        return;
    }

    displayTask();

    int index = askTaskIndex(tasks.size());
    if (index < 0) {
        cout << "\nInvalid task number!\n";
        return;
    }

    tasks.erase(tasks.begin() + index);

    cout << "\nTask deleted successfully!\n";
}

std::vector<Task>& TaskManager::getTasks() {
    return tasks;
}

const std::vector<Task>& TaskManager::getTasks() const {
    return tasks;
}