#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtCharts>
#include <QTabWidget>
#include <QChartView>
#include "experiment.h"
#include "centroid.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private:
    Ui::MainWindow *ui;
    void create_graph( std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>> data_v, int amt_iter,  std::vector<std::vector<std::vector<Centroid>>> cent_history, int repeat);
};
#endif
