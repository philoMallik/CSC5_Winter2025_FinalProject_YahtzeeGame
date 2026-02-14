/*
Author : Philopatair Mallik
Date   : 1/30/2026 
purpose: C++ Template 
*/

//system libraries
#include <iostream>   //Input/Output library
#include <cstdlib>    //Random Number Library 
#include <ctime>      //Time Library
#include <iomanip>    //Format Library
#include <fstream>
using namespace std;

//User libraries

//Global Constants - Physics/Chemistry/Conversons/Array Dimensions

//Function Prototype

//Execution begins here
int main(int argv, char **argc)
{
    //Set the Random Number seed
    srand(static_cast<unsigned int>(time(0)));

    //Declare Variables
    ofstream outputFile2;
    string hsPlyr1,hsPlyr2,hsPlyr3,hsPlyr4,hsPlyr5;
    int hsScr1,hsScr2,hsScr3,hsScr4,hsScr5;
    //Initialize Variables
    hsPlyr1="Player1";
    hsPlyr2="Player2";
    hsPlyr3="Player3";
    hsPlyr4="Player4";
    hsPlyr5="Player5";
    hsScr1=hsScr2=hsScr3=hsScr4=hsScr5=0;
    //Mapping Process -> Inputs to Outputs

    //Display Inputs/Outputs
    outputFile2.open("highscore.dat");
    outputFile2<<left<<setw(12)<<hsPlyr1<<setw(12)<<hsScr1<<endl;
    outputFile2<<left<<setw(12)<<hsPlyr2<<setw(12)<<hsScr2<<endl;
    outputFile2<<left<<setw(12)<<hsPlyr3<<setw(12)<<hsScr3<<endl;
    outputFile2<<left<<setw(12)<<hsPlyr4<<setw(12)<<hsScr4<<endl;
    outputFile2<<left<<setw(12)<<hsPlyr5<<setw(12)<<hsScr5<<endl;
    //Exit the program
    return 0;
};