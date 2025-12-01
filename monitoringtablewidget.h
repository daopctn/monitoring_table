#ifndef MONITORINGTABLEWIDGET_H
#define MONITORINGTABLEWIDGET_H

#include <QWidget>
#include "monitoringtablemodel.h"

namespace Ui {
class MonitoringTableWidget;
}

class MonitoringTableWidget : public QWidget {
    Q_OBJECT

public:
    explicit MonitoringTableWidget(QWidget *parent = nullptr);
    ~MonitoringTableWidget();

    // Public API methods
    void setData(const MonitoringDataSet &data);
    MonitoringDataSet getData() const;
    void setMetricValue(int row, int column, double value);
    double getMetricValue(int row, int column) const;
    QVector<double> getColumnData(int column) const;
    void setReadOnly(bool readOnly);
    bool isReadOnly() const;

public slots:
    void refreshData();
    void resizeColumnsToContents();

signals:
    void dataChanged();
    void dataRefreshed();
    void cellClicked(int row, int column);
    void cellDoubleClicked(int row, int column);

private slots:
    void onCellClicked(const QModelIndex &index);
    void onCellDoubleClicked(const QModelIndex &index);

private:
    Ui::MonitoringTableWidget *ui;
    MonitoringTableModel *m_model;
    bool m_readOnly;
};

#endif // MONITORINGTABLEWIDGET_H
