cmake_minimum_required(VERSION 3.16)
project(a10_Bogdan1216_1)

set(CMAKE_CXX_STANDARD 14)

set(CMAKE_PREFIX_PATH "C:/Qt/6.11.1/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_executable(a10_Bogdan1216_1
        main.cpp

        domain/Tutorial.cpp
        domain/Tutorial.h

        repository/Repository.cpp
        repository/Repository.h

        service/Service.cpp
        service/Service.h
        service/Action.cpp
        service/Action.h

        validators/TutorialValidator.cpp
        validators/TutorialValidator.h

        exceptions/RepositoryException.h
        exceptions/ValidationException.h

        watchlist/WatchList.cpp
        watchlist/WatchList.h
        watchlist/CSVWatchList.cpp
        watchlist/CSVWatchList.h
        watchlist/HTMLWatchList.cpp
        watchlist/HTMLWatchList.h

        gui/TutorialsGUI.cpp
        gui/TutorialsGUI.h
        gui/TutorialsTableModel.cpp
        gui/TutorialsTableModel.h
        gui/WatchListWindow.cpp
        gui/WatchListWindow.h

        tests/Tests.cpp
        tests/Tests.h
)

target_link_libraries(a10_Bogdan1216_1 PRIVATE Qt6::Widgets)