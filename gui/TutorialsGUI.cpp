#include "TutorialsGUI.h"
#include "WatchListWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QLabel>
#include <QStringList>
#include <QGroupBox>
#include <QDesktopServices>
#include <QUrl>
#include <QShortcut>
#include <QKeySequence>

#include <stdexcept>
#include <algorithm>
#include <random>

TutorialsGUI::TutorialsGUI(Service& service, QWidget* parent)
        : QWidget(parent), service(service), currentTutorialIndex(-1) {
    this->initializeGUI();
    this->connectSignalsAndSlots();

    this->populateAdministratorTable();
    this->populateWatchListTable();

    this->userTutorials = this->service.getAllTutorialsService();

    if (!this->userTutorials.empty()) {
        this->currentTutorialIndex = 0;
        this->displayCurrentTutorial();
    } else {
        this->clearCurrentTutorialLabels();
    }
}

void TutorialsGUI::initializeGUI() {
    this->setWindowTitle("Tutorial Manager - Assignment 10 Qt GUI");
    this->resize(1250, 720);

    this->mainTabWidget = new QTabWidget();

    QWidget* administratorTab = this->createAdministratorTab();
    QWidget* userTab = this->createUserTab();

    this->mainTabWidget->addTab(administratorTab, "Administrator Mode");
    this->mainTabWidget->addTab(userTab, "User Mode");

    QVBoxLayout* mainLayout = new QVBoxLayout();
    mainLayout->addWidget(this->mainTabWidget);

    this->setLayout(mainLayout);
}

QWidget* TutorialsGUI::createAdministratorTab() {
    QWidget* administratorTab = new QWidget();

    QLabel* titleLabel = new QLabel("Administrator Mode - Tutorials");

    this->tutorialsTable = new QTableWidget();
    this->tutorialsTable->setColumnCount(6);

    QStringList headers;
    headers << "Title" << "Presenter" << "Minutes" << "Seconds" << "Likes" << "Link";
    this->tutorialsTable->setHorizontalHeaderLabels(headers);

    this->tutorialsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    this->tutorialsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    this->tutorialsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    this->tutorialsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    this->titleLineEdit = new QLineEdit();
    this->presenterLineEdit = new QLineEdit();
    this->minutesLineEdit = new QLineEdit();
    this->secondsLineEdit = new QLineEdit();
    this->likesLineEdit = new QLineEdit();
    this->linkLineEdit = new QLineEdit();

    QFormLayout* formLayout = new QFormLayout();
    formLayout->addRow("Title:", this->titleLineEdit);
    formLayout->addRow("Presenter:", this->presenterLineEdit);
    formLayout->addRow("Minutes:", this->minutesLineEdit);
    formLayout->addRow("Seconds:", this->secondsLineEdit);
    formLayout->addRow("Likes:", this->likesLineEdit);
    formLayout->addRow("Link:", this->linkLineEdit);

    this->addButton = new QPushButton("Add");
    this->deleteButton = new QPushButton("Delete");
    this->updateButton = new QPushButton("Update");
    this->clearButton = new QPushButton("Clear fields");

    this->undoButton = new QPushButton("Undo");
    this->redoButton = new QPushButton("Redo");

    this->sortedButton = new QRadioButton("Sorted");
    this->shuffledButton = new QRadioButton("Shuffled");

    this->orderButtonGroup = new QButtonGroup(this);
    this->orderButtonGroup->setExclusive(true);
    this->orderButtonGroup->addButton(this->sortedButton);
    this->orderButtonGroup->addButton(this->shuffledButton);

    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    buttonsLayout->addWidget(this->addButton);
    buttonsLayout->addWidget(this->deleteButton);
    buttonsLayout->addWidget(this->updateButton);
    buttonsLayout->addWidget(this->clearButton);

    QHBoxLayout* undoRedoLayout = new QHBoxLayout();
    undoRedoLayout->addWidget(this->undoButton);
    undoRedoLayout->addWidget(this->redoButton);

    QHBoxLayout* orderButtonsLayout = new QHBoxLayout();
    orderButtonsLayout->addWidget(this->sortedButton);
    orderButtonsLayout->addWidget(this->shuffledButton);

    QGroupBox* orderGroupBox = new QGroupBox("Automatic Requirement");
    orderGroupBox->setLayout(orderButtonsLayout);

    QVBoxLayout* rightLayout = new QVBoxLayout();
    rightLayout->addLayout(formLayout);
    rightLayout->addLayout(buttonsLayout);
    rightLayout->addLayout(undoRedoLayout);
    rightLayout->addWidget(orderGroupBox);
    rightLayout->addStretch();

    QVBoxLayout* leftLayout = new QVBoxLayout();
    leftLayout->addWidget(titleLabel);
    leftLayout->addWidget(this->tutorialsTable);

    QHBoxLayout* administratorLayout = new QHBoxLayout();
    administratorLayout->addLayout(leftLayout, 3);
    administratorLayout->addLayout(rightLayout, 2);

    administratorTab->setLayout(administratorLayout);
    return administratorTab;
}

QWidget* TutorialsGUI::createUserTab() {
    QWidget* userTab = new QWidget();

    QLabel* userTitleLabel = new QLabel("User Mode - One-by-one tutorial iteration");

    this->filterPresenterLineEdit = new QLineEdit();
    this->filterPresenterLineEdit->setPlaceholderText("Leave empty to see all tutorials");

    this->filterButton = new QPushButton("Filter by presenter");
    this->nextButton = new QPushButton("Next tutorial");
    this->addToWatchListButton = new QPushButton("Add current tutorial to watch list");
    this->openCurrentTutorialButton = new QPushButton("Open current tutorial link");
    this->openWatchListFileButton = new QPushButton("Open watch list file");
    this->openWatchListTableViewButton = new QPushButton("Open watch list table view");

    QFormLayout* filterLayout = new QFormLayout();
    filterLayout->addRow("Presenter:", this->filterPresenterLineEdit);

    QHBoxLayout* userButtonsLayout = new QHBoxLayout();
    userButtonsLayout->addWidget(this->filterButton);
    userButtonsLayout->addWidget(this->nextButton);
    userButtonsLayout->addWidget(this->openCurrentTutorialButton);
    userButtonsLayout->addWidget(this->addToWatchListButton);

    this->currentTutorialTitleLabel = new QLabel();
    this->currentTutorialPresenterLabel = new QLabel();
    this->currentTutorialDurationLabel = new QLabel();
    this->currentTutorialLikesLabel = new QLabel();
    this->currentTutorialLinkLabel = new QLabel();

    QFormLayout* currentTutorialLayout = new QFormLayout();
    currentTutorialLayout->addRow("Title:", this->currentTutorialTitleLabel);
    currentTutorialLayout->addRow("Presenter:", this->currentTutorialPresenterLabel);
    currentTutorialLayout->addRow("Duration:", this->currentTutorialDurationLabel);
    currentTutorialLayout->addRow("Likes:", this->currentTutorialLikesLabel);
    currentTutorialLayout->addRow("Link:", this->currentTutorialLinkLabel);

    QGroupBox* currentTutorialGroupBox = new QGroupBox("Current tutorial");
    currentTutorialGroupBox->setLayout(currentTutorialLayout);

    this->watchListTable = new QTableWidget();
    this->watchListTable->setColumnCount(6);

    QStringList headers;
    headers << "Title" << "Presenter" << "Minutes" << "Seconds" << "Likes" << "Link";
    this->watchListTable->setHorizontalHeaderLabels(headers);

    this->watchListTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    this->watchListTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    this->watchListTable->setSelectionMode(QAbstractItemView::SingleSelection);
    this->watchListTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    this->likedCheckBox = new QCheckBox("I liked the selected tutorial");
    this->deleteFromWatchListButton = new QPushButton("Delete selected from watch list");

    QHBoxLayout* watchListButtonsLayout = new QHBoxLayout();
    watchListButtonsLayout->addWidget(this->likedCheckBox);
    watchListButtonsLayout->addWidget(this->deleteFromWatchListButton);
    watchListButtonsLayout->addWidget(this->openWatchListFileButton);
    watchListButtonsLayout->addWidget(this->openWatchListTableViewButton);

    QVBoxLayout* watchListLayout = new QVBoxLayout();
    watchListLayout->addWidget(new QLabel("Watch list"));
    watchListLayout->addWidget(this->watchListTable);
    watchListLayout->addLayout(watchListButtonsLayout);

    QVBoxLayout* userLayout = new QVBoxLayout();
    userLayout->addWidget(userTitleLabel);
    userLayout->addLayout(filterLayout);
    userLayout->addLayout(userButtonsLayout);
    userLayout->addWidget(currentTutorialGroupBox);
    userLayout->addLayout(watchListLayout);

    userTab->setLayout(userLayout);
    return userTab;
}

void TutorialsGUI::connectSignalsAndSlots() {
    QObject::connect(this->tutorialsTable, &QTableWidget::itemSelectionChanged,
                     this, &TutorialsGUI::populateFieldsFromSelectedRow);

    QObject::connect(this->addButton, &QPushButton::clicked,
                     this, &TutorialsGUI::addTutorial);

    QObject::connect(this->deleteButton, &QPushButton::clicked,
                     this, &TutorialsGUI::deleteTutorial);

    QObject::connect(this->updateButton, &QPushButton::clicked,
                     this, &TutorialsGUI::updateTutorial);

    QObject::connect(this->clearButton, &QPushButton::clicked,
                     this, &TutorialsGUI::clearFields);

    QObject::connect(this->undoButton, &QPushButton::clicked,
                     this, &TutorialsGUI::undoOperation);

    QObject::connect(this->redoButton, &QPushButton::clicked,
                     this, &TutorialsGUI::redoOperation);

    QObject::connect(this->sortedButton, &QRadioButton::clicked,
                     this, &TutorialsGUI::showSortedTutorials);

    QObject::connect(this->shuffledButton, &QRadioButton::clicked,
                     this, &TutorialsGUI::showShuffledTutorials);

    QObject::connect(this->filterButton, &QPushButton::clicked,
                     this, &TutorialsGUI::filterTutorialsForUser);

    QObject::connect(this->nextButton, &QPushButton::clicked,
                     this, &TutorialsGUI::nextTutorial);

    QObject::connect(this->openCurrentTutorialButton, &QPushButton::clicked,
                     this, &TutorialsGUI::openCurrentTutorial);

    QObject::connect(this->addToWatchListButton, &QPushButton::clicked,
                     this, &TutorialsGUI::addCurrentTutorialToWatchList);

    QObject::connect(this->deleteFromWatchListButton, &QPushButton::clicked,
                     this, &TutorialsGUI::deleteSelectedTutorialFromWatchList);

    QObject::connect(this->openWatchListFileButton, &QPushButton::clicked,
                     this, &TutorialsGUI::openWatchListFile);

    QObject::connect(this->openWatchListTableViewButton, &QPushButton::clicked,
                     this, &TutorialsGUI::openWatchListTableView);

    QShortcut* undoShortcut = new QShortcut(QKeySequence("Ctrl+Z"), this);
    QObject::connect(undoShortcut, &QShortcut::activated,
                     this, &TutorialsGUI::undoOperation);

    QShortcut* redoShortcut = new QShortcut(QKeySequence("Ctrl+Y"), this);
    QObject::connect(redoShortcut, &QShortcut::activated,
                     this, &TutorialsGUI::redoOperation);
}

void TutorialsGUI::populateAdministratorTable() {
    std::vector<Tutorial> tutorials = this->service.getAllTutorialsService();
    this->populateAdministratorTableWithTutorials(tutorials);
}

void TutorialsGUI::populateAdministratorTableWithTutorials(const std::vector<Tutorial>& tutorials) {
    this->tutorialsTable->clearContents();
    this->tutorialsTable->setRowCount(static_cast<int>(tutorials.size()));

    for (int row = 0; row < static_cast<int>(tutorials.size()); row++) {
        const Tutorial& tutorial = tutorials[row];

        this->tutorialsTable->setItem(row, 0,
                                      new QTableWidgetItem(QString::fromStdString(tutorial.getTitle())));

        this->tutorialsTable->setItem(row, 1,
                                      new QTableWidgetItem(QString::fromStdString(tutorial.getPresenter())));

        this->tutorialsTable->setItem(row, 2,
                                      new QTableWidgetItem(QString::number(tutorial.getDurationMinutes())));

        this->tutorialsTable->setItem(row, 3,
                                      new QTableWidgetItem(QString::number(tutorial.getDurationSeconds())));

        this->tutorialsTable->setItem(row, 4,
                                      new QTableWidgetItem(QString::number(tutorial.getLikes())));

        this->tutorialsTable->setItem(row, 5,
                                      new QTableWidgetItem(QString::fromStdString(tutorial.getLink())));
    }
}

void TutorialsGUI::populateWatchListTable() {
    std::vector<Tutorial> tutorials = this->service.getWatchListService();

    this->watchListTable->clearContents();
    this->watchListTable->setRowCount(static_cast<int>(tutorials.size()));

    for (int row = 0; row < static_cast<int>(tutorials.size()); row++) {
        const Tutorial& tutorial = tutorials[row];

        this->watchListTable->setItem(row, 0,
                                      new QTableWidgetItem(QString::fromStdString(tutorial.getTitle())));

        this->watchListTable->setItem(row, 1,
                                      new QTableWidgetItem(QString::fromStdString(tutorial.getPresenter())));

        this->watchListTable->setItem(row, 2,
                                      new QTableWidgetItem(QString::number(tutorial.getDurationMinutes())));

        this->watchListTable->setItem(row, 3,
                                      new QTableWidgetItem(QString::number(tutorial.getDurationSeconds())));

        this->watchListTable->setItem(row, 4,
                                      new QTableWidgetItem(QString::number(tutorial.getLikes())));

        this->watchListTable->setItem(row, 5,
                                      new QTableWidgetItem(QString::fromStdString(tutorial.getLink())));
    }
}

void TutorialsGUI::displayCurrentTutorial() {
    if (this->userTutorials.empty() ||
        this->currentTutorialIndex < 0 ||
        this->currentTutorialIndex >= static_cast<int>(this->userTutorials.size())) {
        this->clearCurrentTutorialLabels();
        return;
    }

    const Tutorial& tutorial = this->userTutorials[this->currentTutorialIndex];

    this->currentTutorialTitleLabel->setText(QString::fromStdString(tutorial.getTitle()));
    this->currentTutorialPresenterLabel->setText(QString::fromStdString(tutorial.getPresenter()));

    QString duration = QString::number(tutorial.getDurationMinutes()) + " minutes and " +
                       QString::number(tutorial.getDurationSeconds()) + " seconds";

    this->currentTutorialDurationLabel->setText(duration);
    this->currentTutorialLikesLabel->setText(QString::number(tutorial.getLikes()));
    this->currentTutorialLinkLabel->setText(QString::fromStdString(tutorial.getLink()));
}

void TutorialsGUI::clearCurrentTutorialLabels() {
    this->currentTutorialTitleLabel->setText("-");
    this->currentTutorialPresenterLabel->setText("-");
    this->currentTutorialDurationLabel->setText("-");
    this->currentTutorialLikesLabel->setText("-");
    this->currentTutorialLinkLabel->setText("-");
}

int TutorialsGUI::readInteger(QLineEdit* lineEdit, const QString& fieldName) const {
    bool conversionOk = false;
    int value = lineEdit->text().toInt(&conversionOk);

    if (!conversionOk) {
        throw std::runtime_error((fieldName + " must be an integer.").toStdString());
    }

    return value;
}

int TutorialsGUI::getSelectedRow(QTableWidget* table) const {
    QList<QTableWidgetItem*> selectedItems = table->selectedItems();

    if (selectedItems.empty()) {
        return -1;
    }

    return selectedItems[0]->row();
}

void TutorialsGUI::populateFieldsFromSelectedRow() {
    int row = this->getSelectedRow(this->tutorialsTable);

    if (row == -1) {
        return;
    }

    this->titleLineEdit->setText(this->tutorialsTable->item(row, 0)->text());
    this->presenterLineEdit->setText(this->tutorialsTable->item(row, 1)->text());
    this->minutesLineEdit->setText(this->tutorialsTable->item(row, 2)->text());
    this->secondsLineEdit->setText(this->tutorialsTable->item(row, 3)->text());
    this->likesLineEdit->setText(this->tutorialsTable->item(row, 4)->text());
    this->linkLineEdit->setText(this->tutorialsTable->item(row, 5)->text());
}

void TutorialsGUI::addTutorial() {
    try {
        std::string title = this->titleLineEdit->text().toStdString();
        std::string presenter = this->presenterLineEdit->text().toStdString();
        int minutes = this->readInteger(this->minutesLineEdit, "Minutes");
        int seconds = this->readInteger(this->secondsLineEdit, "Seconds");
        int likes = this->readInteger(this->likesLineEdit, "Likes");
        std::string link = this->linkLineEdit->text().toStdString();

        this->service.addTutorialService(title, presenter, minutes, seconds, likes, link);

        this->populateAdministratorTable();
        this->populateWatchListTable();

        this->userTutorials = this->service.getAllTutorialsService();

        if (!this->userTutorials.empty()) {
            this->currentTutorialIndex = 0;
            this->displayCurrentTutorial();
        } else {
            this->currentTutorialIndex = -1;
            this->clearCurrentTutorialLabels();
        }

        this->clearFields();

        QMessageBox::information(this, "Success", "Tutorial added successfully.");
    }
    catch (const std::exception& exception) {
        QMessageBox::critical(this, "Error", exception.what());
    }
}

void TutorialsGUI::deleteTutorial() {
    try {
        int row = this->getSelectedRow(this->tutorialsTable);

        if (row == -1) {
            QMessageBox::warning(this, "Warning", "Please select a tutorial first.");
            return;
        }

        std::string title = this->tutorialsTable->item(row, 0)->text().toStdString();
        std::string presenter = this->tutorialsTable->item(row, 1)->text().toStdString();

        this->service.deleteTutorialService(title, presenter);

        this->populateAdministratorTable();
        this->populateWatchListTable();

        this->userTutorials = this->service.getAllTutorialsService();

        if (!this->userTutorials.empty()) {
            this->currentTutorialIndex = 0;
            this->displayCurrentTutorial();
        } else {
            this->currentTutorialIndex = -1;
            this->clearCurrentTutorialLabels();
        }

        this->clearFields();

        QMessageBox::information(this, "Success", "Tutorial deleted successfully.");
    }
    catch (const std::exception& exception) {
        QMessageBox::critical(this, "Error", exception.what());
    }
}

void TutorialsGUI::updateTutorial() {
    try {
        int row = this->getSelectedRow(this->tutorialsTable);

        if (row == -1) {
            QMessageBox::warning(this, "Warning", "Please select a tutorial first.");
            return;
        }

        std::string oldTitle = this->tutorialsTable->item(row, 0)->text().toStdString();
        std::string oldPresenter = this->tutorialsTable->item(row, 1)->text().toStdString();

        std::string newTitle = this->titleLineEdit->text().toStdString();
        std::string newPresenter = this->presenterLineEdit->text().toStdString();
        int newMinutes = this->readInteger(this->minutesLineEdit, "Minutes");
        int newSeconds = this->readInteger(this->secondsLineEdit, "Seconds");
        int newLikes = this->readInteger(this->likesLineEdit, "Likes");
        std::string newLink = this->linkLineEdit->text().toStdString();

        this->service.updateTutorialService(oldTitle, oldPresenter,
                                            newTitle, newPresenter,
                                            newMinutes, newSeconds,
                                            newLikes, newLink);

        this->populateAdministratorTable();
        this->populateWatchListTable();

        this->userTutorials = this->service.getAllTutorialsService();

        if (!this->userTutorials.empty()) {
            this->currentTutorialIndex = 0;
            this->displayCurrentTutorial();
        } else {
            this->currentTutorialIndex = -1;
            this->clearCurrentTutorialLabels();
        }

        this->clearFields();

        QMessageBox::information(this, "Success", "Tutorial updated successfully.");
    }
    catch (const std::exception& exception) {
        QMessageBox::critical(this, "Error", exception.what());
    }
}

void TutorialsGUI::clearFields() {
    this->titleLineEdit->clear();
    this->presenterLineEdit->clear();
    this->minutesLineEdit->clear();
    this->secondsLineEdit->clear();
    this->likesLineEdit->clear();
    this->linkLineEdit->clear();

    this->tutorialsTable->clearSelection();
}

void TutorialsGUI::undoOperation() {
    try {
        this->service.undoService();

        this->populateAdministratorTable();
        this->populateWatchListTable();

        this->userTutorials = this->service.getAllTutorialsService();

        if (!this->userTutorials.empty()) {
            this->currentTutorialIndex = 0;
            this->displayCurrentTutorial();
        } else {
            this->currentTutorialIndex = -1;
            this->clearCurrentTutorialLabels();
        }

        this->clearFields();

        QMessageBox::information(this, "Undo", "Undo operation done successfully.");
    }
    catch (const std::exception& exception) {
        QMessageBox::warning(this, "Undo", exception.what());
    }
}

void TutorialsGUI::redoOperation() {
    try {
        this->service.redoService();

        this->populateAdministratorTable();
        this->populateWatchListTable();

        this->userTutorials = this->service.getAllTutorialsService();

        if (!this->userTutorials.empty()) {
            this->currentTutorialIndex = 0;
            this->displayCurrentTutorial();
        } else {
            this->currentTutorialIndex = -1;
            this->clearCurrentTutorialLabels();
        }

        this->clearFields();

        QMessageBox::information(this, "Redo", "Redo operation done successfully.");
    }
    catch (const std::exception& exception) {
        QMessageBox::warning(this, "Redo", exception.what());
    }
}

void TutorialsGUI::filterTutorialsForUser() {
    std::string presenter = this->filterPresenterLineEdit->text().toStdString();

    this->userTutorials = this->service.getTutorialsByPresenterService(presenter);

    if (this->userTutorials.empty()) {
        this->currentTutorialIndex = -1;
        this->clearCurrentTutorialLabels();
        QMessageBox::information(this, "Info", "There are no tutorials for this presenter.");
        return;
    }

    this->currentTutorialIndex = 0;
    this->displayCurrentTutorial();

    const Tutorial& tutorial = this->userTutorials[this->currentTutorialIndex];
    QDesktopServices::openUrl(QUrl(QString::fromStdString(tutorial.getLink())));
}

void TutorialsGUI::nextTutorial() {
    if (this->userTutorials.empty()) {
        QMessageBox::warning(this, "Warning", "There are no tutorials to iterate.");
        return;
    }

    this->currentTutorialIndex++;

    if (this->currentTutorialIndex == static_cast<int>(this->userTutorials.size())) {
        this->currentTutorialIndex = 0;
    }

    this->displayCurrentTutorial();

    const Tutorial& tutorial = this->userTutorials[this->currentTutorialIndex];
    QDesktopServices::openUrl(QUrl(QString::fromStdString(tutorial.getLink())));
}

void TutorialsGUI::openCurrentTutorial() {
    if (this->userTutorials.empty() ||
        this->currentTutorialIndex < 0 ||
        this->currentTutorialIndex >= static_cast<int>(this->userTutorials.size())) {
        QMessageBox::warning(this, "Warning", "There is no current tutorial.");
        return;
    }

    const Tutorial& tutorial = this->userTutorials[this->currentTutorialIndex];
    QDesktopServices::openUrl(QUrl(QString::fromStdString(tutorial.getLink())));
}

void TutorialsGUI::addCurrentTutorialToWatchList() {
    try {
        if (this->userTutorials.empty() ||
            this->currentTutorialIndex < 0 ||
            this->currentTutorialIndex >= static_cast<int>(this->userTutorials.size())) {
            QMessageBox::warning(this, "Warning", "There is no current tutorial.");
            return;
        }

        const Tutorial& tutorial = this->userTutorials[this->currentTutorialIndex];

        this->service.addToWatchListService(tutorial.getTitle(), tutorial.getPresenter());

        this->populateWatchListTable();

        QMessageBox::information(this, "Success", "Tutorial added to watch list successfully.");
    }
    catch (const std::exception& exception) {
        QMessageBox::critical(this, "Error", exception.what());
    }
}

void TutorialsGUI::deleteSelectedTutorialFromWatchList() {
    try {
        int row = this->getSelectedRow(this->watchListTable);

        if (row == -1) {
            QMessageBox::warning(this, "Warning", "Please select a tutorial from the watch list first.");
            return;
        }

        std::string title = this->watchListTable->item(row, 0)->text().toStdString();
        std::string presenter = this->watchListTable->item(row, 1)->text().toStdString();
        bool liked = this->likedCheckBox->isChecked();

        this->service.deleteFromWatchListService(title, presenter, liked);

        this->populateWatchListTable();
        this->populateAdministratorTable();

        this->userTutorials = this->service.getAllTutorialsService();

        if (!this->userTutorials.empty()) {
            this->currentTutorialIndex = 0;
            this->displayCurrentTutorial();
        } else {
            this->currentTutorialIndex = -1;
            this->clearCurrentTutorialLabels();
        }

        this->likedCheckBox->setChecked(false);

        QMessageBox::information(this, "Success", "Tutorial deleted from watch list successfully.");
    }
    catch (const std::exception& exception) {
        QMessageBox::critical(this, "Error", exception.what());
    }
}

void TutorialsGUI::openWatchListFile() {
    try {
        this->service.displayWatchListFile();
    }
    catch (const std::exception& exception) {
        QMessageBox::critical(this, "Error", exception.what());
    }
}

void TutorialsGUI::openWatchListTableView() {
    WatchListWindow* watchListWindow = new WatchListWindow(this->service.getWatchListService());
    watchListWindow->setAttribute(Qt::WA_DeleteOnClose);
    watchListWindow->show();
}

void TutorialsGUI::showSortedTutorials() {
    std::vector<Tutorial> tutorials = this->service.getAllTutorialsService();

    std::sort(tutorials.begin(), tutorials.end(),
              [](const Tutorial& firstTutorial, const Tutorial& secondTutorial) {
                  if (firstTutorial.getTitle() == secondTutorial.getTitle()) {
                      return firstTutorial.getPresenter() < secondTutorial.getPresenter();
                  }

                  return firstTutorial.getTitle() < secondTutorial.getTitle();
              });

    this->populateAdministratorTableWithTutorials(tutorials);
}

void TutorialsGUI::showShuffledTutorials() {
    std::vector<Tutorial> tutorials = this->service.getAllTutorialsService();

    std::random_device randomDevice;
    std::mt19937 generator(randomDevice());

    std::shuffle(tutorials.begin(), tutorials.end(), generator);

    this->populateAdministratorTableWithTutorials(tutorials);
}