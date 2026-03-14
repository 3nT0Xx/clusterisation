#include "Experiment.h"
#include <string>

void Experiment::set_exp_number(std::string n) { this->exp_number = n; }
void Experiment::set_param1(int p) { this->param_1 = p; }
void Experiment::set_param2(int p) { this->param_2 = p; }

std::string Experiment::get_exp_number() { return this->exp_number; }
int Experiment::get_param1() { return this->param_1; }
int Experiment::get_param_2() { return this->param_2; }

Experiment::Experiment(std::string n, int p1, int p2) { this->exp_number = n; this->param_1 = p1; this->param_2 = p2; }
Experiment::~Experiment() {};
