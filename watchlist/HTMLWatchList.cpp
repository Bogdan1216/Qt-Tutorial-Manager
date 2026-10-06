#include "HTMLWatchList.h"
#include "../exceptions/FileException.h"
#include <fstream>
#include <cstdlib>

HTMLWatchList::HTMLWatchList(const std::string& filename) : WatchList(filename) {
}

void HTMLWatchList::writeToFile() const {
    std::ofstream file(this->filename);

    if (!file.is_open()) {
        throw FileException("The HTML watch list file could not be written.\n");
    }

    file << "<!DOCTYPE html>\n";
    file << "<html>\n";
    file << "<head>\n";
    file << "    <title>Tutorial Watch List</title>\n";
    file << "</head>\n";
    file << "<body>\n";
    file << "<table border=\"1\">\n";

    file << "    <tr>\n";
    file << "        <td>Title</td>\n";
    file << "        <td>Presenter</td>\n";
    file << "        <td>Duration</td>\n";
    file << "        <td>Likes</td>\n";
    file << "        <td>Link</td>\n";
    file << "    </tr>\n";

    for (const Tutorial& tutorial : this->tutorials) {
        file << "    <tr>\n";
        file << "        <td>" << tutorial.getTitle() << "</td>\n";
        file << "        <td>" << tutorial.getPresenter() << "</td>\n";
        file << "        <td>" << tutorial.getDurationMinutes() << ":"
             << tutorial.getDurationSeconds() << "</td>\n";
        file << "        <td>" << tutorial.getLikes() << "</td>\n";
        file << "        <td><a href=\"" << tutorial.getLink() << "\">Link</a></td>\n";
        file << "    </tr>\n";
    }

    file << "</table>\n";
    file << "</body>\n";
    file << "</html>\n";

    file.close();
}

void HTMLWatchList::displayWatchList() const {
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