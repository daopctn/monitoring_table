#include "monitoringtablewidget.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MonitoringTableWidget widget;
    widget.setWindowTitle("Monitoring Table");
    widget.resize(800, 600);
    widget.show();

    return app.exec();
}
