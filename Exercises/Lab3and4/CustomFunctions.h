#include <string>
#include <vector>
#include "gnuplot-iostream.h"
#include "FiniteFunctions.h"


#pragma once //Replacement for IFNDEF


class CustomFunctions : public FiniteFunction{

public:
    CustomFunctions(); //Empty constructor
    CustomFunctions(double range_min, double range_max, std::string outfile, std::string Function, std::vector<double> data); //Variable constructor
    ~CustomFunctions(); //Destructor
    void printInfo();
    void setFunction(std::string Function);
    void setData(std::vector<double> data);
    std::vector<double> Data();
    std::string Function();
    double mean(std::vector<double> data);
    double std(std::vector<double> data);
    double hwhm(std::vector<double> x, std::vector<double> y);
    std::vector<double> linspace(double start, double end, int N);
    double callFunction(double x); 
    double Normal(double x);
    double Crystal_Ball(double x);
    double Cauchy_Lorentz(double x);
    std::vector<double> reading_file(std::string inputfile);
    double Random_Number();
    std::vector<double> Random_Number_Vector(double X);
private:
    double cached_mean  ;
    double cached_stddev ;
    double cached_HWHW ;
    bool Normal_calculated = false;
    bool Cauchy_Lorentz_calculated = false;
    bool Crystal_Ball_calculated = false;
    std::string m_Function ; 
    std::vector<double> m_Data;


};
