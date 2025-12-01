#include "monitoringtablewidget.h"
#include "ui_monitoringtablewidget.h"
#include <QHeaderView>

MonitoringTableWidget::MonitoringTableWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MonitoringTableWidget)
    , m_model(new MonitoringTableModel(this))
    , m_readOnly(true) {
    ui->setupUi(this);

    // Set the model on the table view
    ui->tableView->setModel(m_model);

    // Configure table view properties
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionMode(QAbstractItemView::NoSelection);

    // Configure horizontal header
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);

    // Configure vertical header
    ui->tableView->verticalHeader()->setDefaultSectionSize(25);
    ui->tableView->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);

    // Enable and style corner button to properly separate headers
    ui->tableView->setCornerButtonEnabled(true);

    // Style the corner button to make it visible
    ui->tableView->setStyleSheet(
        "QTableView QTableCornerButton::section {"
        "    background-color: #e0e0e0;"
        "    border: 1px solid #a0a0a0;"
        "    border-top: none;"
        "    border-left: none;"
        "}"
    );

    // Connect internal signals
    connect(ui->tableView, &QTableView::clicked,
            this, &MonitoringTableWidget::onCellClicked);
    connect(ui->tableView, &QTableView::doubleClicked,
            this, &MonitoringTableWidget::onCellDoubleClicked);

    // Resize columns to contents
    resizeColumnsToContents();
}

MonitoringTableWidget::~MonitoringTableWidget() {
    delete ui;
}

void MonitoringTableWidget::setData(const MonitoringDataSet &data) {
    m_model->setData(data);
    emit dataChanged();
}

MonitoringDataSet MonitoringTableWidget::getData() const {
    return m_model->getData();
}

void MonitoringTableWidget::setMetricValue(int row, int column, double value) {
    m_model->setMetricValue(row, column, value);
    emit dataChanged();
}

double MonitoringTableWidget::getMetricValue(int row, int column) const {
    return m_model->getMetricValue(row, column);
}

QVector<double> MonitoringTableWidget::getColumnData(int column) const {
    return m_model->getColumnData(column);
}

void MonitoringTableWidget::setReadOnly(bool readOnly) {
    m_readOnly = readOnly;
    if (readOnly) {
        ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    } else {
        ui->tableView->setEditTriggers(QAbstractItemView::DoubleClicked |
                                       QAbstractItemView::EditKeyPressed);
    }
}

bool MonitoringTableWidget::isReadOnly() const {
    return m_readOnly;
}

void MonitoringTableWidget::refreshData() {
    m_model->refreshData();
    emit dataRefreshed();
}

void MonitoringTableWidget::resizeColumnsToContents() {
    ui->tableView->resizeColumnsToContents();
}

void MonitoringTableWidget::onCellClicked(const QModelIndex &index) {
    if (index.isValid()) {
        emit cellClicked(index.row(), index.column());
    }
}

void MonitoringTableWidget::onCellDoubleClicked(const QModelIndex &index) {
    if (index.isValid()) {
        emit cellDoubleClicked(index.row(), index.column());
    }
}
