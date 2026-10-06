#include "TutorialsTableModel.h"

#include <QString>

TutorialsTableModel::TutorialsTableModel(const std::vector<Tutorial>& tutorials,
                                         QObject* parent)
        : QAbstractTableModel(parent), tutorials(tutorials) {
}

int TutorialsTableModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid()) {
        return 0;
    }

    return static_cast<int>(this->tutorials.size());
}

int TutorialsTableModel::columnCount(const QModelIndex& parent) const {
    if (parent.isValid()) {
        return 0;
    }

    return 6;
}

QVariant TutorialsTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid()) {
        return QVariant();
    }

    if (role != Qt::DisplayRole) {
        return QVariant();
    }

    const Tutorial& tutorial = this->tutorials[index.row()];

    switch (index.column()) {
        case 0:
            return QString::fromStdString(tutorial.getTitle());
        case 1:
            return QString::fromStdString(tutorial.getPresenter());
        case 2:
            return tutorial.getDurationMinutes();
        case 3:
            return tutorial.getDurationSeconds();
        case 4:
            return tutorial.getLikes();
        case 5:
            return QString::fromStdString(tutorial.getLink());
        default:
            return QVariant();
    }
}

QVariant TutorialsTableModel::headerData(int section,
                                         Qt::Orientation orientation,
                                         int role) const {
    if (role != Qt::DisplayRole) {
        return QVariant();
    }

    if (orientation == Qt::Vertical) {
        return section + 1;
    }

    switch (section) {
        case 0:
            return "Title";
        case 1:
            return "Presenter";
        case 2:
            return "Minutes";
        case 3:
            return "Seconds";
        case 4:
            return "Likes";
        case 5:
            return "Link";
        default:
            return QVariant();
    }
}

void TutorialsTableModel::setTutorials(const std::vector<Tutorial>& newTutorials) {
    this->beginResetModel();
    this->tutorials = newTutorials;
    this->endResetModel();
}