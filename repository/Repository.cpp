#include "Repository.h"
#include "../exceptions/RepositoryException.h"
#include "../exceptions/FileException.h"
#include <algorithm>
#include <fstream>

Repository::Repository() {
    this->filename = "";
}

Repository::Repository(const std::string& filename) {
    this->filename = filename;
    this->readFromFile();
}

Repository::~Repository() {
}

void Repository::readFromFile() {
    if (this->filename.empty()) {
        return;
    }

    std::ifstream file(this->filename);

    if (!file.is_open()) {
        throw FileException("The repository file could not be opened.\n");
    }

    Tutorial tutorial;

    while (file >> tutorial) {
        this->tutorials.push_back(tutorial);
    }

    file.close();
}

void Repository::writeToFile() const {
    if (this->filename.empty()) {
        return;
    }

    std::ofstream file(this->filename);

    if (!file.is_open()) {
        throw FileException("The repository file could not be written.\n");
    }

    for (const Tutorial& tutorial : this->tutorials) {
        file << tutorial << "\n";
    }

    file.close();
}

int Repository::findPosition(const std::string& title, const std::string& presenter) const {
    auto iterator = std::find_if(this->tutorials.begin(), this->tutorials.end(),
        [title, presenter](const Tutorial& tutorial) {
            return tutorial.getTitle() == title && tutorial.getPresenter() == presenter;
        });

    if (iterator == this->tutorials.end()) {
        return -1;
    }

    return int(iterator - this->tutorials.begin());
}

void Repository::addTutorial(const Tutorial& tutorial) {
    if (this->findPosition(tutorial.getTitle(), tutorial.getPresenter()) != -1) {
        throw RepositoryException("This tutorial already exists.\n");
    }

    this->tutorials.push_back(tutorial);
    this->writeToFile();
}

void Repository::deleteTutorial(const std::string& title, const std::string& presenter) {
    auto iterator = std::find_if(this->tutorials.begin(), this->tutorials.end(),
        [title, presenter](const Tutorial& tutorial) {
            return tutorial.getTitle() == title && tutorial.getPresenter() == presenter;
        });

    if (iterator == this->tutorials.end()) {
        throw RepositoryException("The tutorial does not exist.\n");
    }

    this->tutorials.erase(iterator);
    this->writeToFile();
}

void Repository::updateTutorial(const std::string& oldTitle, const std::string& oldPresenter,
                                const Tutorial& newTutorial) {
    int position = this->findPosition(oldTitle, oldPresenter);

    if (position == -1) {
        throw RepositoryException("The tutorial does not exist.\n");
    }

    int otherPosition = this->findPosition(newTutorial.getTitle(), newTutorial.getPresenter());

    if (otherPosition != -1 && otherPosition != position) {
        throw RepositoryException("The new tutorial duplicates another existing tutorial.\n");
    }

    this->tutorials[position] = newTutorial;
    this->writeToFile();
}

void Repository::increaseLikes(const std::string& title, const std::string& presenter) {
    int position = this->findPosition(title, presenter);

    if (position == -1) {
        throw RepositoryException("The tutorial does not exist.\n");
    }

    Tutorial tutorial = this->tutorials[position];
    tutorial.setLikes(tutorial.getLikes() + 1);
    this->tutorials[position] = tutorial;

    this->writeToFile();
}

std::vector<Tutorial> Repository::getAllTutorials() const {
    return this->tutorials;
}

int Repository::getSize() const {
    return int(this->tutorials.size());
}