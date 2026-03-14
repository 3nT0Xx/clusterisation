#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "main_algorithm.h"
#include <QFileInfo>
#include <QColor>
#include <QTabWidget>
#include <QChartView>
#include <QChart>
#include <QScatterSeries>
#include <QString>
#include <QDebug>
#include <QLayout>
#include <QVector>
#include <QPixmap>
#include "qcustomplot.h"

void MainWindow::create_graph( std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>> data_v, int amt_iter, std::vector<std::vector<std::vector<Centroid>>> cent_history, int repeat){
    std::vector<QCustomPlot*> plots;
    QCustomPlot *p1 = new QCustomPlot; QCustomPlot *p2 = new QCustomPlot; QCustomPlot *p3 = new QCustomPlot; QCustomPlot *p4 = new QCustomPlot; QCustomPlot *p5 = new QCustomPlot; QCustomPlot *p6 = new QCustomPlot;
    plots.push_back(p1);plots.push_back(p2);plots.push_back(p3);plots.push_back(p4);plots.push_back(p5);plots.push_back(p6);
    std::vector<std::vector<int>> param_sets = {{1,2},{1,3},{1,4},{2,3},{2,4},{3,4}};
    int cur_graph = 0;
    for (const auto &graph_data : data_v){
        QCustomPlot *plot = plots[cur_graph];
        QString Vertical_name = QString::number(param_sets[cur_graph][1]); QString Horizontal_name = QString::number(param_sets[cur_graph][0]);
        QString Text = QString::number(param_sets[cur_graph][0]) +"-"+QString::number(param_sets[cur_graph][1]);
        plot->plotLayout()->insertRow(0);
        plot->plotLayout()->addElement(0,0,new QCPTextElement(plot,Text, QFont("Times", 10)));
        plot->legend->setVisible(true);
        cur_graph++;
        std::vector<QCPScatterStyle::ScatterShape> shapes = {QCPScatterStyle::ssSquare, QCPScatterStyle::ssCircle, QCPScatterStyle::ssCross, QCPScatterStyle::ssTriangle};
        int graph_amt = 0;
        for(const auto &cluster : graph_data.second.first){
            plot->addGraph();
            QVector<double> x,y;
            int amt_p = 0;
            for (Experiment e : cluster){
                x.append(e.get_param1());
                y.append(e.get_param_2());
                amt_p++;
            }
            plot->graph(graph_amt)->addData(x,y);
            plot->graph(graph_amt)->setScatterStyle(QCPScatterStyle(shapes[graph_amt % 4],12));
            plot->graph(graph_amt)->setLineStyle(QCPGraph::lsNone);
            plot->graph(graph_amt)->setName("Кластер " + QString::number(graph_amt%4 + 1) + " - " + QString::number(amt_p) + " точек");
            plot->setMinimumSize(1920,450);
            plot->setMaximumSize(1920,550);
            plot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            plot->rescaleAxes();
            graph_amt++;
        }
        for (Centroid c: graph_data.second.second){
            QVector<double> x,y;
            QPen red_pen;red_pen.setColor(QColor(255,7,58));
            plot->addGraph();
            x.append(c.get_param1());
            y.append(c.get_param_2());
            plot->graph(graph_amt)->addData(x,y);
            plot->graph(graph_amt)->setScatterStyle(QCPScatterStyle(shapes[graph_amt % 4],12));
            plot->graph(graph_amt)->setPen(red_pen);
            plot->graph(graph_amt)->setLineStyle(QCPGraph::lsNone);
            plot->graph(graph_amt)->setName("Центроид " + QString::number(graph_amt%4 + 1));
            plot->graph(graph_amt)->rescaleAxes(true);
            graph_amt++;
        }
        auto one_graph_cent_history = cent_history[cur_graph - 1];
        for (auto one_cent_hist :  one_graph_cent_history){
            QPen red_pen;red_pen.setColor(QColor(255,77,77,96));
            plot->addGraph();
            QVector<double> line_x, line_y;
            unsigned int last_el = static_cast<unsigned int>(one_cent_hist.size());
            for (unsigned int i = 0; i < last_el; i++){
                line_x.append(one_cent_hist[i].get_param1());
                line_y.append(one_cent_hist[i].get_param_2());
            }
            for (int i = 0; i < line_x.size() - 1; i++){
                QCPItemLine *line = new QCPItemLine(plot);
                line->start->setCoords(line_x[i], line_y[i]);
                line->end->setCoords(line_x[i+1], line_y[i+1]);
                line->setPen(red_pen);
                line->setHead(QCPLineEnding::esFlatArrow);
            }
            line_x.pop_front(); line_x.pop_back();
            line_y.pop_front(); line_y.pop_back();
            plot->graph(graph_amt)->addData(line_x, line_y);
            plot->graph(graph_amt)->setPen(red_pen);
            plot->graph(graph_amt)->setScatterStyle(QCPScatterStyle(shapes[graph_amt % 4],12));
            plot->graph(graph_amt)->setLineStyle(QCPGraph::lsNone);
            plot->graph(graph_amt)->rescaleAxes(true);
            plot->graph(graph_amt)->setName("История центроида " + QString::number(graph_amt%4 + 1));
            graph_amt++;
        }
        plot->replot();
        plot->xAxis->setRangeUpper(1.2 * plot->xAxis->range().upper);
        plot->xAxis->setRangeLower(0.95 * plot->xAxis->range().lower);
        plot->yAxis->scaleRange(1.1, plot->yAxis->range().center());
        QCPItemText *xLabel = new QCPItemText(plot);
        xLabel->setPositionAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        xLabel->position->setType(QCPItemPosition::ptAxisRectRatio);
        xLabel->position->setCoords(1.0, 1.0);
        xLabel->setText(Horizontal_name);
        xLabel->setFont(QFont("Times", 10));
        xLabel->setClipToAxisRect(false); // важно — иначе обрежется

        // Подпись в конце оси Y (сверху) — ПОСЛЕ масштабирования
        QCPItemText *yLabel = new QCPItemText(plot);
        yLabel->setPositionAlignment(Qt::AlignLeft | Qt::AlignBottom);
        yLabel->position->setType(QCPItemPosition::ptAxisRectRatio);
        yLabel->position->setCoords(0.0, 0.0);
        yLabel->setText(Vertical_name);
        yLabel->setFont(QFont("Times", 10));
        yLabel->setClipToAxisRect(false); // важно

        plot->replot(); // второй replot чтобы подписи попали в pixmap
        QString bmp_filename = QString::number(param_sets[cur_graph - 1][0]) + "-"
                               + QString::number(param_sets[cur_graph - 1][1])
                               + "_iter" + QString::number(repeat) + ".bmp";
        QPixmap pixmap = plot->toPixmap(800, 480);
        pixmap.save(bmp_filename, "BMP");
    }
    std::vector<QWidget*> tabs = {ui->tab, ui->tab_2, ui->tab_3,ui->tab_4,ui->tab_5,ui->tab_6};
    std::vector<QLayout*> layouts = {ui->tab1_layout, ui->tab2_layout, ui->tab3_layout, ui->tab4_layout, ui->tab5_layout, ui->tab6_layout};
    std::vector<QWidget*> widget_layouts = {ui->verticalLayoutWidget, ui->verticalLayoutWidget_2, ui->verticalLayoutWidget_3, ui->verticalLayoutWidget_7, ui->verticalLayoutWidget_8, ui->verticalLayoutWidget_9};
    for (int i = 0; i < 6; i++){
        plots[i]->plotLayout()->setAutoMargins(QCP::msAll);
        plots[i]->plotLayout()->setMargins(QMargins(0, 0, 0, 0));

        tabs[i]->setContentsMargins(0,0,0,0);
        tabs[i]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        widget_layouts[i]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        widget_layouts[i]->setFixedSize(1920,1000);
        layouts[i]->setContentsMargins(QMargins(0,0,0,0));
        layouts[i]->setSpacing(0);
        layouts[i]->addWidget(plots[i]);
        QString Text = QString::number(param_sets[i][0]) + "-" + QString::number(param_sets[i][1]);
        ui->tabWidget->setTabText(i,Text);
    }

}


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    for (int i = 0; i < 20; i++){
    m_alg *alg = new m_alg();
    std::pair< std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>>, std::vector<std::vector<std::vector<Centroid>>>> full_res_1000 = alg->main_alg(1000);
    std::pair< std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>>, std::vector<std::vector<std::vector<Centroid>>>> full_res_10000 = alg->main_alg(10000);
    std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>> res_1000 = full_res_1000.first;
    std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>> res_10000 = full_res_10000.first;
    create_graph(res_1000, 1000, full_res_1000.second, i);
    create_graph(res_10000, 10000, full_res_10000.second, i);
    this->setCentralWidget(ui->tabWidget);
    ui->tabWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // ui->gridLayoutWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // ui->gridLayout->setSizeConstraint(QLayout::SetMaximumSize);
    // ui->gridLayoutWidget->setFixedSize(1920,1080);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}
