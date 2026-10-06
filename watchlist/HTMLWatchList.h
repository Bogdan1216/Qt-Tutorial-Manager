#ifndef A6_7_BOGDAN1216_HTMLWATCHLIST_H
#define A6_7_BOGDAN1216_HTMLWATCHLIST_H
#include "WatchList.h"

class HTMLWatchList : public WatchList {
public:
    explicit HTMLWatchList(const std::string& filename);

    /*
     * Saves the watch list in HTML format.
     */
    void writeToFile() const override;

    /*
     * Opens the HTML file.
     */
    void displayWatchList() const override;
};

#endif //A6_7_BOGDAN1216_HTMLWATCHLIST_H
