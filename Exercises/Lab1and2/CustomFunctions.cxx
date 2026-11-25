#include <iostream>
#include <math.h>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
#include <utility>
#include <iterator>
#include "CustomFunctions.h"

//////////////////////////////////////////////////////////// Print Functions ////////////////////////////////////////////////////////////

void print(int x){
    printf("%i \n",x); // Print an integer
}

void print(float x){
    printf("%f \n",x); // Print a float
}

void print(std::string x){
    printf("%s \n",x.c_str()); // Prints a string by converting the string into a character using the c_str() function
}

//////////////////////////////////////////////////////////// Magnitude Function ////////////////////////////////////////////////////////////

std::vector<float> vector_mag(std::vector<std::pair<float, float>> Data)
{
    // Setting up vector
    std::vector<float> Mag;

    std::ofstream File("Magnitude.txt"); // This creates and opens a text file

    for (float i = 0; i <Data.size(); ++i) {
        float magval = sqrt(pow(Data[i].first,2)+pow(Data[i].second,2)); // Calculate the magnitude of the vector
        Mag.emplace_back(magval); // Adds the magnitude to the vector 
    } 
    for (float i = 0; i <Mag.size(); ++i) {
        // Print the magnitude of the data points 
        std::cout << "The Magnitude of (" << Data[i].first<< "," << Data[i].second<< ")" << " is " << Mag[i] << std::endl; 
        // Saves the magnitude of the data points to the text file
        File <<  "The Magnitude of (" << Data[i].first<< "," << Data[i].second<< ")" << " is " << Mag[i] << std::endl ;
    } 

    File.close(); // This closes the file 
    return Mag;
}

//////////////////////////////////////////////////////////// Finding an Expected Y Value For a Straight Line Equation Function ////////////////////////////////////////////////////////////

std::vector<float> Expected_Yvalue(std::vector<std::pair<float, float>> Data,float m , float c)
{

    // Setting up vector
    std::vector<float> Expected_value;
    
    float x = 0 ;

    for (int i = 0; i <Data.size(); ++i) {
        x= m*Data[i].first + c ; // Calculate the expected y value for the straight line equation
        Expected_value.emplace_back(x); // Adds the expected y value to the vector
    }

    return Expected_value;

}

//////////////////////////////////////////////////////////// Straight Line Equation and Least Square Function ////////////////////////////////////////////////////////////

std::string least_square(std::vector<std::pair<float, float>> Data)
{
    // Setting up variables 
    float Xsum = 0 ;
    float Ysum = 0 ;
    float XYsum = 0 ;
    float X2sum = 0 ;

    for (float i = 0; i <Data.size(); ++i) { // This loop calculates the sum of x, y, xy and x^2 for the data points
        Xsum += Data[i].first;
        Ysum += Data[i].second;
        XYsum += (Data[i].first * Data[i].second);
        X2sum += pow(Data[i].first,2);
    } 


    // Simplifed version of the equation to calculate the slope (m) and y-intercept (c) of the best fit line using 
    // the least squares method

    float m = ( (Data.size() * XYsum) - (Xsum * Ysum) ) / ( (Data.size() * X2sum) - pow(Xsum,2) );
    
    float c = ( Ysum - (m * Xsum) ) / ( Data.size() );
   

    // This creates a string of the straight line equation using the calculated slope (m) and y-intercept (c)
    std::string straight_line_eq = "The Straight Line Equation for our Data is Y = " + std::to_string(m) + "*X +" + std::to_string(c);

    print("");
    print(straight_line_eq); // This prints the straight line equation

    float chi_squared=0;

    std::vector<std::pair<float, float>> Error =reading_file("error2D_float.txt"); // Reading the error data from the text file

    std::vector<float> Expected_Y=Expected_Yvalue(Data,m,c); // Finding the expected Y value 

    std::vector<float> Expected_Yerror=Expected_Yvalue(Error,m,0); // Finding the expected Y error 



    for (float i = 0; i <Data.size(); ++i) { // This loop calculates the chi squared value for the straight line equation 
        chi_squared += (pow((Data[i].second - Expected_Y[i]),2))/((pow(Expected_Yerror[i],2)+pow(Error[i].second,2)));
    } 


    float NDOF = Data.size()-2; // This calculates the number of degrees of freedom for the chi squared value

    print("");
    // This prints the chi squared value and the chi squared value divided by the number of degrees of freedom
    std::cout << "The chi squared for the above Straight Line Equation is "<< chi_squared << " and chi squared/NDOF is " << chi_squared/NDOF << std::endl;

    std::ofstream File("Straight Line Equation.txt"); // This creates and opens a text file

    File << straight_line_eq<< std::endl; // This adds the straight line equation to the text file

    // This adds the chi squared value and the chi squared value divided by the number of degrees of freedom to the same text file
    File << "The chi squared for the above Straight Line Equation is "<< chi_squared << " and chi squared/NDOF is " << chi_squared/NDOF << std::endl;
   
    File.close(); // This closes the file 
   
   
    return straight_line_eq;
}

//////////////////////////////////////////////////////////// Reading Text Files Function ////////////////////////////////////////////////////////////

std::vector<std::pair<float, float>> reading_file(std::string inputfile)
{
    std::ifstream data_file(inputfile); // THis reads the defined text file


    // Setting up variables 
    std::vector<std::pair<float, float>> Data;
    std::string X;
    std::string Y;

    float loops=1; 
    while (std::getline(data_file,X,',') && std::getline(data_file,Y)){   
        // This loops each row and reads both data points 
        // and save them separately into the X and Y variables  

        if (X=="x"||Y=="y"){ // This Skips the first row of the text file as its just the headers 

            continue;
        }
        else{
            //This converts the string values of X and Y into float values
            float X_Data = std::stof(X); 
            float Y_Data = std::stof(Y);
            //This saves the data point to the 2D vector array 
            Data.emplace_back(X_Data ,Y_Data);
            
        }
    
    }



    return Data;

}

//////////////////////////////////////////////////////////// Printing 2D Vector Arrays Function ////////////////////////////////////////////////////////////

void printing_file(std::vector<std::pair<float, float>> Data) 
{
    int N;
    print("");
    print("Please enter the number of rows you want printed: "); // This asks the user to enter the number of rows they want printed
    std::cin >> N;

    int NumLoops;

    if (N<=0){ // this chekceks that the user has entered a positive integer  
        print("");
        print("Make sure that number you have entered is a positive integer");
        print("Here are the first of the 5 rows");
        NumLoops=5;
    }else if (N>Data.size()){ // This checks that the user has not entered a number larger than the size of the data array
        print("");
        print("The number of rows you wanted printed was larger that the array of data");
        print("Here are the first of the 5 rows");
        NumLoops=5;
    }else{ // Once it passed boths of the previous checks it can finally print the desired rows of data 
        NumLoops = N;
    }


    for (float i = 0; i < NumLoops; ++i) { // This loop prints each row of the data for the number of rows the user wanted 
        std::cout << "Row " << i + 1 << ": " << Data[i].first << ", " << Data[i].second << std::endl;
    } 
}

//////////////////////////////////////////////////////////// X^Y for a 2D Vector Array Function ////////////////////////////////////////////////////////////

float power(float X, float Y) { // This function calculates X^Y using recursion
    if (Y == 0) {
        return 1; // This stops the recursion when Y is 0
    }
    return X * power(X, Y - 1); // This times X by its self and then calls the function again with Y-1 until Y is 0
}


void VectorXpowerofY(std::vector<std::pair<float, float>> Data, int index) {

    if (index >= Data.size()) {
        return; // This ends the recursion when the index is larger than the size of the data array
    }

    // Setting up variables 
    float x = Data[index].first;
    float roundedY = (round(Data[index].second)); // This rounds Y to the nearest whole number 
    float result = power(x, roundedY); // This calculates X^Y using recursion


    //This prints the result of X^Y for each data point and saves it to a text file
    std::cout << "(" << x << ", " << Data[index].second << ") -> " << x << "^" << roundedY << " = " << result << std::endl;


    std::ofstream File("X^Y.txt"); // This creates and opens a text file

    File << "(" << x << ", " << Data[index].second << ") -> " << x << "^" << roundedY << " = " << result<< std::endl;
   
    File.close(); // This closes the file 

    VectorXpowerofY(Data, index + 1); // This calls the function until the index is larger than the size of the data array
}