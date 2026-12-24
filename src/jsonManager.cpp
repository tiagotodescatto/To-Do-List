
#include "jsonManager.hpp"

#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>

using namespace std;
using nlohmann::json;

Json::Json() {}

void Json::loadTasks(vector<Task>& tasks) {
    ifstream jsonFile("tasks.json");

    if (!jsonFile.is_open()) {
        ofstream newFile("tasks.json");

        if (!newFile.is_open()) {
            cerr << "Failed to create tasks.json\n";
            return;
        }

        newFile << "[]";
        newFile.close();

        return;
    }

    try {
        json jsonData = json::parse(jsonFile);

        if (!jsonData.is_array()) {
            cerr << "Invalid JSON structure!\n";
            return;
        }

        tasks.clear();

        for (const auto& taskData : jsonData) {
            Task task;

            task.name = taskData.at("name").get<string>();
            task.description = taskData.at("description").get<string>();
            task.isCompleted = taskData.at("isCompleted").get<bool>();

            tasks.push_back(task);
        }
    }
    catch (const json::exception& e) {
        cerr << "Error reading JSON: " << e.what() << '\n';
    }
}

void Json::saveTasks(const vector<Task>& tasks) {
    json jsonTasks = json::array();

    for (const Task& task : tasks) {
        jsonTasks.push_back({
            {"name", task.name},
            {"description", task.description},
            {"isCompleted", task.isCompleted}
        });
    }

    ofstream jsonFile("tasks.json");

    if (!jsonFile.is_open()) {
        cerr << "Failed to open tasks.json!\n";
        return;
    }

    jsonFile << jsonTasks.dump(4);
}
