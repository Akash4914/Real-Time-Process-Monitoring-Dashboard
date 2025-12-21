// Real-Time Process Monitoring Dashboard
// This file handles the GUI logic including charts, tables,
// and periodic updates using Qt framework.
// Last update: Improved documentation and real-time performance tuning

#include "dashboard.h"

#include <QVBoxLayout>
#include <QHeaderView>

// Constructor
Dashboard::Dashboard(QWidget* parent)
    : QMainWindow(parent), timeIndex(0) {

    resize(1000, 700);
    setWindowTitle("Real-Time Process Monitoring Dashboard");

    QWidget* central = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(central);

    // ===== CPU GRAPH =====
    cpuSeries = new QLineSeries();
    cpuChart = new QChart();
    cpuChart->addSeries(cpuSeries);
    cpuChart->createDefaultAxes();
    cpuChart->axisY()->setRange(0, 100);
    cpuChart->setTitle("CPU Usage (%)");

    QChartView* cpuView = new QChartView(cpuChart);
    cpuView->setRenderHint(QPainter::Antialiasing);
    layout->addWidget(cpuView);

    // ===== MEMORY GRAPH =====
    memSeries = new QLineSeries();
    memChart = new QChart();
    memChart->addSeries(memSeries);
    memChart->createDefaultAxes();
    memChart->axisY()->setRange(0, 100);
    memChart->setTitle("Memory Usage (%)");

    QChartView* memView = new QChartView(memChart);
    memView->setRenderHint(QPainter::Antialiasing);
    layout->addWidget(memView);

    // ===== PROCESS TABLE =====
// Fetch latest system data    table = new QTableWidget();
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels(
        {"PID", "Name", "State", "CPU (%)", "Memory (MB)"}
    );
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    layout->addWidget(table);

    setCentralWidget(central);

    // ===== TIMER =====
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Dashboard::updateDashboard);
    timer->start(2000);   // 2 seconds refresh (smooth & stable)
}

// ===== UPDATE DASHBOARD =====
void Dashboard::updateDashboard() {
    // Fetch latest system data
    reader.update();
    // Append CPU and memory values to graph series
    double cpu = reader.getTotalCPUUsage();
    double mem = reader.getMemoryUsage();

    cpuSeries->append(timeIndex, cpu);
    memSeries->append(timeIndex, mem);
    timeIndex++;

    // Sliding X-axis window (real-time effect)
    const int windowSize = 60;

    if (timeIndex > windowSize) {
        cpuChart->axisX()->setRange(timeIndex - windowSize, timeIndex);
        memChart->axisX()->setRange(timeIndex - windowSize, timeIndex);
    } else {
        cpuChart->axisX()->setRange(0, windowSize);
        memChart->axisX()->setRange(0, windowSize);
    }

    populateTable(reader.getProcesses());
}

// ===== POPULATE PROCESS TABLE =====
void Dashboard::populateTable(const std::vector<ProcessInfo>& processes) {

    table->setSortingEnabled(false);
    table->setRowCount(processes.size());

    for (int i = 0; i < processes.size(); i++) {
        table->setItem(i, 0,
            new QTableWidgetItem(QString::number(processes[i].pid)));

        table->setItem(i, 1,
            new QTableWidgetItem(QString::fromStdString(processes[i].name)));

        table->setItem(i, 2,
            new QTableWidgetItem(QString::fromStdString(processes[i].state)));

        table->setItem(i, 3,
            new QTableWidgetItem(QString::number(processes[i].cpuPercent, 'f', 1)));

        table->setItem(i, 4,
            new QTableWidgetItem(QString::number(
                processes[i].memoryKB / 1024.0, 'f', 1)));
    }

    table->setSortingEnabled(true);
}

