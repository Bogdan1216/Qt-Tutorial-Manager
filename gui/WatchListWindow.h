#ifndef A8_9_BOGDAN1216_WATCHLISTWINDOW_H
#define A8_9_BOGDAN1216_WATCHLISTWINDOW_H

#include <QWidget>
#include <QTableView>
#include <vector>

#include "TutorialsTableModel.h"
#include "../domain/Tutorial.h"

class WatchListWindow : public QWidget {
private:
    QTableView* tableView;
    TutorialsTableModel* model;

    void initializeGUI();

public:
    explicit WatchListWindow(const std::vector<Tutorial>& tutorials,
                             QWidget* parent = nullptr);
};

#endif