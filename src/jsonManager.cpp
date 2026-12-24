#include "..\include\jsonManager.hpp"
#include "..\include\taskManager.hpp"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using nlohmann::json;
using std::cerr;
using std::string;
using std::vector;

namespace {
const char* kFileName = "tasks.json";
}

Json::Json() {}

bool Json::loadTasks(vector<Task>& tasks) {
    std::ifstream file(kFileName);

    if (!file.is_open()) {
        // First run: create an empty list
        std::ofstream newFile(kFileName);
        if (!newFile.is_open()) {
            cerr << "Failed to create tasks.json\n";
            return false;
        }
        newFile << "[]";
        return true;
    }

    try {
        json data = json::parse(file);

        if (!data.is_array()) {
            cerr << "Invalid JSON structure!\n";
            return false;
        }

        // Parse into a separate vector first, so a broken file
        // doesn't leave the in-memory list half-filled
        vector<Task> loaded;
        for (const auto& item : data) {
            Task task;
            task.name = item.at("name").get<string>();
            task.description = item.at("description").get<string>();
            task.isCompleted = item.at("isCompleted").get<bool>();
            loaded.push_back(task);
        }

        tasks = loaded;
        return true;
    }
    catch (const json::exception& e) {
        cerr << "Error reading tasks.json: " << e.what() << '\n';
        return false;
    }
}

bool Json::saveTasks(const vector<Task>& tasks) const {
    json array = json::array();

    for (const Task& task : tasks) {
        array.push_back({
            {"name", task.name},
            {"description", task.description},
            {"isCompleted", task.isCompleted}
        });
    }

    std::ofstream file(kFileName);
    if (!file.is_open()) {
        cerr << "Failed to open tasks.json!\n";
        return false;
    }

    file << array.dump(4);
    return file.good();
}