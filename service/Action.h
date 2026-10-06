#ifndef A8_9_BOGDAN1216_ACTION_H
#define A8_9_BOGDAN1216_ACTION_H

#include "../domain/Tutorial.h"
#include "../repository/Repository.h"
#include "../watchlist/WatchList.h"

class Action {
public:
    virtual ~Action() = default;
    virtual void undo() = 0;
    virtual void redo() = 0;
};

class AddAction : public Action {
private:
    Repository& repo;
    WatchList& watchList;
    Tutorial addedTutorial;

public:
    AddAction(Repository& repo, WatchList& watchList, const Tutorial& tutorial);

    void undo() override;
    void redo() override;
};

class RemoveAction : public Action {
private:
    Repository& repo;
    WatchList& watchList;
    Tutorial removedTutorial;
    bool wasInWatchList;

public:
    RemoveAction(Repository& repo, WatchList& watchList,
                 const Tutorial& tutorial, bool wasInWatchList);

    void undo() override;
    void redo() override;
};

class UpdateAction : public Action {
private:
    Repository& repo;
    WatchList& watchList;
    Tutorial oldTutorial;
    Tutorial newTutorial;

public:
    UpdateAction(Repository& repo, WatchList& watchList,
                 const Tutorial& oldTutorial, const Tutorial& newTutorial);

    void undo() override;
    void redo() override;
};

#endif