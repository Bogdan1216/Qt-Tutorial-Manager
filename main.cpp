#include <QApplication>
#include <memory>

#include "gui/TutorialsGUI.h"
#include "service/Service.h"
#include "watchlist/HTMLWatchList.h"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);

    std::unique_ptr<WatchList> watchList = std::make_unique<HTMLWatchList>("watchlist.html");

    Service service("tutorials.txt", std::move(watchList));

    TutorialsGUI gui(service);
    gui.show();

    return application.exec();
}