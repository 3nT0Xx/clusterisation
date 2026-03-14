#ifndef EXPERIMENT_H
#define EXPERIMENT_H
#include <string>

class Experiment
{
private:
    std::string exp_number;
    int param_1;
    int param_2;
public:
    void set_exp_number(std::string exp_number);
    void set_param1(int param);
    void set_param2(int param);
    std::string get_exp_number();
    int get_param1();
    int get_param_2();
    Experiment(std::string exp_nuber, int param_1, int param_2);
    ~Experiment();
};

#endif // EXPERIMENT_H
