#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QMainWindow>
#include <QTimer>
#include <QTableWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include "processreader.h"

QT_CHARTS_USE_NAMESPACE

class Dashboard : public QMainWindow {
    Q_OBJECT

public:
    Dashboard(QWidget* parent = nullptr);

private slots:
    void updateDashboard();

private:
    ProcessReader reader;
    QLineSeries *cpuSeries, *memSeries;
    QChart *cpuChart, *memChart;
    QTableWidget *table;
    QTimer *timer;
    int timeIndex;

    void populateTable(const std::vector<ProcessInfo>&);
};

#endif
