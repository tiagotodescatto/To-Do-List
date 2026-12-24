#include <exception>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <nlohmann/json.hpp>

using nlohmann::json;
using namespace std;

struct Task {
    string name;
    string description;
    bool isCompleted;
};

vector<Task> tasks = {}; // Initializes empty tasks vector

void loadTasks(){
    ifstream jsonFile("tasks.json");

    if (!jsonFile.is_open()){
        ofstream newFile("tasks.json");
        if (!newFile.is_open()){
            cerr << "Failed to create tasks.json\n";
        }

        newFile << "[]";
        newFile.close();
        
        return;
    }

    try {
        json jsonData = json::parse(jsonFile);

        if (!jsonData.contains("tasks") || !jsonData["tasks"].is_array()){
            cerr << "Invalid JSON structure!\n";
            return;
        }

        for (const auto& taskData : jsonData["tasks"]){
            Task task;

            task.name = taskData.at("name").get<string>();
            task.description = taskData.at("description").get<string>();
            task.isCompleted = taskData.at("isCompleted").get<bool>();

            tasks.emplace_back(task);
        }
    }
    catch(const json::exception& e){
        cerr << "Error reading JSON: " << e.what() << "\n";
        return;
    }

    return;
}

void saveTasks(){
    json jsonTasks = json::array(); // empty json array

    for (const Task& task : tasks){ // adds a new object in the array for each new task
        jsonTasks.push_back({
            {"name", task.name},
            {"description", task.description},
            {"isCompleted", task.isCompleted}
        });
    }

    // Opens file for writing
    ofstream jsonFile("tasks.json");

    if (!jsonFile.is_open()){
        cerr << "Failed to open tasks.json!\n";
        return;
    }

    // dump(4) formats the JSON using 4 spaces of identation
    jsonFile << jsonTasks.dump(4);

    jsonFile.close();
}

int stringToNumber(string string){
    int number; 

    try {
        erase(string, ' ');
        number = stoi(string);
    }
    catch(exception&){
        cerr << "\n";
        return -1;
    }

    return number;
}

void createTask(){
    Task newTask;
    string newTaskName, newTaskDescription;

    cout << "What will the task's name be?\n";
    getline(cin, newTaskName);
    newTask.name = newTaskName;

    cout << "Write a description for your task.\n";
    getline(cin, newTaskDescription);
    newTask.description = newTaskDescription;

    newTask.isCompleted = false;

    tasks.emplace_back(newTask); // Preferable to push_back(), as the task is a struct and not a simple element
    saveTasks();

    return;
}

void editTask(){
    string newName, newDescription;
    bool newStatus;
    string answerSelectedTask, answerThingToEdit, answerSelectedStatus;

    if (tasks.empty()){
        cerr << "There is no tasks to edit!\n";
        return;
    }

    cout << "Please, select a task\n";
    for (int i = 0; i < tasks.size(); ++i){
        cout << i + 1 << " - " << tasks[i].name << " || ";
    }
    getline(cin, answerSelectedTask);
    int numberSelectedTask = stringToNumber(answerSelectedTask);

    if (numberSelectedTask < 1 || numberSelectedTask > tasks.size()) {
        cerr << "Invalid task selection!\n";
        return;
    }

    cout << "Please, select a thing to edit.\n";
    cout << "1. Name || 2. Description || 3. Status\n";
    getline(cin, answerThingToEdit);
    int numberSelectedThingToEdit = stringToNumber(answerThingToEdit);

    switch(numberSelectedThingToEdit){
        case 1:
            cout << "Write a new name for your task\n";
            getline(cin, newName);
            tasks[numberSelectedTask - 1].name = newName;
            saveTasks();
            break;

        case 2:
            cout << "Write a new name for your task\n";
            getline(cin, newDescription);
            tasks[numberSelectedTask - 1].description = newDescription;
            saveTasks();
            break;

        case 3:
            cout << "What's the current status of your task?\n";
            cout << "1 - Complete || 2 - Incomplete\n";
            getline(cin, answerSelectedStatus);
            int numberSelectedStatus = stringToNumber(answerSelectedStatus);

            switch (numberSelectedStatus) {
                case 1:
                    tasks[numberSelectedTask - 1].isCompleted = true;
                    saveTasks();
                    break;

                case 2:
                    tasks[numberSelectedTask - 1].isCompleted = false;
                    saveTasks();
                    break;

                default:
                    cerr << "Invalid answer!\n";
                    break;
            }
            break;

        default:
            std::cerr << "Invalid answer!\n";
            break;
    }
}

void displayTask(){
    string answerSelectedTask;
    int numberSelectedTask;
    if (tasks.empty()){
        cerr << "There is no tasks to edit!\n";
        return;
    }

    cout << "Select a task to display.\n";
    for (int i = 0; i < tasks.size(); ++i){
        cout << i + 1 << " - " << tasks[i].name << " || ";
    }
    getline(cin, answerSelectedTask);
    numberSelectedTask = stringToNumber(answerSelectedTask);

    if(numberSelectedTask - 1 >= 0 && numberSelectedTask - 1 <  tasks.size()){
        cout << "Task's name: " << tasks[numberSelectedTask - 1].name << endl;
        cout << "Task's description: " << tasks[numberSelectedTask - 1].description << endl;
        if (tasks[numberSelectedTask - 1].isCompleted == true) cout << "Task's status: complete\n";
        else cout << "Task's status: incomplete\n";
    }

    else{
        cerr << "There is no task with this index!\n";
        return;
    }

    return;
}

void deleteTask(){
    string answerSelectedTask, answerAreYouSure;
    int numberSelectedTask, numberAreYouSure;

    if (tasks.empty()){
        cerr << "There is no tasks to edit!\n";
        return;
    }

    cout << "Please, select a task to delete\n";
    for (int i = 0; i < tasks.size(); ++i){
        cout << i + 1 << " - " << tasks[i].name << " || ";
    }
    getline(cin, answerSelectedTask);

    numberSelectedTask = stringToNumber(answerSelectedTask);

    if (numberSelectedTask < 1 || numberSelectedTask > tasks.size()) {
        cerr << "Invalid task selection!\n";
        return;
    }

    cout << "\n" << "Are you sure that you want to delete this task? Once you delete the task, you can't reverse the action\n";
    cout << "1 - Yes || 2 - No, cancel\n";
    getline(cin, answerAreYouSure);

    numberAreYouSure = stringToNumber(answerAreYouSure);

    switch (numberAreYouSure) {
        case 1:
            tasks.erase(tasks.begin() + (numberSelectedTask - 1));
            saveTasks();
            break;

        case 2:
            break;
    }

    return;
}

int main(void){
    string answer;
    int numberAnswer;

    loadTasks();

    while (true){
        cout << "Welcome to To-Do-List!\n";
        cout << "Please, select an action below.\n";
        cout << "1. Add Task || 2. Edit Task || 3. View Task || 4. Delete Task\n";
        getline(cin, answer);

        numberAnswer = stringToNumber(answer);

        switch (numberAnswer) {
            case 1:
                createTask();
                break;

            case 2:
                editTask();
                break;

            case 3:
                displayTask();
                break;

            case 4:
                deleteTask();
                break;

            default:
                cout << "Invalid answer!\n";
                return -1;
                break;
        }
    }
    return 0;
}