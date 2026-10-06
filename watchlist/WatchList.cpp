#include "WatchList.h"
#include "../exceptions/RepositoryException.h"
#include <algorithm>


/**
 *
* WatchList is an abstract base class.
It contains the common data and common operations for the user watch list.
The functions writeToFile and displayWatchList are pure virtual because they depend on the file format.
 */
WatchList::WatchList(const std::string& filename) {
    this->filename = filename;
}

WatchList::~WatchList() {
}

void WatchList::addTutorial(const Tutorial& tutorial) {
    auto iterator = std::find_if(this->tutorials.begin(), this->tutorials.end(),
        [tutorial](const Tutorial& currentTutorial) {
            return currentTutorial == tutorial;
        });

    if (iterator != this->tutorials.end()) {
        throw RepositoryException("This tutorial is already in the watch list.\n");
    }

    this->tutorials.push_back(tutorial);
    this->writeToFile();
}

void WatchList::deleteTutorial(const std::string& title, const std::string& presenter) {
    auto iterator = std::find_if(this->tutorials.begin(), this->tutorials.end(),
        [title, presenter](const Tutorial& tutorial) {
            return tutorial.getTitle() == title && tutorial.getPresenter() == presenter;
        });

    if (iterator == this->tutorials.end()) {
        throw RepositoryException("The tutorial does not exist in the watch list.\n");
    }

    this->tutorials.erase(iterator);
    this->writeToFile();
}

void WatchList::updateTutorial(const std::string& oldTitle, const std::string& oldPresenter,
                               const Tutorial& newTutorial) {
    auto iterator = std::find_if(this->tutorials.begin(), this->tutorials.end(),
        [oldTitle, oldPresenter](const Tutorial& tutorial) {
            return tutorial.getTitle() == oldTitle && tutorial.getPresenter() == oldPresenter;
        });

    if (iterator == this->tutorials.end()) {
        return;
    }

    *iterator = newTutorial;
    this->writeToFile();
}

std::vector<Tutorial> WatchList::getAllTutorials() const {
    return this->tutorials;
}

int WatchList::getSize() const {
    return int(this->tutorials.size());
}