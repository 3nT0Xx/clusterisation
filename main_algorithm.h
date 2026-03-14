#ifndef MAIN_ALGORITHM_H
#define MAIN_ALGORITHM_H
#include <QObject>
#include<vector>
#include <utility>

#include "centroid.h"
#include"experiment.h"

class m_alg : public QObject{
    Q_OBJECT
public:
    explicit m_alg(){};
public slots:
    std::pair< std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>>, std::vector<std::vector<std::vector<Centroid>>>> main_alg(int iter_amt);
};

#endif // MAIN_ALGORITHM_H
