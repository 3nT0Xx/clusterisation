#include "Centroid.h"

void Centroid::set_cluster_number(int n) { this->cluster_n = n; }
void Centroid::set_param1(double p) { this->param_1 = p; }
void Centroid::set_param2(double p) { this->param_2 = p; }

int Centroid::get_cluster_number() { return this->cluster_n; }
double Centroid::get_param1() { return this->param_1; }
double Centroid::get_param_2() { return this->param_2; }

Centroid::Centroid(int n, double p1, double p2) { this->cluster_n = n; this->param_1 = p1; this->param_2 = p2; }
Centroid::~Centroid() {};
