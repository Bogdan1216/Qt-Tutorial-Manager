#ifndef A8_9_BOGDAN1216_TUTORIALSTABLEMODEL_H
#define A8_9_BOGDAN1216_TUTORIALSTABLEMODEL_H

#include <QAbstractTableModel>
#include <vector>

#include "../domain/Tutorial.h"

class TutorialsTableModel : public QAbstractTableModel {
private:
    std::vector<Tutorial> tutorials;

public:
    explicit TutorialsTableModel(const std::vector<Tutorial>& tutorials,
                                 QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    QVariant data(const QModelIndex& index,
                  int role = Qt::DisplayRole) const override;

    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    void setTutorials(const std::vector<Tutorial>& newTutorials);
};

#endif