#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
#include <utility>
#include <iterator>

std::vector<float> vector_mag(std::vector<std::pair<float, float>> Data);

std::vector<std::pair<float, float>> reading_file(std::string inputfile);

void printing_file(std::vector<std::pair<float, float>> Data);

std::string least_square(std::vector<std::pair<float, float>> Data);

std::vector<float> Expected_Yvalue(std::vector<std::pair<float, float>> Data,float m , float c);

void print(float x);

void print(int x);

void print(std::string x);

float power(float X, float Y);

void VectorXpowerofY(std::vector<std::pair<float, float>> Data, int index);

