#pragma once

#include <QAbstractTableModel>
#include <vector>
#include <QString>
#include "../core/RungeKutta4.h"

class TableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit TableModel(QObject *parent = nullptr);

    // Метод для обновления данных из AppController
    void setRecords(const std::vector<StepRecord>& records, bool isTestTask);

    // Обязательные методы для QAbstractTableModel
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

private:
    std::vector<StepRecord> m_records;
    bool m_isTestTask = true;

    // Вспомогательный метод для красивого вывода вектора (u) или (u, u')
    QString formatState(const State& s) const;
};