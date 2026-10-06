#include "Tests.h"
#include "../domain/Tutorial.h"
#include "../repository/Repository.h"
#include "../service/Service.h"
#include "../validators/TutorialValidator.h"
#include "../watchlist/CSVWatchList.h"
#include "../exceptions/RepositoryException.h"
#include "../exceptions/ValidationException.h"

#include <cassert>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cstdio>
#include <memory>

void Tests::testDomain() {
    Tutorial tutorial("C++", "Bogdan", 10, 20, 100, "link");

    assert(tutorial.getTitle() == "C++");
    assert(tutorial.getPresenter() == "Bogdan");
    assert(tutorial.getDurationMinutes() == 10);
    assert(tutorial.getDurationSeconds() == 20);
    assert(tutorial.getLikes() == 100);
    assert(tutorial.getLink() == "link");

    tutorial.setTitle("OOP");
    tutorial.setPresenter("Alex");
    tutorial.setDurationMinutes(15);
    tutorial.setDurationSeconds(30);
    tutorial.setLikes(250);
    tutorial.setLink("newLink");

    assert(tutorial.getTitle() == "OOP");
    assert(tutorial.getPresenter() == "Alex");
    assert(tutorial.getDurationMinutes() == 15);
    assert(tutorial.getDurationSeconds() == 30);
    assert(tutorial.getLikes() == 250);
    assert(tutorial.getLink() == "newLink");

    Tutorial tutorial2("OOP", "Alex", 5, 5, 1, "x");
    assert(tutorial == tutorial2);

    std::stringstream stream;
    stream << tutorial;
    assert(stream.str() == "OOP|Alex|15|30|250|newLink");

    Tutorial readTutorial;
    std::stringstream input("Title|Presenter|1|2|3|Link");
    input >> readTutorial;

    assert(readTutorial.getTitle() == "Title");
    assert(readTutorial.getPresenter() == "Presenter");
    assert(readTutorial.getDurationMinutes() == 1);
    assert(readTutorial.getDurationSeconds() == 2);
    assert(readTutorial.getLikes() == 3);
    assert(readTutorial.getLink() == "Link");
}

void Tests::testValidator() {
    TutorialValidator validator;

    Tutorial validTutorial("A", "B", 1, 1, 1, "link");
    validator.validate(validTutorial);

    Tutorial invalidTutorial("", "", -1, 70, -5, "");

    try {
        validator.validate(invalidTutorial);
        assert(false);
    }
    catch (const ValidationException& exception) {
        std::string message = exception.what();

        assert(message.find("The title cannot be empty.") != std::string::npos);
        assert(message.find("The presenter cannot be empty.") != std::string::npos);
        assert(message.find("The duration minutes must be >= 0.") != std::string::npos);
        assert(message.find("The duration seconds must be between 0 and 59.") != std::string::npos);
        assert(message.find("The number of likes must be >= 0.") != std::string::npos);
        assert(message.find("The link cannot be empty.") != std::string::npos);
    }
}

void Tests::testRepository() {
    Repository repo;

    Tutorial tutorial1("A", "P1", 10, 10, 10, "link1");
    Tutorial tutorial2("B", "P2", 20, 20, 20, "link2");
    Tutorial tutorial3("C", "P3", 30, 30, 30, "link3");

    repo.addTutorial(tutorial1);
    repo.addTutorial(tutorial2);

    try {
        repo.addTutorial(tutorial1);
        assert(false);
    }
    catch (const RepositoryException&) {
        assert(true);
    }

    assert(repo.getSize() == 2);
    assert(repo.findPosition("A", "P1") != -1);
    assert(repo.findPosition("X", "Y") == -1);

    repo.updateTutorial("A", "P1", tutorial3);

    assert(repo.findPosition("C", "P3") != -1);
    assert(repo.findPosition("A", "P1") == -1);

    repo.increaseLikes("C", "P3");

    std::vector<Tutorial> all = repo.getAllTutorials();
    int position = repo.findPosition("C", "P3");

    assert(all[position].getLikes() == 31);

    Tutorial duplicate("B", "P2", 1, 1, 1, "link");

    try {
        repo.updateTutorial("C", "P3", duplicate);
        assert(false);
    }
    catch (const RepositoryException&) {
        assert(true);
    }

    repo.deleteTutorial("B", "P2");

    try {
        repo.deleteTutorial("B", "P2");
        assert(false);
    }
    catch (const RepositoryException&) {
        assert(true);
    }
}

void Tests::testService() {
    const char* repositoryFile = "test_tutorials.txt";
    const char* watchListFile = "test_watchlist.csv";

    {
        std::ofstream file(repositoryFile);

        file << "C++ Basics|The Cherno|15|20|1200|https://www.youtube.com\n";
        file << "OOP in C++|Neso Academy|20|45|950|https://www.youtube.com\n";
        file << "Inheritance|freeCodeCamp|30|0|2000|https://www.youtube.com\n";
        file << "Polymorphism|freeCodeCamp|27|50|1800|https://www.youtube.com\n";

        file.close();
    }

    std::unique_ptr<WatchList> watchList(new CSVWatchList(watchListFile));
    Service service(repositoryFile, std::move(watchList));

    assert(service.getSizeService() == 4);
    assert(service.getWatchListSizeService() == 0);

    service.addTutorialService("New Tutorial", "New Presenter", 11, 25, 100, "newlink");
    assert(service.getSizeService() == 5);

    try {
        service.addTutorialService("New Tutorial", "New Presenter", 11, 25, 100, "newlink");
        assert(false);
    }
    catch (const RepositoryException&) {
        assert(true);
    }

    try {
        service.addTutorialService("", "Presenter", 10, 10, 10, "link");
        assert(false);
    }
    catch (const ValidationException& exception) {
        std::string message = exception.what();
        assert(message.find("The title cannot be empty.") != std::string::npos);
    }

    std::vector<Tutorial> freeCodeCampTutorials =
        service.getTutorialsByPresenterService("freeCodeCamp");

    assert(freeCodeCampTutorials.size() == 2);

    service.addToWatchListService("C++ Basics", "The Cherno");
    assert(service.getWatchListSizeService() == 1);

    try {
        service.addToWatchListService("C++ Basics", "The Cherno");
        assert(false);
    }
    catch (const RepositoryException&) {
        assert(true);
    }

    service.deleteFromWatchListService("C++ Basics", "The Cherno", true);
    assert(service.getWatchListSizeService() == 0);

    service.updateTutorialService("New Tutorial", "New Presenter",
                                  "Updated Tutorial", "Updated Presenter",
                                  10, 10, 10, "updatedlink");

    std::vector<Tutorial> updatedTutorials =
        service.getTutorialsByPresenterService("Updated Presenter");

    assert(updatedTutorials.size() == 1);
    assert(updatedTutorials[0].getTitle() == "Updated Tutorial");

    service.deleteTutorialService("Updated Tutorial", "Updated Presenter");
    assert(service.getSizeService() == 4);

    std::remove(repositoryFile);
    std::remove(watchListFile);
}

void Tests::runAllTests() {
    testDomain();
    testValidator();
    testRepository();
    testService();
}