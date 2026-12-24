# To-Do List

A command-line to-do list written in C++20. Tasks are stored in a `tasks.json` file, so they are still there the next time you open the program.

<img width="1920" height="1080" alt="Captura de tela 2026-12-24 192450" src="https://github.com/user-attachments/assets/1009bacc-9380-423c-abb0-9a8583a33412" />

## Features

- Add, view, edit, and delete tasks
- Each task has a name, a description, and a status (Pending or Completed)
- Edit any field, or press Enter to keep the current value
- Tasks are numbered from 1, the same numbers you type when editing or deleting
- Changes are saved to disk right away, so nothing is lost if you close the program
- If `tasks.json` is damaged, the program warns you and does not overwrite it

## Requirements

- A C++20 compiler (MSVC, GCC, or Clang)
- [nlohmann/json](https://github.com/nlohmann/json), version 3.x

On Windows with MSYS2, you can install the library with:

```bash
pacman -S mingw-w64-ucrt-x86_64-nlohmann-json
```

On other systems, install `nlohmann/json` with your package manager, or download the single-header version from the project's GitHub page and place it where your compiler can find it.

## Building

From the project root:

```bash
g++ -std=c++20 src/main.cpp src/taskManager.cpp src/jsonManager.cpp -Isrc -o todo
```

If you use CMake, link the `nlohmann_json` target and add the `src` folder to the include path.

## Usage

Run the program from the folder where you want `tasks.json` to be stored:

```bash
./todo
```

The main menu shows five options:

```
1. Add Task || 2. Edit Task || 3. View Tasks || 4. Delete Task || 5. Exit
```

### Adding a task

Choose `1`, type a name, then a description. The name can't be empty.

### Viewing tasks

Choose `3` to list every task with its number, name, description, and status.

### Editing a task

Choose `2`. The list is shown first, then you type the task number. The program asks for:

1. a new name (press Enter to keep the current one),
2. a new description (press Enter to keep the current one),
3. a status: `1` for Pending, `2` for Completed (press Enter to keep the current one).

### Deleting a task

Choose `4`, then type the task number. The task is removed right away, so check the number before you confirm.

### Exiting

Choose `5`. If the input is closed (for example, with `Ctrl+Z` and Enter on Windows), the program exits too.

## The `tasks.json` file

The file is created automatically the first time you run the program. Each task is stored like this:

```json
[
    {
        "name": "Buy groceries",
        "description": "Milk, eggs, and bread",
        "isCompleted": false
    },
    {
        "name": "Read chapter 3",
        "description": "Pages 40 to 62",
        "isCompleted": true
    }
]
```

You can back it up or copy it to another computer. If you edit it by hand, keep the same structure, or the program will report an error and leave the file alone.

## How it works

The code is split into three parts:

- **`TaskManager`** keeps the list of tasks in memory and handles the menu actions: creating, showing, editing, and deleting.
- **`Json`** reads `tasks.json` when the program starts and writes it back after every change.
- **`main`** shows the menu, reads the option, and connects the other two parts.

If `tasks.json` cannot be read when the program starts, the list is left empty and saving is turned off for that session. This keeps a broken file from being replaced by an empty list.

## Known limitations

- Tasks have no due dates, priorities, or categories yet
- Deleting a task asks for no confirmation
- There is no backup of `tasks.json`
- The file is read from the current folder, so run the program from the same place every time
- Tested on Windows only

## Ideas for later

- Confirmation before deleting
- Due dates and sorting by date
- Search and filters (for example, show only pending tasks)
- A graphical interface

## No AI was used during the production of this program.
