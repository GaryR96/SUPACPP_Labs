#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
#include "CustomFunctions.h"

int main()
{
    std::vector<std::pair<float, float>> Data=reading_file("input2D_float.txt"); // This reads data from text file

    // Setting up variable to control the while loop
    bool Loop_Condition  = true;
    
    while (Loop_Condition){

        // printing the option the user can choose from 
        print("");
        print("");
        print("What do you want to find from the Data:");
        print("1. Print N rows of the Data");
        print("2. Print the magnitude of the Data");
        print("3. Print a fit for a straight line on the Data");
        print("4. Print X^Y for each Data point");
        print("5. Exit");
        print("To Select what you want please enter the number for the function");

        int FunctionNum;
        std::cin >> FunctionNum; // This takes the input from the user to select the function they want to use

        // This switch statement will call the function that the user has selected
        switch (FunctionNum) {
            case 1:
                printing_file(Data);
                continue;
            case 2:
                vector_mag(Data);
                continue;
            case 3:
                least_square(Data);
                continue;
            case 4:
                VectorXpowerofY(Data, 0);
                continue;
            case 5:
                Loop_Condition=false; // This ends the script 
                break;
            default:
                print("Please enter 1, 2, 3, 4 or 5"); // This catches users that have entered a number that is not 1, 2, 3, 4 or 5
                continue;
        }
    }
}

