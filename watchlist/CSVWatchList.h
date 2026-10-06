#ifndef A6_7_BOGDAN1216_CSWATCHLIST_H
#define A6_7_BOGDAN1216_CSWATCHLIST_H
#include "WatchList.h"

class CSVWatchList : public WatchList {
public:
    explicit CSVWatchList(const std::string& filename);

    /*
     * Saves the watch list in CSV format.
     */
    void writeToFile() const override;

    /*
     * Opens the CSV file.
     */
    void displayWatchList() const override;
};

#endif //A6_7_BOGDAN1216_CSWATCHLIST_H
