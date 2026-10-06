# Qt Tutorial Manager

A desktop app in C++ and Qt 6 for managing a collection of programming video tutorials. I built it during my first year of Computer Science at Babeș-Bolyai University (UBB FMI), for the Object-Oriented Programming course.

The project started as a console application and grew over several lab assignments. It ended up with a graphical interface, undo/redo, and a watch list that can be saved in different file formats. It helped me practice object-oriented design in C++ and layered architecture, and it was my first project with Qt.

## Features

The app has two modes, each in its own tab.

**Administrator mode**
- Add, delete and update tutorials (title, presenter, duration, likes, link).
- View all tutorials in a table. Selecting a row fills the input fields, so it is easy to update an entry.
- Switch between a sorted view and a shuffled view of the list.
- **Undo / redo** for add, delete and update operations.
- Input validation: empty fields, invalid duration (seconds must be 0-59) and negative likes are rejected with an error message. Adding the same tutorial twice is also rejected (a tutorial is identified by title and presenter).

**User mode**
- Go through the tutorials one by one, optionally filtered by presenter.
- Open the current tutorial's link in the browser.
- Add tutorials to a personal **watch list**.
- Remove a tutorial from the watch list, with the option to mark it as liked (this increases its likes in the main repository).
- See the watch list as a file in the default application (the watch list is saved as HTML), or in a table view inside the app, built with Qt's model/view classes.

## Architecture

```
├── domain/       Tutorial – the entity (with stream operators for file I/O)
├── repository/   Repository – stores the tutorials and keeps them in a text file
├── watchlist/    WatchList (abstract) → HTMLWatchList, CSVWatchList
├── validators/   TutorialValidator
├── exceptions/   ValidationException, RepositoryException, FileException
├── service/      Service – the application logic, plus the Action classes for undo/redo
├── gui/          TutorialsGUI, WatchListWindow, TutorialsTableModel
├── tests/        Tests – unit tests for domain, validator, repository and service
└── main.cpp
```

Some design choices I am happy with:

- **Polymorphism for the watch list.** `WatchList` is an abstract class with `writeToFile()` and `displayWatchList()` as virtual functions. `HTMLWatchList` and `CSVWatchList` implement them, and the service only uses the base class through a `std::unique_ptr<WatchList>`. Changing the format is a one-line change in `main.cpp`.
- **Undo/redo with the Command pattern.** `AddAction`, `RemoveAction` and `UpdateAction` all inherit from `Action` (`undo()` / `redo()`). The service keeps one undo stack and one redo stack.
- **Custom exceptions** for validation, repository and file errors. The GUI catches them and shows the message in a dialog.
- **Qt model/view.** `TutorialsTableModel` extends `QAbstractTableModel` and is used by the watch list table view.

## Data format

Tutorials are loaded from `tutorials.txt` at startup and saved back after every change. One tutorial per line:

```
title|presenter|minutes|seconds|likes|link
```

Example:

```
C++ Basics|The Cherno|15|20|1200|https://www.youtube.com/watch?v=vLnPwxZdW4Y
```

## Build and run

You need a C++ compiler, CMake 3.16 or newer, and Qt 6 (the Widgets module).

```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/your_compiler
cmake --build .
```
