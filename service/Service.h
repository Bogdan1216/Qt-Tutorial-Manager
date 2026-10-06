#ifndef A6_7_BOGDAN1216_SERVICE_H
#define A6_7_BOGDAN1216_SERVICE_H

#include "../repository/Repository.h"
#include "../watchlist/WatchList.h"
#include "../validators/TutorialValidator.h"
#include "Action.h"

#include <string>
#include <vector>
#include <memory>

class Service {
private:
    Repository repo;
    std::unique_ptr<WatchList> watchList;
    TutorialValidator validator;

    std::vector<std::unique_ptr<Action>> undoStack;
    std::vector<std::unique_ptr<Action>> redoStack;

    Tutorial getTutorialFromRepository(const std::string& title,
                                       const std::string& presenter) const;

    bool isTutorialInWatchList(const std::string& title,
                               const std::string& presenter) const;

public:
    Service(const std::string& repositoryFilename, std::unique_ptr<WatchList> watchList);
    ~Service();

    void addTutorialService(const std::string& title, const std::string& presenter,
                            int minutes, int seconds, int likes,
                            const std::string& link);

    void deleteTutorialService(const std::string& title, const std::string& presenter);

    void updateTutorialService(const std::string& oldTitle, const std::string& oldPresenter,
                               const std::string& newTitle, const std::string& newPresenter,
                               int newMinutes, int newSeconds, int newLikes,
                               const std::string& newLink);

    std::vector<Tutorial> getAllTutorialsService() const;
    std::vector<Tutorial> getWatchListService() const;

    int getSizeService() const;
    int getWatchListSizeService() const;

    std::vector<Tutorial> getTutorialsByPresenterService(const std::string& presenter) const;

    void addToWatchListService(const std::string& title, const std::string& presenter);

    void deleteFromWatchListService(const std::string& title,
                                    const std::string& presenter,
                                    bool liked);

    void displayWatchListFile() const;

    void undoService();
    void redoService();

    bool canUndo() const;
    bool canRedo() const;
};

#endif