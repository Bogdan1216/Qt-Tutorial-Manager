#ifndef A6_7_BOGDAN1216_WATCHLIST_H
#define A6_7_BOGDAN1216_WATCHLIST_H
#include "../domain/Tutorial.h"
#include <vector>
#include <string>

class WatchList {
protected:
    std::vector<Tutorial> tutorials;
    std::string filename;

public:
    explicit WatchList(const std::string& filename);
    virtual ~WatchList();

    /*
     * Adds a tutorial to the watch list and saves the file.
     * Input: tutorial.
     * Precondition: tutorial is valid.
     * Output: throws exception if duplicate.
     * Postcondition: watch list contains tutorial.
     */
    void addTutorial(const Tutorial& tutorial);

    /*
     * Deletes a tutorial from the watch list and saves the file.
     * Input: title, presenter.
     * Precondition: true.
     * Output: throws exception if tutorial does not exist.
     * Postcondition: tutorial is removed.
     */
    void deleteTutorial(const std::string& title, const std::string& presenter);

    /*
     * Updates a tutorial from the watch list and saves the file.
     * Input: oldTitle, oldPresenter, newTutorial.
     * Precondition: newTutorial is valid.
     * Output: -
     * Postcondition: tutorial is updated if it exists in watch list.
     */
    void updateTutorial(const std::string& oldTitle, const std::string& oldPresenter,
                        const Tutorial& newTutorial);

    /*
     * Returns all tutorials from watch list.
     */
    std::vector<Tutorial> getAllTutorials() const;

    /*
     * Returns the watch list size.
     */
    int getSize() const;

    /*
     * Saves the watch list in the concrete format.
     * This is polymorphic.
     */
    virtual void writeToFile() const = 0;

    /*
     * Opens the watch list file with the default application.
     * This is polymorphic.
     */
    virtual void displayWatchList() const = 0;
};

#endif //A6_7_BOGDAN1216_WATCHLIST_H
