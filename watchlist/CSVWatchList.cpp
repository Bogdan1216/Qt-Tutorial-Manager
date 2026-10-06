#include "CSVWatchList.h"
#include "../exceptions/FileException.h"
#include <fstream>
#include <cstdlib>

CSVWatchList::CSVWatchList(const std::string& filename) : WatchList(filename) {
}

void CSVWatchList::writeToFile() const {
    std::ofstream file(this->filename);

    if (!file.is_open()) {
        throw FileException("The CSV watch list file could not be written.\n");
    }

    for (const Tutorial& tutorial : this->tutorials) {
        file << tutorial.getTitle() << ","
             << tutorial.getPresenter() << ","
             << tutorial.getDurationMinutes() << ":" << tutorial.getDurationSeconds() << ","
             << tutorial.getLikes() << ","
             << tutorial.getLink() << "\n";
    }

    file.close();
}

void CSVWatchList::displayWatchList() const {
    this->writeToFile();

#ifdef _WIN32
    std::string command = "start " + this->filename;
#elif __APPLE__
    std::string command = "open " + this->filename;
#else
    std::string command = "xdg-open " + this->filename;
#endif

    system(command.c_str());
}