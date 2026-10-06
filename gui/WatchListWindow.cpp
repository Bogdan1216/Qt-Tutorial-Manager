#include "WatchListWindow.h"

#include <QVBoxLayout>
#include <QHeaderView>

WatchListWindow::WatchListWindow(const std::vector<Tutorial>& tutorials,
                                 QWidget* parent)
        : QWidget(parent) {
    this->model = new TutorialsTableModel(tutorials, this);
    this->initializeGUI();
}

void WatchListWindow::initializeGUI() {
    this->setWindowTitle("Tutorial Watch List - Table View");
    this->resize(900, 400);

    this->tableView = new QTableView();

    this->tableView->setModel(this->model);
    this->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    this->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    this->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    this->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QVBoxLayout* mainLayout = new QVBoxLayout();
    mainLayout->addWidget(this->tableView);

    this->setLayout(mainLayout);
}