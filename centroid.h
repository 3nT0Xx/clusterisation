#ifndef CENTROID_H
#define CENTROID_H

class Centroid
{
private:
    int cluster_n;
    double param_1;
    double param_2;
public:
    void set_cluster_number(int cluster_n);
    void set_param1(double param);
    void set_param2(double param);

    int get_cluster_number();
    double get_param1();
    double get_param_2();

    Centroid(int cluster_n, double param_1, double param_2);
    ~Centroid();
};

#endif // CENTROID_H
