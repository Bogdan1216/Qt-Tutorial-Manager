#include "Action.h"
#include <exception>

AddAction::AddAction(Repository& repo, WatchList& watchList, const Tutorial& tutorial)
        : repo(repo), watchList(watchList), addedTutorial(tutorial) {
}

void AddAction::undo() {
    this->repo.deleteTutorial(this->addedTutorial.getTitle(), this->addedTutorial.getPresenter());

    try {
        this->watchList.deleteTutorial(this->addedTutorial.getTitle(), this->addedTutorial.getPresenter());
    }
    catch (const std::exception&) {
    }
}

void AddAction::redo() {
    this->repo.addTutorial(this->addedTutorial);
}

RemoveAction::RemoveAction(Repository& repo, WatchList& watchList,
                           const Tutorial& tutorial, bool wasInWatchList)
        : repo(repo), watchList(watchList), removedTutorial(tutorial), wasInWatchList(wasInWatchList) {
}

void RemoveAction::undo() {
    this->repo.addTutorial(this->removedTutorial);

    if (this->wasInWatchList) {
        this->watchList.addTutorial(this->removedTutorial);
    }
}

void RemoveAction::redo() {
    this->repo.deleteTutorial(this->removedTutorial.getTitle(), this->removedTutorial.getPresenter());

    try {
        this->watchList.deleteTutorial(this->removedTutorial.getTitle(), this->removedTutorial.getPresenter());
    }
    catch (const std::exception&) {
    }
}

UpdateAction::UpdateAction(Repository& repo, WatchList& watchList,
                           const Tutorial& oldTutorial, const Tutorial& newTutorial)
        : repo(repo), watchList(watchList), oldTutorial(oldTutorial), newTutorial(newTutorial) {
}

void UpdateAction::undo() {
    this->repo.updateTutorial(this->newTutorial.getTitle(),
                              this->newTutorial.getPresenter(),
                              this->oldTutorial);

    this->watchList.updateTutorial(this->newTutorial.getTitle(),
                                   this->newTutorial.getPresenter(),
                                   this->oldTutorial);
}

void UpdateAction::redo() {
    this->repo.updateTutorial(this->oldTutorial.getTitle(),
                              this->oldTutorial.getPresenter(),
                              this->newTutorial);

    this->watchList.updateTutorial(this->oldTutorial.getTitle(),
                                   this->oldTutorial.getPresenter(),
                                   this->newTutorial);
}