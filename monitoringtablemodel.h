#ifndef MONITORINGTABLEMODEL_H
#define MONITORINGTABLEMODEL_H

#include <QAbstractTableModel>
#include "monitoringdata.h"

class MonitoringTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit MonitoringTableModel(QObject *parent = nullptr);

    // Required QAbstractTableModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Data access methods
    void refreshData();
    void setData(const MonitoringDataSet &data);
    MonitoringDataSet getData() const;
    void setMetricValue(int row, int column, double value);
    double getMetricValue(int row, int column) const;
    QVector<double> getColumnData(int column) const;

private:
    MonitoringDataSet m_data;
};

#endif // MONITORINGTABLEMODEL_H
