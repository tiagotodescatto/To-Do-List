#include <iostream>
#include <limits>
#include "task.hpp"
#include "taskManager.hpp"
#include "jsonManager.hpp"

using namespace std;

int main(void){
    TaskManager taskManager;
    Json jsonManager;

    jsonManager.loadTasks((taskManager.getTasks()));

    int option;

    while (true){
        cout << "Welcome to To-Do-List!\n";
        cout << "Please, select an action below.\n";
        cout << "1. Add Task || 2. Edit Task || 3. View Task || 4. Delete Task || 5. Exit\n";
        cin >> option;

        if(cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid option!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (option) {
            case 1:
                taskManager.createTask();
                jsonManager.saveTasks(taskManager.getTasks());
                break;

            case 2:
                taskManager.editTask();
                jsonManager.saveTasks(taskManager.getTasks());
                break;

            case 3:
                taskManager.displayTask();
                break;

            case 4:
                taskManager.deleteTask();
                jsonManager.saveTasks(taskManager.getTasks());
                break;

            case 5:
                cout << "\nClosing application...\n";
                return 0;

            default:
                cout << "Invalid option!\n";
                break;
        }
    }
    return 0;
}