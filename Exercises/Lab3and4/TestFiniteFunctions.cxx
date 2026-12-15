#include <iostream>
#include <string>
#include <vector>
#include "FiniteFunctions.h"
#include "CustomFunctions.h"
#include <filesystem> //To check extensions in a nice way
#include <math.h>
#include <fstream>
#include <sstream>
#include <utility>
#include <iterator>
#include "gnuplot-iostream.h" //Needed to produce plots (not part of the course) 


int main(){

    CustomFunctions plot;
    std::vector<double> Data = plot.reading_file("MysteryData20000.txt"); // reading a text file and returning a vector of doubles

    ///////////////////////////////////////////////Normal Distribution//////////////////////////////////////////////////////////
    CustomFunctions Normal(-4.5, 0.5, "Normal Distribution", "Normal", Data); // Creating an instance of CustomFunctions for the Normal distribution
    Normal.plotFunction(); // Plotting the Normal distribution function
    Normal.plotData(Data, 100, true); // Plotting the data points as a histogram with 100 bins
    std::vector<double> Random_Normal_Data = Normal.Random_Number_Vector(10000); // Generating 10,000 random numbers based on the Normal distribution
    Normal.plotData(Random_Normal_Data, 100, false); // Plotting the randomly generated data points as a histogram with 100 bins
    Normal.printInfo(); // Printing information about the Normal distribution
    /////////////////////////////////////////////////////////////////////////////////////////////////////////

    ///////////////////////////////////////////////Cauchy-Lorentz Distribution//////////////////////////////////////////////////////////
    CustomFunctions Cauchy_Lorentz(-4.5, 0.5, "Cauchy-Lorentz Distribution", "Cauchy_Lorentz", Data); // Creating an instance of CustomFunctions for the Cauchy-Lorentz distribution
    Cauchy_Lorentz.plotFunction(); // Plotting the Cauchy-Lorentz distribution function
    Cauchy_Lorentz.plotData(Data, 100, true); // Plotting the data points as a histogram with 100 bins
    std::vector<double> Random_Cauchy_Lorentz_Data = Cauchy_Lorentz.Random_Number_Vector(10000); // Generating 10,000 random numbers based on the Cauchy-Lorentz distribution
    Cauchy_Lorentz.plotData(Random_Cauchy_Lorentz_Data, 100, false); // Plotting the randomly generated data points as a histogram with 100 bins
    Cauchy_Lorentz.printInfo(); // Printing information about the Cauchy-Lorentz distribution
    /////////////////////////////////////////////////////////////////////////////////////////////////////////


    ///////////////////////////////////////////////Crystal Ball Distribution//////////////////////////////////////////////////////////
    CustomFunctions Crystal_Ball(-4.5, 0.5, "Crystal Ball Distribution", "Crystal_Ball", Data); // Creating an instance of CustomFunctions for the Crystal Ball distribution
    Crystal_Ball.plotFunction(); // Plotting the Crystal Ball distribution function
    Crystal_Ball.plotData(Data, 100, true); // Plotting the data points as a histogram with 100 bins
    std::vector<double> Random_Crystal_Ball_Data = Crystal_Ball.Random_Number_Vector(10000); // Generating 10,000 random numbers based on the Crystal Ball distribution
    Crystal_Ball.plotData(Random_Crystal_Ball_Data, 100, false); // Plotting the randomly generated data points as a histogram with 100 bins
    Crystal_Ball.printInfo(); // Printing information about the Crystal Ball distribution
    /////////////////////////////////////////////////////////////////////////////////////////////////////////
}




// cd Exercises
// cd Lab3and4
// make
// ./TestFiniteFunctions