#ifndef MONITORINGDATA_H
#define MONITORINGDATA_H

#include <QString>
#include <QVector>
#include <QRandomGenerator>

// Represents one object's data across all metrics (one column)
struct ObjectData {
    QString name;               // "Total", "Object 1", or "Object 2"
    QVector<double> metrics;    // 20 metric values

    ObjectData() : name("") {
        metrics.resize(20);
        metrics.fill(0.0);
    }

    ObjectData(const QString& objectName) : name(objectName) {
        metrics.resize(20);
        metrics.fill(0.0);
    }

    void generateRandomData() {
        for (int i = 0; i < metrics.size(); ++i) {
            metrics[i] = QRandomGenerator::global()->bounded(100.0);
        }
    }

    double& operator[](int metricIndex) {
        return metrics[metricIndex];
    }

    const double& operator[](int metricIndex) const {
        return metrics[metricIndex];
    }
};

// Contains data for all objects (3 columns: Total, Object1, Object2)
class MonitoringDataSet {
public:
    ObjectData total;
    ObjectData object1;
    ObjectData object2;
    QVector<QString> metricNames;  // 20 row headers

    MonitoringDataSet() {
        // Initialize object names
        total = ObjectData("Total");
        object1 = ObjectData("Object 1");
        object2 = ObjectData("Object 2");

        // Initialize metric names (row headers)
        metricNames.reserve(20);
        for (int i = 0; i < 20; ++i) {
            metricNames.append(QString("Header%1").arg(i + 1));
        }

        generateRandomData();
    }

    void generateRandomData() {
        total.generateRandomData();
        object1.generateRandomData();
        object2.generateRandomData();
    }

    // Get data for a specific object (column)
    ObjectData& getObject(int column) {
        switch (column) {
        case 0: return total;
        case 1: return object1;
        case 2: return object2;
        default: return total;
        }
    }

    const ObjectData& getObject(int column) const {
        switch (column) {
        case 0: return total;
        case 1: return object1;
        case 2: return object2;
        default: return total;
        }
    }

    // Get a specific cell value
    double getValue(int row, int column) const {
        const ObjectData& obj = getObject(column);
        if (row >= 0 && row < obj.metrics.size()) {
            return obj.metrics[row];
        }
        return 0.0;
    }

    // Set a specific cell value
    void setValue(int row, int column, double value) {
        ObjectData& obj = getObject(column);
        if (row >= 0 && row < obj.metrics.size()) {
            obj.metrics[row] = value;
        }
    }

    // Get all values for a column (object)
    QVector<double> getColumnData(int column) const {
        return getObject(column).metrics;
    }

    int rowCount() const {
        return 20;
    }

    int columnCount() const {
        return 3;
    }
};

#endif // MONITORINGDATA_H
