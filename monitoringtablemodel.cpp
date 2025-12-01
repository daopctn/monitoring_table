#include "monitoringtablemodel.h"

MonitoringTableModel::MonitoringTableModel(QObject *parent)
    : QAbstractTableModel(parent) {
}

int MonitoringTableModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 20;
}

int MonitoringTableModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 3;
}

QVariant MonitoringTableModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid())
        return QVariant();

    int row = index.row();
    int col = index.column();

    if (row < 0 || row >= m_data.rowCount() || col < 0 || col >= m_data.columnCount())
        return QVariant();

    if (role == Qt::DisplayRole) {
        double value = m_data.getValue(row, col);
        return QString::number(value, 'f', 2);
    } else if (role == Qt::TextAlignmentRole) {
        return Qt::AlignCenter;
    }

    return QVariant();
}

QVariant MonitoringTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole)
        return QVariant();

    if (orientation == Qt::Horizontal) {
        switch (section) {
        case 0:
            return QString("Total");
        case 1:
            return QString("Object 1");
        case 2:
            return QString("Object 2");
        default:
            return QVariant();
        }
    } else {
        // Vertical headers
        if (section >= 0 && section < 20) {
            return QString("Header%1").arg(section + 1);
        }
    }

    return QVariant();
}

void MonitoringTableModel::refreshData() {
    m_data.generateRandomData();
    emit dataChanged(index(0, 0), index(rowCount() - 1, columnCount() - 1));
}

void MonitoringTableModel::setData(const MonitoringDataSet &data) {
    m_data = data;
    emit dataChanged(index(0, 0), index(rowCount() - 1, columnCount() - 1));
}

MonitoringDataSet MonitoringTableModel::getData() const {
    return m_data;
}

void MonitoringTableModel::setMetricValue(int row, int column, double value) {
    if (row < 0 || row >= m_data.rowCount() || column < 0 || column >= m_data.columnCount())
        return;

    m_data.setValue(row, column, value);
    emit dataChanged(index(row, column), index(row, column));
}

double MonitoringTableModel::getMetricValue(int row, int column) const {
    if (row < 0 || row >= m_data.rowCount() || column < 0 || column >= m_data.columnCount())
        return 0.0;

    return m_data.getValue(row, column);
}

QVector<double> MonitoringTableModel::getColumnData(int column) const {
    return m_data.getColumnData(column);
}
