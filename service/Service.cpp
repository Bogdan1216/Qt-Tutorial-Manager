#include "Service.h"
#include "../exceptions/RepositoryException.h"

#include <algorithm>
#include <iterator>
#include <utility>

Service::Service(const std::string& repositoryFilename, std::unique_ptr<WatchList> watchList)
        : repo(repositoryFilename), watchList(std::move(watchList)) {
}

Service::~Service() {
}

Tutorial Service::getTutorialFromRepository(const std::string& title,
                                            const std::string& presenter) const {
    std::vector<Tutorial> tutorials = this->repo.getAllTutorials();

    auto iterator = std::find_if(tutorials.begin(), tutorials.end(),
        [title, presenter](const Tutorial& tutorial) {
            return tutorial.getTitle() == title && tutorial.getPresenter() == presenter;
        });

    if (iterator == tutorials.end()) {
        throw RepositoryException("The tutorial does not exist.\n");
    }

    return *iterator;
}

bool Service::isTutorialInWatchList(const std::string& title,
                                    const std::string& presenter) const {
    std::vector<Tutorial> tutorials = this->watchList->getAllTutorials();

    auto iterator = std::find_if(tutorials.begin(), tutorials.end(),
        [title, presenter](const Tutorial& tutorial) {
            return tutorial.getTitle() == title && tutorial.getPresenter() == presenter;
        });

    return iterator != tutorials.end();
}

void Service::addTutorialService(const std::string& title, const std::string& presenter,
                                 int minutes, int seconds, int likes,
                                 const std::string& link) {
    Tutorial tutorial(title, presenter, minutes, seconds, likes, link);

    this->validator.validate(tutorial);
    this->repo.addTutorial(tutorial);

    this->undoStack.push_back(std::make_unique<AddAction>(this->repo, *this->watchList, tutorial));
    this->redoStack.clear();
}

void Service::deleteTutorialService(const std::string& title, const std::string& presenter) {
    Tutorial deletedTutorial = this->getTutorialFromRepository(title, presenter);
    bool wasInWatchList = this->isTutorialInWatchList(title, presenter);

    this->repo.deleteTutorial(title, presenter);

    try {
        this->watchList->deleteTutorial(title, presenter);
    }
    catch (const std::exception&) {
    }

    this->undoStack.push_back(std::make_unique<RemoveAction>(this->repo, *this->watchList,
                                                             deletedTutorial, wasInWatchList));
    this->redoStack.clear();
}

void Service::updateTutorialService(const std::string& oldTitle, const std::string& oldPresenter,
                                    const std::string& newTitle, const std::string& newPresenter,
                                    int newMinutes, int newSeconds, int newLikes,
                                    const std::string& newLink) {
    Tutorial oldTutorial = this->getTutorialFromRepository(oldTitle, oldPresenter);
    Tutorial newTutorial(newTitle, newPresenter, newMinutes, newSeconds, newLikes, newLink);

    this->validator.validate(newTutorial);

    this->repo.updateTutorial(oldTitle, oldPresenter, newTutorial);
    this->watchList->updateTutorial(oldTitle, oldPresenter, newTutorial);

    this->undoStack.push_back(std::make_unique<UpdateAction>(this->repo, *this->watchList,
                                                             oldTutorial, newTutorial));
    this->redoStack.clear();
}

std::vector<Tutorial> Service::getAllTutorialsService() const {
    return this->repo.getAllTutorials();
}

std::vector<Tutorial> Service::getWatchListService() const {
    return this->watchList->getAllTutorials();
}

int Service::getSizeService() const {
    return this->repo.getSize();
}

int Service::getWatchListSizeService() const {
    return this->watchList->getSize();
}

std::vector<Tutorial> Service::getTutorialsByPresenterService(const std::string& presenter) const {
    std::vector<Tutorial> allTutorials = this->repo.getAllTutorials();

    if (presenter.empty()) {
        return allTutorials;
    }

    std::vector<Tutorial> result;

    std::copy_if(allTutorials.begin(), allTutorials.end(), std::back_inserter(result),
        [presenter](const Tutorial& tutorial) {
            return tutorial.getPresenter() == presenter;
        });

    return result;
}

void Service::addToWatchListService(const std::string& title, const std::string& presenter) {
    std::vector<Tutorial> allTutorials = this->repo.getAllTutorials();

    auto iterator = std::find_if(allTutorials.begin(), allTutorials.end(),
        [title, presenter](const Tutorial& tutorial) {
            return tutorial.getTitle() == title && tutorial.getPresenter() == presenter;
        });

    if (iterator == allTutorials.end()) {
        throw RepositoryException("The tutorial does not exist in the database.\n");
    }

    this->watchList->addTutorial(*iterator);
}

void Service::deleteFromWatchListService(const std::string& title,
                                         const std::string& presenter,
                                         bool liked) {
    this->watchList->deleteTutorial(title, presenter);

    if (liked) {
        this->repo.increaseLikes(title, presenter);
    }
}

void Service::displayWatchListFile() const {
    this->watchList->displayWatchList();
}



void Service::undoService() {
    if (this->undoStack.empty()) {
        throw RepositoryException("No more undo operations.\n");
    }

    std::unique_ptr<Action> action = std::move(this->undoStack.back());
    this->undoStack.pop_back();

    action->undo();

    this->redoStack.push_back(std::move(action));
}

void Service::redoService() {
    if (this->redoStack.empty()) {
        throw RepositoryException("No more redo operations.\n");
    }

    std::unique_ptr<Action> action = std::move(this->redoStack.back());
    this->redoStack.pop_back();

    action->redo();

    this->undoStack.push_back(std::move(action));
}

bool Service::canUndo() const {
    return !this->undoStack.empty();
}

bool Service::canRedo() const {
    return !this->redoStack.empty();
}