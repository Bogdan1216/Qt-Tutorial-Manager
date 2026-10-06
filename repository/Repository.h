#ifndef A6_7_BOGDAN1216_REPOSITORY_H
#define A6_7_BOGDAN1216_REPOSITORY_H
#include "../domain/Tutorial.h"
#include <vector>
#include <string>

class Repository {
private:
    std::vector<Tutorial> tutorials;
    std::string filename;

    /*
     * Reads tutorials from the text file.
     * Input: -
     * Precondition: filename is valid or empty.
     * Output: tutorials are loaded from file.
     * Postcondition: repository contains the tutorials from the file.
     */
    void readFromFile();

    /*
     * Writes tutorials to the text file.
     * Input: -
     * Precondition: filename is valid or empty.
     * Output: tutorials are saved in file.
     * Postcondition: file contains the current repository data.
     */
    void writeToFile() const;

public:
    Repository();
    explicit Repository(const std::string& filename);
    ~Repository();

    /*
     * Finds the position of a tutorial.
     * Input: title, presenter - strings.
     * Precondition: true.
     * Output: position of tutorial, or -1 if it does not exist.
     * Postcondition: repository is not modified.
     */
    int findPosition(const std::string& title, const std::string& presenter) const;

    /*
     * Adds a tutorial to repository.
     * Input: tutorial - Tutorial object.
     * Precondition: tutorial is valid.
     * Output: throws RepositoryException if tutorial already exists.
     * Postcondition: repository contains tutorial if it was unique.
     */
    void addTutorial(const Tutorial& tutorial);

    /*
     * Deletes a tutorial from repository.
     * Input: title, presenter - strings.
     * Precondition: true.
     * Output: throws RepositoryException if tutorial does not exist.
     * Postcondition: tutorial is removed if it exists.
     */
    void deleteTutorial(const std::string& title, const std::string& presenter);

    /*
     * Updates an existing tutorial.
     * Input: oldTitle, oldPresenter, newTutorial.
     * Precondition: newTutorial is valid.
     * Output: throws RepositoryException if update cannot be done.
     * Postcondition: old tutorial is replaced if possible.
     */
    void updateTutorial(const std::string& oldTitle, const std::string& oldPresenter,
                        const Tutorial& newTutorial);

    /*
     * Increases likes for a tutorial.
     * Input: title, presenter.
     * Precondition: true.
     * Output: throws RepositoryException if tutorial does not exist.
     * Postcondition: tutorial has one more like.
     */
    void increaseLikes(const std::string& title, const std::string& presenter);

    /*
     * Returns all tutorials.
     * Input: -
     * Precondition: true.
     * Output: vector with all tutorials.
     * Postcondition: repository is not modified.
     */
    std::vector<Tutorial> getAllTutorials() const;

    /*
     * Returns the number of tutorials.
     * Input: -
     * Precondition: true.
     * Output: repository size.
     * Postcondition: repository is not modified.
     */
    int getSize() const;
};

#endif //A6_7_BOGDAN1216_REPOSITORY_H
