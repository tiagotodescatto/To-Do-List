# To-Do List

A command-line to-do list written in C++20.

## Features

- Add, view, edit, and delete tasks
- Edit a task's name, description, or status, and press Enter to keep the current value
- Changes are saved to disk right away
- If `tasks.json` is damaged, the program warns you and does not overwrite it

## Requirements

- A C++20 compiler (MSVC, GCC, or Clang)
- [nlohmann/json](https://github.com/nlohmann/json), version 3.x

On Windows with MSYS2, you can install the library with:

```bash
pacman -S mingw-w64-ucrt-x86_64-nlohmann-json
```

## Building

From the project root:

```bash
g++ -std=c++20 src/main.cpp src/taskManager.cpp src/jsonManager.cpp -Isrc -o todo
```

If you use CMake, link the `nlohmann_json` target and add the `src` folder to the include path.

## Usage

Run the program from the folder where you want `tasks.json` to be stored:

```
./todo
```

## Known limitations
- Tested on Windows only

## No AI was used during the production of this program.
