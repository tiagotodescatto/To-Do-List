#include <iostream>
#include <limits>

#include "..\include\task.hpp"
#include "..\include\taskManager.hpp"
#include "..\include\jsonManager.hpp"

using std::cerr;
using std::cin;
using std::cout;
using std::numeric_limits;
using std::streamsize;

int main() {
    TaskManager taskManager;
    Json jsonManager;

    const bool canSave = jsonManager.loadTasks(taskManager.getTasks());
    if (!canSave)
        cout << "\nWarning: tasks.json could not be read. Changes won't be saved, so the existing file stays intact.\n";

    auto save = [&]() {
        if (canSave && !jsonManager.saveTasks(taskManager.getTasks()))
            cerr << "Failed to save tasks!\n";
    };

    cout << "Welcome to To-Do-List!\n";

    while (true) {
        cout << "\nPlease, select an action below.\n";
        cout << "1. Add Task || 2. Edit Task || 3. View Tasks || 4. Delete Task || 5. Exit\n";
        cout << "Option: ";

        int option;
        if (!(cin >> option)) {
            // End of input (for example Ctrl+Z): stop instead of looping forever
            if (cin.eof())
                return 0;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid option!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (option) {
            case 1:
                taskManager.createTask();
                save();
                break;

            case 2:
                taskManager.editTask();
                save();
                break;

            case 3:
                taskManager.displayTask();
                break;

            case 4:
                taskManager.deleteTask();
                save();
                break;

            case 5:
                cout << "\nClosing application...\n";
                return 0;

            default:
                cout << "Invalid option!\n";
                break;
        }
    }
}