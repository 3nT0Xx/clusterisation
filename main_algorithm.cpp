#include <fstream>
#include <QFileInfo>
#include <string>
#include <vector>
#include <utility>
#include <ctime>
#include <fstream>
#include "Centroid.h"
#include "Experiment.h"
#include "main_algorithm.h"
#include "minkowski_distance.h"
#include <QDebug>

void fill_experiment_storage(std::vector<Experiment>& exp_storage, int p_n_1, int p_n_2){
    QFileInfo f; f.setFile("data.txt");
    std::string path = f.absoluteFilePath().toStdString().substr(0,f.absoluteFilePath().toStdString().find("build")) + "data.txt";
    std::ifstream file; file.open(path);
    std::string num, par1, par2, par3, par4;
    std::vector<std::string> par_v;
    while (file >> num >> par1 >> par2 >> par3 >> par4) {
        par_v.push_back(par1);par_v.push_back(par2);par_v.push_back(par3);par_v.push_back(par4);
        std::string u_p_1 = par_v[p_n_1];
        std::string u_p_2 = par_v[p_n_2];
        Experiment e(num, std::stoi(u_p_1), std::stoi(u_p_2));
        exp_storage.push_back(e);
        par_v.clear();
    }
    file.close();
}
std::vector<double> get_centroid(std::vector<Experiment> &cluster, std::vector<Experiment> &experiment_storage) {
    if (cluster.size() == 0){
        int rand_e_n = rand() % 60;
        double c1 = experiment_storage[rand_e_n].get_param1();
        double c2 = experiment_storage[rand_e_n].get_param_2();
        return { c1, c2};
    }
    std::vector<double> res = {};
    double amt = 0, sum_param_1 = 0, sum_param_2 = 0;
    for (Experiment e : cluster) {
        amt++;
        sum_param_1 += e.get_param1();
        sum_param_2 += e.get_param_2();
    }
    res.push_back(sum_param_1 / amt);
    res.push_back(sum_param_2 / amt);
    return res;
}
double get_distance_between(Centroid center, Experiment exp) {
    double dist = distance(center.get_param1(), center.get_param_2(), exp.get_param1(), exp.get_param_2());
    return dist;
}
double get_distance_between_c(Centroid c1, Centroid c2){
    double dist = distance(c1.get_param1(), c1.get_param_2(), c2.get_param1(), c2.get_param_2());
    return dist;
}

std::vector<Centroid> generate_first_centroids (std::vector<Experiment> experiment_storage){
    srand(static_cast<unsigned int>(time(0)));
    int r = rand() % 60;
    Centroid c1(0,experiment_storage[r].get_param1(), experiment_storage[r].get_param_2());
    double dist = -1;
    double farthest_i = -1;
    for (int i = 0; i < 60; i++){
        double d = get_distance_between(c1, experiment_storage[i]);
        if (d > dist){
            farthest_i = i;
            dist = d;
        }
    }
    dist = -1;
    Centroid c2(1, experiment_storage[farthest_i].get_param1(), experiment_storage[farthest_i].get_param_2());
    for (int i = 0; i < 60; i++){
        double d1 = get_distance_between(c1, experiment_storage[i]) ;
        double d2 = get_distance_between(c2, experiment_storage[i]) ;
        double d  = d1 + d2;
        if (d > dist){
            farthest_i = i;
            dist = d1;
        }
    }
    Centroid c3(2, experiment_storage[farthest_i].get_param1(), experiment_storage[farthest_i].get_param_2());
    dist = -1;
    for (int i = 0; i < 60; i++){
        double d1 = get_distance_between(c1, experiment_storage[i]) ;
        double d2 = get_distance_between(c2, experiment_storage[i]) ;
        double d3 = get_distance_between(c2, experiment_storage[i]) ;
        double d = d1 + d2 + d3;
        if (d > dist){
            farthest_i = i;
            dist = d;
        }
    }
    Centroid c4(3, experiment_storage[farthest_i].get_param1(), experiment_storage[farthest_i].get_param_2());
    return {c1,c2,c3,c4};
}
int get_closest_centoid_n(Experiment &e, std::vector<Centroid> &c_storage){
    double min_distance = 9999999;
    int closest_centoid_n = -1;
    for (int i = 0; i < 4; i++){
        if (distance(c_storage[i].get_param1(),c_storage[i].get_param_2(),e.get_param1(),e.get_param_2()) < min_distance){
            closest_centoid_n = i;
            min_distance = distance(c_storage[i].get_param1(),c_storage[i].get_param_2(),e.get_param1(),e.get_param_2());
        }
    }
    return closest_centoid_n;
}
double calculateMSE(std::vector<std::vector<Experiment>>& clusters) {
    double totalMSE = 0;
    double sum_res = 0;
    for (const auto& cluster : clusters){
        int tmp = static_cast<unsigned int>(cluster.size()) - 15;
        sum_res += pow(tmp,2);
    }
    totalMSE = sqrt(sum_res) / 4;
    return  totalMSE;
}
bool changed(std::vector<Centroid>& storage1, std::vector<Centroid>& storage2){
    double Epsilon = 1e-3;
    if (storage1.empty() || storage2.empty()) {return true;}
    for (int i = 0; i < 4; i++){
        if (get_distance_between_c(storage1[i], storage2[i]) > Epsilon){
            return true;
        }
    }
    return false;
}
std::pair<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>, std::vector<std::vector<Centroid>>> attempt_at_clusterisation(int n1, int n2){
    std::vector<std::vector<Experiment>> clusterisation;
    std::vector<Centroid> centroid_storage;
    std::vector<std::vector<Centroid>> cent_hist = {{}, {}, {}, {}};
    std::vector<Centroid> prev_centroid_storage;
    std::vector<Experiment> experiment_storage;
    double MSE = 0;
    fill_experiment_storage(experiment_storage, n1,n2);
    centroid_storage = generate_first_centroids(experiment_storage);
    for (int i = 0; i < 4; i++){
        cent_hist[i].push_back(centroid_storage[i]);
    }
    while (changed(prev_centroid_storage, centroid_storage)){
        prev_centroid_storage = centroid_storage;
        clusterisation = { {}, {}, {}, {} };
        for (Experiment &e : experiment_storage){
            clusterisation[get_closest_centoid_n(e,centroid_storage)].push_back(e);
        }
        int j = 0;
        centroid_storage.clear();
        for (auto cluster: clusterisation){
            Centroid cur_c(j++, get_centroid(cluster, experiment_storage)[0], get_centroid(cluster, experiment_storage)[1] );
            centroid_storage.push_back(cur_c);
        }
        for (int i = 0; i < 4; i++){
            cent_hist[i].push_back(centroid_storage[i]);
        }
    }
    MSE += calculateMSE(clusterisation);
    std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>> tmp = std::make_pair(MSE,std::make_pair(clusterisation, centroid_storage));
    return std::make_pair(tmp, cent_hist);
}
std::pair< std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>>, std::vector<std::vector<std::vector<Centroid>>>> m_alg::main_alg(int iter_amt) {
    srand(static_cast<unsigned int>(time(0)));
    std::vector<std::vector<Centroid>> best_centroid_evo_history = {{}, {}, {}, {}};
    std::pair< std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>>, std::vector<std::vector<std::vector<Centroid>>>> result;
    std::vector<std::vector<int>> param_sets = {{1,2},{1,3},{1,4},{2,3},{2,4},{3,4}};
    std::vector<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>> best_clusterisation_with_MSE_storage = {};
    std::vector<std::vector<std::vector<Centroid>>> all_histories = {{}, {}, {}, {}, {}, {}};
    for (int i = 0; i < 6; i++){
        double lastMSE; double totalMSE = 0;
        int param_n_1 = param_sets[i][0] - 1;
        int param_n_2 = param_sets[i][1] - 1;
        for (int attempt = 0; attempt < iter_amt; attempt++){
            qDebug() << "Param set" << i + 1<< " Attempt " << attempt + 1 ;
            if(attempt == 0)
            {
                std::pair<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>, std::vector<std::vector<Centroid>>> tmp = attempt_at_clusterisation(param_n_1, param_n_2);
                best_clusterisation_with_MSE_storage.push_back(tmp.first);
                lastMSE = tmp.first.first;
                totalMSE += tmp.first.first;
                best_centroid_evo_history = tmp.second;
            } else
            {
                std::pair<std::pair<double, std::pair< std::vector<std::vector<Experiment>>, std::vector<Centroid>>>, std::vector<std::vector<Centroid>>> tmp = attempt_at_clusterisation(param_n_1, param_n_2);
                if (tmp.first.first < lastMSE){
                    best_clusterisation_with_MSE_storage[i] = tmp.first;
                    best_centroid_evo_history = tmp.second;
                }
                totalMSE += tmp.first.first;
                lastMSE = tmp.first.first;
            }
        }

        best_clusterisation_with_MSE_storage[i].first = totalMSE / iter_amt;
        all_histories[i] = best_centroid_evo_history;
    }
    result = std::make_pair(best_clusterisation_with_MSE_storage, all_histories);
    return result;
}
