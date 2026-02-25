#include "TableModel.h"

TableModel::TableModel(QObject *parent) : QAbstractTableModel(parent) {}

void TableModel::setRecords(const std::vector<StepRecord>& records, bool isTestTask) {
    beginResetModel(); // Говорим интерфейсу, что данные сейчас изменятся
    m_records = records;
    m_isTestTask = isTestTask;
    endResetModel(); // Данные обновлены, можно перерисовывать таблицу
}

int TableModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return m_records.size();
}

int TableModel::columnCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    // Для тестовой задачи 11 столбцов, для основной — 9
    return m_isTestTask ? 11 : 9;
}

QString TableModel::formatState(const State& s) const {
    if (s.empty()) return "";
    if (s.size() == 1) return QString::number(s[0], 'g', 6);
    return QString("(%1; %2)").arg(s[0], 0, 'g', 5).arg(s[1], 0, 'g', 5);
}

QVariant TableModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) return QVariant();

    const auto& rec = m_records[index.row()];

    switch (index.column()) {
        case 0: return rec.i;
        case 1: return rec.xi;
        case 2: return formatState(rec.vi);
        case 3: return formatState(rec.v2i);
        case 4: return formatState(rec.vi_minus_v2i);
        case 5: return rec.OLP;
        case 6: return rec.hi;
        case 7: return rec.C1;
        case 8: return rec.C2;
        // Эти столбцы запрашиваются только если m_isTestTask == true
        case 9: return formatState(rec.ui);
        case 10: return rec.abs_ui_minus_vi;
        default: return QVariant();
    }
}

QVariant TableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) return QVariant();

    // Используем юникод для красивых индексов
    QStringList headers = {"i", "xᵢ", "vᵢ", "v₂ᵢ", "vᵢ - v₂ᵢ", "ОЛП", "hᵢ", "C1", "C2"};
    if (m_isTestTask) {
        headers << "uᵢ" << "|uᵢ - vᵢ|";
    }

    if (section < headers.size()) {
        return headers[section];
    }
    return QVariant();
}

QHash<int, QByteArray> TableModel::roleNames() const {
    return { {Qt::DisplayRole, "display"} };
}