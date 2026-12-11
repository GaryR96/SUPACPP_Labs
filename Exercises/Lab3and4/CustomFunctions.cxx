#include <iostream>
#include <string>
#include <vector>
#include "FiniteFunctions.h"
#include "CustomFunctions.h"
#include <random>
#include <filesystem> //To check extensions in a nice way
#include <math.h>
#include <fstream>
#include <sstream>
#include <utility>
#include <iterator>
#include <cmath>
#include "gnuplot-iostream.h" //Needed to produce plots (not part of the course) 

//Empty constructor
CustomFunctions::CustomFunctions(){
  m_RMin = -5.0;
  m_RMax = 5.0;
  this->checkPath("DefaultFunction");
  m_Integral = NULL;
  m_Function = "Normal"; // Default function name
  m_Data = Random_Number_Vector(10000);
}

//initialised constructor
CustomFunctions::CustomFunctions(double range_min, double range_max, std::string outfile, std::string Function, std::vector<double> data){
  m_RMin = range_min;
  m_RMax = range_max;
  m_Integral = NULL;
  this->checkPath(outfile); //Use provided string to name output files
  this->m_Function = Function;
  this->m_Data = data;
}

//Plots are called in the destructor
//SUPACPP note: They syntax of the plotting code is not part of the course
CustomFunctions::~CustomFunctions(){
  Gnuplot gp; //Set up gnuplot object
  this->generatePlot(gp); //Generate the plot and save it to a png using "outfile" for naming 
}


// printing function information
void CustomFunctions::printInfo(){
    std::cout << " " << std::endl;
    std::cout << "##################### Information #####################" << std::endl;
    std::cout << "Distribution: " << m_Function << std::endl;
    std::cout << "Mean: " << this->cached_mean << std::endl;

    if (m_Function == "Normal" || m_Function == "Crystal_Ball") {
        std::cout << "Standard Deviation: " << this->cached_stddev << std::endl;
    }
    else if (m_Function == "Cauchy_Lorentz") {
        std::cout << "Half-Width at Half-Maximum (HWHM) Approximation: " << this->cached_HWHW << std::endl;
    }

    std::cout << "Min Range of the plot: " << m_RMin << std::endl;
    std::cout << "Max Range of the plot: " << m_RMax << std::endl;
    std::cout << "Integral: " << m_Integral << ", calculated using " << m_IntDiv << " divisions" << std::endl;
    std::cout << "######################################################" << std::endl;
    std::cout << " " << std::endl;

}


void CustomFunctions::setFunction(std::string Function) {m_Function = Function;}; // Setter for the function type
void CustomFunctions::setData(std::vector<double> data) {m_Data = data;}; // Setter for the data

std::string CustomFunctions::Function() {return m_Function;};// Getter for the function type
std::vector<double> CustomFunctions::Data() {return m_Data;};// Getter for the data



///////////////////////////////////////////////Maths Functions//////////////////////////////////////////////////////////

// Calculate mean of a vector of doubles
double CustomFunctions::mean(std::vector<double> data) { 
    double sum = 0.0;
    for (double value : data) {
        sum += value;
    }

    double mean = sum / data.size();  
    
    return mean;

}

// Calculate standard deviation of a vector of doubles
double CustomFunctions::std(std::vector<double> data) {
    double m = this->mean(data);
    double sum = 0.0;
    for (double value : data) {
        sum += (value - m) * (value - m);
    }

    return sqrt(sum / data.size());
}

// Calculate half-width at half-maximum of a vector of doubles but I couldn't get it to work so I just went with an approximation
double CustomFunctions::hwhm(std::vector<double> x, std::vector<double> y) {
        // 1. Find the peak (max) and baseline (min)
    auto max_it = std::max_element(y.begin(), y.end());
    size_t peak_idx = std::distance(y.begin(), max_it);
    double y_max = *max_it;
    double y_min = *std::min_element(y.begin(), y.end());

    // 2. Calculate half-maximum level
    double half_max = y_min + ((y_max - y_min) / 2.0);

    // 3. Search left from peak for crossing point + linear interpolation
    double x_left = x.front();
    for (size_t i = peak_idx; i > 0; --i) {
        if (y[i - 1] <= half_max && y[i] >= half_max) {
            double t = (half_max - y[i - 1]) / (y[i] - y[i - 1]);
            x_left = x[i - 1] + t * (x[i] - x[i - 1]);
            break;
        }
    }

    // 4. Search right from peak for crossing point + linear interpolation
    double x_right = x.back();
    for (size_t i = peak_idx; i < y.size() - 1; ++i) {
        if (y[i] >= half_max && y[i + 1] <= half_max) {
            double t = (half_max - y[i + 1]) / (y[i] - y[i + 1]);
            x_right = x[i + 1] - t * (x[i + 1] - x[i]);
            break;
        }
    }

    // 5. HWHM is half of FWHM (x_right - x_left)
    return (x_right - x_left) / 2.0;
}

// Generate a linearly spaced vector of doubles
std::vector<double> CustomFunctions::linspace(double start, double end, int N) {
    std::vector<double> vec(N);
    
    if (N == 0) return vec;
    if (N == 1) {
        vec[0] = start;
        return vec;
    }

    double step = (end - start) / (N - 1);
    for (int i = 0; i < N; ++i) {
        vec[i] = start + i * step;
    }
    
    // Ensure the last element is exact to avoid floating-point drift
    vec[N - 1] = end; 
    return vec;
};
/////////////////////////////////////////////////////////////////////////////////////////////////////////


// reading a text file and returning a vector of doubles
std::vector<double> CustomFunctions::reading_file(std::string inputfile){
    std::vector<double> data;
    std::ifstream data_file(inputfile); // This reads the defined text file
    std::string x;
    while (std::getline(data_file, x)){   
        double X = std::stod(x);
        data.emplace_back(X);  
    }
    return data;
}

//Calling the function based on the name of the function provided in the constructor
double CustomFunctions::callFunction(double x){
    
    if (this->m_Function == "Normal") {
        return this->Normal(x);
    } else if (this->m_Function == "Cauchy_Lorentz") {
        return this->Cauchy_Lorentz(x);
    } else if (this->m_Function == "Crystal_Ball") {
        return this->Crystal_Ball(x);
    } else {
        std::cerr << "Error: Unknown function name '" << this->m_Function << "'." << std::endl;
        return 0.0; 
    }

};



///////////////////////////////////////////////Distribution Functions//////////////////////////////////////////////////////////

//Normal distribution function
double CustomFunctions::Normal(double x) {

    // Check if the mean and stddev have already been calculated
    if (!this->Normal_calculated) { 
        this->cached_mean  = this->mean(this->m_Data);
        this->cached_stddev = this->std(this->m_Data);
        this->Normal_calculated = true;
    }

    // Since the normal distribution is already normalized, we multiply by the normization factor (integral) to ensure the area under the curve is correct
    double normal = ( ( 1/((cached_stddev) * sqrt(2*M_PI)) ) * exp((- 0.5) * pow( ((x-(cached_mean))/(cached_stddev)),2) ) ) * this->m_Integral; 

    return normal;
}

double CustomFunctions::Cauchy_Lorentz(double x){
    
    // Check if the mean and stddev have already been calculated
    if (!this->Cauchy_Lorentz_calculated) {
        this->cached_mean  = this->mean(this->m_Data);
        this->cached_stddev = this->std(this->m_Data);
        int N = this->m_Data.size();
        this->Cauchy_Lorentz_calculated = true;
    }

    this->cached_HWHW = 0.8; // Approximate HWHM for Cauchy-Lorentz distribution

    // Since the Cauchy-Lorentz distribution is already normalized, we multiply by the normization factor (integral) to ensure the area under the curve is correct
    double cauchy_lorentz = (1/(M_PI * this->cached_HWHW * (1 + pow( ((x - cached_mean) / this->cached_HWHW),2)))) * this->m_Integral;

    return cauchy_lorentz;
}



double CustomFunctions::Crystal_Ball(double x){

    // Check if the mean and stddev have already been calculated    
    if (!this->Crystal_Ball_calculated) {
        this->cached_mean  = this->mean(this->m_Data);
        this->cached_stddev = this->std(this->m_Data);
        this->Crystal_Ball_calculated = true;
    }

    // Constants for the Crystal Ball function
    double alpha = 2.5; // Tail parameter
    double n = 2.0;     // Power parameter

    double A = pow(n / fabs(alpha), n) * exp(-0.5 * pow(fabs(alpha), 2));
    double B = (n / fabs(alpha)) - fabs(alpha);
    double C = (n / fabs(alpha)) * (1/(n-1)) * exp(-0.5 * pow(fabs(alpha), 2));
    double D= sqrt(M_PI/2) * (1 + std::erf(fabs(alpha)/sqrt(2)));
    double N = 1 / (cached_stddev * (C + D)); // Normalization factor
    double z = (x - cached_mean) / cached_stddev;

    // Since the Crystal Ball distribution is already normalized, we multiply by the normization factor (integral) to ensure the area under the curve is correct
    if (z > (-alpha)) {
        return N * exp(-0.5 * pow(z, 2)) * this->m_Integral;
    } else {
        return A * pow(B - z, (-n)) * this->m_Integral;
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////Random Number Functions//////////////////////////////////////////////////////////
// Generate a random number based on the Metropolis algorithm
double CustomFunctions::Random_Number() {

    std::random_device r;
    
    // Choose a random mean between 1 and 6
    std::default_random_engine e1(r());
    std::uniform_real_distribution<double> uniform_dist(-4.5, 0.5);
    double mean = uniform_dist(e1);

    
    // Generate a normal distribution around that mean
    std::seed_seq seed2{r(), r(), r(), r(), r(), r(), r(), r()};
    std::mt19937 e2(seed2);
    std::normal_distribution<> normal_dist(mean, 2.25);
    double random_value = normal_dist(e2);

    // Calculates f(x)/f(y) where x is the mean and y is the random value generated from the normal distribution
    double fxfy = callFunction(mean)/callFunction(random_value);

    double A = std::min(fxfy, 1.0);

    std::uniform_real_distribution<double> uniform_dist2(0, 1);   

    double T = uniform_dist2(e1);

    if (T > A){
        return random_value; // Y is accepted
    } else { 
        return mean; // X is accepted
    }

}

// Generate a vector of random numbers based on the Random_Number function
std::vector<double> CustomFunctions::Random_Number_Vector(double X){
    std::vector<double> random_numbers;
    for (int i = 0; i < X; ++i) {
        random_numbers.emplace_back(Random_Number());
    }
    return random_numbers;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////