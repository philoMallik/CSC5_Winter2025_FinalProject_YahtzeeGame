/*
Author : Philopatair Mallik
Date   : 2/13/2026 
purpose: Project2_Yahtzee_V0.cpp
         * changed excess varibles into arrays
         * moved the checking category and calculating score from main o a prototype function
*/

//system libraries
#include <iostream>   //Input/Output library
#include <cstdlib>    //Random Number Library 
#include <ctime>      //Time Library
#include <iomanip>    //Format Library
#include <fstream>    //File Library
using namespace std;

//User libraries

//Global Constants - Physics/Chemistry/Conversons/Array Dimensions

//Function Prototype
bool checkCat(int,int,int [][20],int []);
//Execution begins here
int main(int argv, char **argc){
    //Set the Random Number seed
    srand(static_cast<unsigned int>(time(0)));
    
    //Declare Variables
    const int nOfRounds=13,nOfrerolls=3;   //Rules variables maybe able to change for easier mode implementation
    int choice;
    int nOfPlyrs;        //Vaible to store number of player playing this game
    int wnrScr;
    int roll[4];         //Varible to store the rolls of the dice
    int rerollcount;     //Varible to store how many dice player want to reroll every reroll in each round
    int count;           //Varible count can be reused 
    int catNum;          //Varible to store category number for input
    int strSize;
    int sumOfRolls;      //Adding all rolls together. Make it easier for other calculation.
    int plyrsCat[4][20]; //Varibles to store the score in each category for each player
    char dice[4];        //Number doesn't reflect the order of dice just to know which dice to 
    string plyrNms[4];   //Variable to store player names
    string wnrNme,rules;
    string hsPlyr[5];
    int hsScr[5];
    bool inputVal;                             //Input validation
    ifstream inputFile,inputFile2;
    ofstream outputFile2,outputFile;

    //Initialize Variables
    for(int i=0;i<4;i++){
        for(int j=0;j<13;j++){     //preinitialize to -1 to know which category was used
                plyrsCat[i][j]=-1;
        }
        for(int j=13;j<20;j++){    //Preinitialize to zero so score can be add to some of them
                plyrsCat[i][j]=0;   
        }
    }
    inputVal=true;

    //starting the game
    cout <<left; 
    cout <<"Hello, Welcome to Yahtzee."<<endl;
    do{                                                                     //do/wwhile loop to keep repeating menu untill player started the game
        cout <<"Press 1 for rules."<<endl;
        cout <<"Press 2 for highscore."<<endl;
        cout <<"Press any other number for starting new game"<<endl;
        cin >>choice;
        if(choice==1){
            inputFile.open("Rules.dat");                   //reading the rules from a file
            while(getline(inputFile,rules)){
                cout<<rules<<endl;
            }
            inputFile.close();     //closing the file
            cout<<endl;
        }
        else if(choice==2){

        }
    }while(choice==1||choice==2);
    do{                                                                              //loop to ask how many player playing and repeat if invalid number is input
        cout <<"How many players will be playing. (number between 2 and 4.)";  
        cin >>nOfPlyrs;
        if(nOfPlyrs<2||nOfPlyrs>4) cout <<"Invalid number of players"<<endl;
    }while(nOfPlyrs<2||nOfPlyrs>4);
    for(int i=0;i<nOfPlyrs;i++){
        cout <<"Input name of player no."<<i+1<<". (Max 10 characters)"<<endl;//getting the name of the players for the score sheet
        cin >>plyrNms[i];
    }

    //Mapping Process -> Inputs to Outputs
    for(int i=0; i<nOfRounds;i++){                       //starting a loop that repeat for 13 rounds
        cout <<"Round number "<<i<<"."<<endl;
        for(int j=0; j<nOfPlyrs; j++){                  //starting a loop that repeat for each player
            cout <<"It's "<<plyrNms[j+1]<<"'s turn."<<endl
                    <<"Here is your score so far."<<endl;        //displaying the score first for players to keep in mind when choosing their rolls
            //category choosing and validation. checking if dice rolls are legible for this category and calculating score
            do{
                inputVal=true;
                cout <<"Input the category number you want to use:"<<endl;
                cin >>catNum;
                cin.ignore();
                inputVal=(j,catNum,plyrsCat,roll);
                if(!inputVal) cout <<"Invalid input (input number between 1 to 13 and not used before)"<<endl;
            }while(!inputVal);
        }
}
    //calculating total scores and bonus
    for(int i=0;i<nOfPlyrs;i++){
        plyrsCat[i][13]=plyrsCat[i][0]+plyrsCat[i][1]+plyrsCat[i][2]+plyrsCat[i][3]+plyrsCat[i][4]+plyrsCat[i][5];
        plyrsCat[i][14]=plyrsCat[i][13]>63?35:0;
        plyrsCat[i][15]=plyrsCat[i][13]+plyrsCat[0][14];
        plyrsCat[i][18]=plyrsCat[i][6]+plyrsCat[i][7]+plyrsCat[i][8]+plyrsCat[i][9]+plyrsCat[i][10]+plyrsCat[i][11]+plyrsCat[i][12]+plyrsCat[i][16];
        plyrsCat[i][19]=plyrsCat[i][15]+plyrsCat[i][18];
    }
    return 0;
};
bool checkCat(int plyrNum,int catNum,int plyrsCat[][20],int roll[]){
        if(plyrsCat[plyrNum][catNum]>=0) return false;
        int noOfVal[6];      //Varibles to count how many of each value in the dice rolls. Make it easier for other calculation
        int sumOfRolls=0;
        catNum--;
        for(int i=0; i<6; i++){   //for loop to count all aces,twos,threes,fours,fives and sixes in the dice rolls. easier for later calculation.
                noOfVal[i]=0;
                sumOfRolls+=roll[i];
                for (int j=0;j<6;j++){
                        if (roll[j]==i+1) noOfVal[i]++;
                }
            }
        if (catNum<6){  //input validation same category can't be used twice
            plyrsCat[plyrNum][catNum]=noOfVal[catNum];     //using the count of Aces that were done earlier to add all of them
        }
        switch(catNum){//switch for which category
                case  6://3 of a kind
                        for(int i=0;i<6;i++){//for 3 of a kind the count of any number in the dice roll must be more than 2 for scoring 
                                if(noOfVal[i]>2) plyrsCat[plyrNum][catNum]=sumOfRolls;
                                else plyrsCat[plyrNum][catNum]=0;
                        }
                        break;
                case  7://4 of a kind
                        for(int i=0;i<6;i++){//for 4 of a kind the count of any number in the dice roll must be more than 3 for scoring 
                                if(noOfVal[i]>3) plyrsCat[plyrNum][catNum]=sumOfRolls;
                        }
                        if(plyrsCat[plyrNum][catNum]=-1)plyrsCat[plyrNum][catNum]=0;
                        break;
                case  8://full house - 2 and 3 of a kind
                        for(int i=0;i<6;i++){
                                if (noOfVal[i]==2){
                                        for(int j=0;j<6;j++){
                                                if (noOfVal[j]==3) plyrsCat[plyrNum][catNum]=25;
                                        }
                                }
                        }
                        if(plyrsCat[plyrNum][catNum]=-1)plyrsCat[plyrNum][catNum]=0;
                        break;
                case 9://small straight - sequence 4      //for this category there is only three possible sequence available
                        if     (noOfVal[0]>0&&noOfVal[1]>0&&noOfVal[2]>0&&noOfVal[3]>0)//sequence 1,2,3,4
                                plyrsCat[plyrNum][catNum]=30;
                        else if(noOfVal[1]>0&&noOfVal[2]>0&&noOfVal[3]>0&&noOfVal[4]>0)//sequence 2,3,4,5
                                plyrsCat[plyrNum][catNum]=30;
                        else if(noOfVal[2]>0&&noOfVal[3]>0&&noOfVal[4]>0&&noOfVal[5]>0)//sequence 3,4,5,6
                                plyrsCat[plyrNum][catNum]=30;
                        else plyrsCat[plyrNum][catNum]=0;
                        break;
                case 10://large straight - sequence 5    //for this category there is only 2 possible sequence to check for
                        if     (noOfVal[0]==0&&noOfVal[1]==noOfVal[2]==noOfVal[3]==noOfVal[4]==noOfVal[5]==1){
                                plyrsCat[plyrNum][catNum]=40;
                        }
                        else if(noOfVal[5]==0&&noOfVal[0]==noOfVal[1]==noOfVal[2]==noOfVal[3]==noOfVal[4]==1){
                                plyrsCat[plyrNum][catNum]=40;
                        }
                        else    plyrsCat[plyrNum][catNum]=0;
                        break;
                case 11://yahtzee - 5 of a kind    //for this category all rolls must be equal
                        for(int i=0;i<<6;i++){
                                if(noOfVal[i]==5)plyrsCat[plyrNum][catNum]=50;
                        }
                        if(plyrsCat[plyrNum][catNum]=-1)plyrsCat[plyrNum][catNum]=0;
                        break;
                case 12://chance      //for chance i just add all rolls (using sumof rolls that is calculated earlier)
                        plyrsCat[plyrNum][catNum]=sumOfRolls;
                        break;
                default: return false;
        }
        return true;
}