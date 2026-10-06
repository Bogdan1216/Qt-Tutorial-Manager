#ifndef A10_BOGDAN1216_1_TUTORIALSGUI_H
#define A10_BOGDAN1216_1_TUTORIALSGUI_H

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QLabel>
#include <QCheckBox>
#include <QRadioButton>
#include <QButtonGroup>

#include <vector>

#include "../service/Service.h"

class TutorialsGUI : public QWidget {
    Q_OBJECT

private:
    Service& service;

    QTabWidget* mainTabWidget;

    QTableWidget* tutorialsTable;

    QLineEdit* titleLineEdit;
    QLineEdit* presenterLineEdit;
    QLineEdit* minutesLineEdit;
    QLineEdit* secondsLineEdit;
    QLineEdit* likesLineEdit;
    QLineEdit* linkLineEdit;

    QPushButton* addButton;
    QPushButton* deleteButton;
    QPushButton* updateButton;
    QPushButton* clearButton;

    QPushButton* undoButton;
    QPushButton* redoButton;

    QRadioButton* sortedButton;
    QRadioButton* shuffledButton;
    QButtonGroup* orderButtonGroup;

    QLineEdit* filterPresenterLineEdit;
    QPushButton* filterButton;
    QPushButton* nextButton;
    QPushButton* addToWatchListButton;
    QPushButton* openCurrentTutorialButton;
    QPushButton* openWatchListFileButton;
    QPushButton* openWatchListTableViewButton;

    QLabel* currentTutorialTitleLabel;
    QLabel* currentTutorialPresenterLabel;
    QLabel* currentTutorialDurationLabel;
    QLabel* currentTutorialLikesLabel;
    QLabel* currentTutorialLinkLabel;

    QTableWidget* watchListTable;
    QCheckBox* likedCheckBox;
    QPushButton* deleteFromWatchListButton;

    std::vector<Tutorial> userTutorials;
    int currentTutorialIndex;

    void initializeGUI();
    QWidget* createAdministratorTab();
    QWidget* createUserTab();
    void connectSignalsAndSlots();

    void populateAdministratorTable();
    void populateAdministratorTableWithTutorials(const std::vector<Tutorial>& tutorials);
    void populateWatchListTable();

    void displayCurrentTutorial();
    void clearCurrentTutorialLabels();

    int readInteger(QLineEdit* lineEdit, const QString& fieldName) const;
    int getSelectedRow(QTableWidget* table) const;

private slots:
    void populateFieldsFromSelectedRow();

    void addTutorial();
    void deleteTutorial();
    void updateTutorial();
    void clearFields();

    void undoOperation();
    void redoOperation();

    void filterTutorialsForUser();
    void nextTutorial();
    void openCurrentTutorial();
    void addCurrentTutorialToWatchList();
    void deleteSelectedTutorialFromWatchList();

    void openWatchListFile();
    void openWatchListTableView();

    void showSortedTutorials();
    void showShuffledTutorials();

public:
    explicit TutorialsGUI(Service& service, QWidget* parent = nullptr);
};

#endif