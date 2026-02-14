/*
Author : Philopatair Mallik
Date   : 04/02/2026 
purpose: Project_1_Yahtzee_version_3
            adding comments and doigng the checklist
            removed preinitialization to some varibles that are not needed
            added calculation for winner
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

//Execution begins here
int main(int argv, char **argc){
        //Set the Random Number seed
        srand(static_cast<unsigned int>(time(0)));
        //Declare Variables
        int nOfRounds=13,nOfrerolls=3;   //Rules variables maybe able to change for easier mode implementation
        int choice;
        int nOfPlyrs;                              //Vaible to store number of player playing this game
        string plyr1,plyr2,plyr3,plyr4;            //Variable to store player names
        string wnrNme;
        int wnrScr;
        int roll1,roll2,roll3,roll4,roll5;         //Varible to store the rolls of the dice
        int rerollcount;                           //Varible to store how many dice player want to reroll every reroll in each round
        int count;                                 //Varible count can be reused 
        int catNum;                                //Varible to store category number for input
        bool inputVal;                             //Input validation
        int strSize;
        int dice1,dice2,dice3,dice4,dice5;        //Number doesn't reflect the order of dice just to know which dice to reroll
        int nOfAces,nOfTwos,nOfThres,nOfFours,nOfFives,nOfSixes; //Varibles to count how many of each value in the dice rolls. Make it easier for other calculation
        int sumOfRolls;                                          //Adding all rolls together. Make it easier for other calculation.
        int p1Aces,p1Twos,p1Threes,p1Fours,p1Fives,p1Sixes,p1Tot1,p1Bonus1,p1TotSec1,               //Varibles to store the score in each category for each player
                p13Same,p14Same,p1Full,p1Seq4,p1Seq5,p1Yahtzee,p1Chance,p1ExtYtze,p1Bonus2,p1TotSec2,
                p1FnlTot,
                p2Aces,p2Twos,p2Threes,p2Fours,p2Fives,p2Sixes,p2Tot1,p2Bonus1,p2TotSec1,
                p23Same,p24Same,p2Full,p2Seq4,p2Seq5,p2Yahtzee,p2Chance,p2ExtYtze,p2Bonus2,p2TotSec2,
                p2FnlTot,
                p3Aces,p3Twos,p3Threes,p3Fours,p3Fives,p3Sixes,p3Tot1,p3Bonus1,p3TotSec1,
                p33Same,p34Same,p3Full,p3Seq4,p3Seq5,p3Yahtzee,p3Chance,p3ExtYtze,p3Bonus2,p3TotSec2,
                p3FnlTot,
                p4Aces,p4Twos,p4Threes,p4Fours,p4Fives,p4Sixes,p4Tot1,p4Bonus1,p4TotSec1,
                p43Same,p44Same,p4Full,p4Seq4,p4Seq5,p4Yahtzee,p4Chance,p4ExtYtze,p4Bonus2,p4TotSec2,
                p4FnlTot;
        bool p1_1,p1_2,p1_3,p1_4,p1_5,p1_6,p1_7,p1_8,p1_9,p1_10,p1_11,p1_12,p1_13,               //Bool to determine if the score category is used by player or not yet
                p2_1,p2_2,p2_3,p2_4,p2_5,p2_6,p2_7,p2_8,p2_9,p2_10,p2_11,p2_12,p2_13,
                p3_1,p3_2,p3_3,p3_4,p3_5,p3_6,p3_7,p3_8,p3_9,p3_10,p3_11,p3_12,p3_13,
                p4_1,p4_2,p4_3,p4_4,p4_5,p4_6,p4_7,p4_8,p4_9,p4_10,p4_11,p4_12,p4_13;
        string plyrNme,highscore,rules;
        ifstream inputFile;
        //Initialize Variables
        p1Bonus1=p1ExtYtze=p1Bonus2=               //Preinitialize to zero so score can be add to some of them
        p2Bonus1=p2ExtYtze=p2Bonus2= 
        p3Bonus1=p3ExtYtze=p3Bonus2= 
        p4Bonus1=p4ExtYtze=p4Bonus2=0;
        p1_1=p1_2=p1_3=p1_4=p1_5=p1_6=p1_7=p1_8=p1_9=p1_10=p1_11=p1_12=p1_13=
        p2_1=p2_2=p2_3=p2_4=p2_5=p2_6=p2_7=p2_8=p2_9=p2_10=p2_11=p2_12=p2_13=
        p3_1=p3_2=p3_3=p3_4=p3_5=p3_6=p3_7=p3_8=p3_9=p3_10=p3_11=p3_12=p3_13=
        p4_1=p4_2=p4_3=p4_4=p4_5=p4_6=p4_7=p4_8=p4_9=p4_10=p4_11=p4_12=p4_13=false;
        inputVal=true;
        cout <<"Hello, Welcome to Yahtzee."<<endl;
        do{                                                                     //do/wwhile loop to keep repeating menu untill player started the game
                cout <<"press 1 for rules."<<endl;
                cout <<"press any other number for starting new game"<<endl;
                cin >>choice;
                switch(choice){
                        case 1:
                                inputFile.open("Rules.dat");                   //reading the rules from a file
                                while(getline(inputFile,rules)){
                                        cout<<rules<<endl;
                                }
                                inputFile.close();     //closing the file
                                cout<<endl;
                                break;
                        default:
                                do{                                                                              //loop to ask how many player playing and repeat if invalid number is input
                                        cout <<"How many players will be playing. (number between 2 and 4.)";  
                                        cin >>nOfPlyrs;
                                        if(nOfPlyrs<2&&nOfPlyrs>4) cout <<"Invalid number of players"<<endl;
                                }while(nOfPlyrs<2||nOfPlyrs>4);                                                 
                                cout <<"Input name of first player. (Max 10 characters)"<<endl;                //getting the name of the players for the score sheet
                                cin >>plyr1;
                                cout<<endl;
                                cout <<"Input name of Second player. (Max 10 characters)"<<endl;
                                cin >>plyr2;
                                cout <<endl;
                                if(nOfPlyrs>2){
                                        cout <<"Input name of Third player. (Max 10 characters)"<<endl;
                                        cin >>plyr3;
                                        cout <<endl;
                                }
                                if(nOfPlyrs>3){
                                        cout <<"Input name of Fourth player. (Max 10 characters)"<<endl;
                                        cin >>plyr4;
                                        cout <<endl;
                                }
                                //Mapping Process -> Inputs to Outputs
                                for(int i=1; i<=nOfRounds;i++){                       //starting a loop that repeat for 13 rounds
                                        cout <<"Round number "<<i<<"."<<endl;
                                        for(int j=1; j<=nOfPlyrs; j++){                  //starting a loop that repeat for each player
                                                cout <<"It's "<<(j==1?plyr1:j==2?plyr2:j==3?plyr3:plyr4)<<"'s turn."<<endl
                                                     <<"Here is your score so far."<<endl;        //displaying the score first for players to keep in mind when choosing their rolls
                                                //score for player playing at the moment
                                                cout <<left<<endl;
                                                cout <<setw(18)<<"1. Aces"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Aces;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Aces;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Aces;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Aces;
                                                                break;
                                                }
                                                cout <<"(count only Aces)"<<endl;
                                                cout <<setw(18)<<"2. Twos"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Twos;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Twos;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Twos;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Twos;
                                                                break;
                                                }
                                                cout <<"(count only Twos)"<<endl;
                                                cout <<setw(18)<<"3. Threes"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Threes;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Threes;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Threes;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Threes;
                                                                break;
                                                }
                                                cout <<"(count only Threes)"<<endl;
                                                cout <<setw(18)<<"4. Fours"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Fours;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Fours;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Fours;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Fours;
                                                                break;
                                                }
                                                cout <<"(count only Fours)"<<endl;
                                                cout <<setw(18)<<"5. Fives"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Fives;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Fives;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Fives;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Fives;
                                                                break;
                                                }
                                                cout <<"(count only Fives)"<<endl;
                                                cout <<setw(18)<<"6. Sixes"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Sixes;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Sixes;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Sixes;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Sixes;
                                                                break;
                                                }
                                                cout <<"(count only Sixes)"<<endl;
                                                cout <<setw(18)<<"7. 3 of a kind"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p13Same;
                                                                break;
                                                        case 2:cout <<setw(6)<<p23Same;
                                                                break;
                                                        case 3:cout <<setw(6)<<p33Same;
                                                                break;
                                                        case 4:cout <<setw(6)<<p34Same;
                                                                break;
                                                }
                                                cout <<"(add total of all dice)"<<endl;
                                                cout <<setw(18)<<"8. 4 of a kind"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p14Same;
                                                                break;
                                                        case 2:cout <<setw(6)<<p24Same;
                                                                break;
                                                        case 3:cout <<setw(6)<<p34Same;
                                                                break;
                                                        case 4:cout <<setw(6)<<p44Same;
                                                                break;
                                                }
                                                cout <<"(add total of all dice)"<<endl;
                                                cout <<setw(18)<<"9. Full House"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Full;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Full;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Full;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Full;
                                                                break;
                                                }
                                                cout <<"(3 and 2 of a kind - Score 25)"<<endl;
                                                cout <<setw(18)<<"10.Small Straight"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Seq4;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Seq4;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Seq4;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Seq4;
                                                                break;
                                                }
                                                cout <<"(sequence of 4 - score 40)"<<endl;
                                                cout <<setw(18)<<"11.Large Straight"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Seq5;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Seq5;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Seq5;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Seq5;
                                                                break;
                                                }
                                                cout <<"(Sequence of 5 - score 40)"<<endl;
                                                cout <<setw(18)<<"12.Yahtzee"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Yahtzee;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Yahtzee;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Yahtzee;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Yahtzee;
                                                                break;
                                                }
                                                cout <<"(5 of a kind - score50)"<<endl;
                                                cout <<setw(18)<<"13.Chance"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Chance;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Chance;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Chance;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Chance;
                                                                break;
                                                }
                                                cout <<"(add all dice)"<<endl;
                                                cout <<setw(18)<<"**.Extra Yahtzee"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1ExtYtze;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2ExtYtze;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3ExtYtze;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4ExtYtze;
                                                                break;
                                                }
                                                cout <<"(can be repeated - 100 each)"<<endl<<endl;
                                                //rolling dice logic 
                                                cout <<"Press any charcter to Roll dice."; 
                                                cin.get();
                                                cin.ignore();
                                                cout <<endl;
                                                roll1 =(rand()%6)+1; // Generates a number between 1 and 6 for the dice roll
                                                roll2 =(rand()%6)+1;
                                                roll3 =(rand()%6)+1;
                                                roll4 =(rand()%6)+1;
                                                roll5 =(rand()%6)+1;
                                                cout <<"You rolled "<<roll1<<" "<<roll2<<" "<<roll3<<" "<<roll4<<" and "<<roll5<<"."<<endl;
                                                count=0;
                                                do{     //do/while loop for rerolls. player can choose how many dice to reroll and which one
                                                        cout <<"How many dice do you want to reroll."<<endl;
                                                        cin >>rerollcount;
                                                        switch(rerollcount){       //switch for how many dice to reroll
                                                        case 1:
                                                                cout <<"Which dice you want to reroll. (write the number from 1 to 6 with Enter in between)"<<endl;
                                                                cin  >>dice1;
                                                                switch (dice1){    //switch for which dice to reroll
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                        cout<<"test"<<endl;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;    
                                                                        }
                                                                        cout <<"You rolled "<<roll1<<" "<<roll2<<" "<<roll3<<" "<<roll4<<" and "<<roll5<<"."<<endl;  //displaying the new dice
                                                                        break;
                                                        case 2:
                                                                cout <<"Which dice you want to reroll. (write the number from 1 to 6 with Enter in between)"<<endl;
                                                                cin  >>dice1;
                                                                cin  >>dice2;
                                                                switch (dice1){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice2){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                cout <<"You rolled "<<roll1<<" "<<roll2<<" "<<roll3<<" "<<roll4<<" and "<<roll5<<"."<<endl;
                                                                break;
                                                        case 3:
                                                                cout <<"Which dice you want to reroll. (write the number from 1 to 6 with Enter in between)"<<endl;
                                                                cin  >>dice1;
                                                                cin  >>dice2;
                                                                cin  >>dice3;
                                                                switch (dice1){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice2){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice3){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                cout <<"You rolled "<<roll1<<" "<<roll2<<" "<<roll3<<" "<<roll4<<" and "<<roll5<<"."<<endl;
                                                                break;
                                                        case 4:
                                                                cout <<"Which dice you want to reroll. (write the number from 1 to 6 with Enter in between)"<<endl;
                                                                cin  >>dice1;
                                                                cin  >>dice2;
                                                                cin  >>dice3;
                                                                cin  >>dice4;
                                                                switch (dice1){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice2){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice3){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice4){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                cout <<"You rolled "<<roll1<<" "<<roll2<<" "<<roll3<<" "<<roll4<<" and "<<roll5<<"."<<endl;
                                                                break;
                                                        case 5:
                                                                cout <<"Which dice you want to reroll. (write the number from 1 to 6 with Enter in between)"<<endl;
                                                                cin  >>dice1;
                                                                cin  >>dice2;
                                                                cin  >>dice3;
                                                                cin  >>dice4;
                                                                cin  >>dice5;
                                                                switch (dice1){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice2){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice3){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice4){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                switch (dice5){
                                                                        case 1: roll1 =(rand()%6)+1;
                                                                                break;
                                                                        case 2: roll2 =(rand()%6)+1;
                                                                                break;
                                                                        case 3: roll3 =(rand()%6)+1;
                                                                                break;
                                                                        case 4: roll4 =(rand()%6)+1;
                                                                                break;
                                                                        case 5: roll5 =(rand()%6)+1;
                                                                                break;
                                                                }
                                                                cout <<"You rolled "<<roll1<<" "<<roll2<<" "<<roll3<<" "<<roll4<<" and "<<roll5<<"."<<endl<<endl;
                                                                break;
                                                        default: count =rerollcount;  //breaking out of the loop by increasing the count to max
                                                        }
                                                        count++;
                                                }while(count<(rerollcount-1));
                                                for(int i=1; i<7; i++){   //for loop to count all aces,twos,threes,fours,fives and sixes in the dice rolls. easier for later calculation.
                                                        count=0;
                                                        if (roll1==i) count++;
                                                        if (roll2==i) count++;
                                                        if (roll3==i) count++;
                                                        if (roll4==i) count++;
                                                        if (roll5==i) count++;
                                                        if      (i==1) nOfAces =count;
                                                        else if (i==2) nOfTwos =count;
                                                        else if (i==3) nOfThres=count;
                                                        else if (i==4) nOfFours=count;
                                                        else if (i==5) nOfFives=count;
                                                        else if (i==6) nOfSixes=count;
                                                }
                                                sumOfRolls=roll1+roll2+roll3+roll4+roll5;  //adding all dice rolls together. make it easier for later calculation.
                                                //choosing category for dice rolls this round;
                                                cout << "which category do you want to use for this roll?"<<endl;
                                                //Menu for scoring sheet
                                                cout <<left<<endl;
                                                cout <<setw(18)<<"1. Aces"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Aces;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Aces;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Aces;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Aces;
                                                                break;
                                                }
                                                cout <<"(count only Aces)"<<endl;
                                                cout <<setw(18)<<"2. Twos"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Twos;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Twos;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Twos;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Twos;
                                                                break;
                                                }
                                                cout <<"(count only Twos)"<<endl;
                                                cout <<setw(18)<<"3. Threes"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Threes;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Threes;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Threes;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Threes;
                                                                break;
                                                }
                                                cout <<"(count only Threes)"<<endl;
                                                cout <<setw(18)<<"4. Fours"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Fours;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Fours;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Fours;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Fours;
                                                                break;
                                                }
                                                cout <<"(count only Fours)"<<endl;
                                                cout <<setw(18)<<"5. Fives"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Fives;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Fives;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Fives;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Fives;
                                                                break;
                                                }
                                                cout <<"(count only Fives)"<<endl;
                                                cout <<setw(18)<<"6. Sixes"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Sixes;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Sixes;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Sixes;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Sixes;
                                                                break;
                                                }
                                                cout <<"(count only Sixes)"<<endl;
                                                cout <<setw(18)<<"7. 3 of a kind"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p13Same;
                                                                break;
                                                        case 2:cout <<setw(6)<<p23Same;
                                                                break;
                                                        case 3:cout <<setw(6)<<p33Same;
                                                                break;
                                                        case 4:cout <<setw(6)<<p34Same;
                                                                break;
                                                }
                                                cout <<"(add total of all dice)"<<endl;
                                                cout <<setw(18)<<"8. 4 of a kind"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p14Same;
                                                                break;
                                                        case 2:cout <<setw(6)<<p24Same;
                                                                break;
                                                        case 3:cout <<setw(6)<<p34Same;
                                                                break;
                                                        case 4:cout <<setw(6)<<p44Same;
                                                                break;
                                                }
                                                cout <<"(add total of all dice)"<<endl;
                                                cout <<setw(18)<<"9. Full House"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Full;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Full;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Full;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Full;
                                                                break;
                                                }
                                                cout <<"(3 and 2 of a kind - Score 25)"<<endl;
                                                cout <<setw(18)<<"10.Small Straight"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Seq4;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Seq4;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Seq4;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Seq4;
                                                                break;
                                                }
                                                cout <<"(sequence of 4 - score 30)"<<endl;
                                                cout <<setw(18)<<"11.Large Straight"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Seq5;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Seq5;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Seq5;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Seq5;
                                                                break;
                                                }
                                                cout <<"(Sequence of 5 - score 40)"<<endl;
                                                cout <<setw(18)<<"12.Yahtzee"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Yahtzee;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Yahtzee;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Yahtzee;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Yahtzee;
                                                                break;
                                                }
                                                cout <<"(5 of a kind - score50)"<<endl;
                                                cout <<setw(18)<<"13.Chance"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Chance;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Chance;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Chance;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Chance;
                                                                break;
                                                }
                                                cout <<"(add all dice)"<<endl;
                                                cout <<setw(18)<<"**.Extra Yahtzee"<<": ";                                                                                                                                                                                                                                                                              
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1ExtYtze;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2ExtYtze;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3ExtYtze;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4ExtYtze;
                                                                break;
                                                }
                                                cout <<"(can be repeated - 100 each)"<<endl<<endl;
                                                //category choosing and validation. checking if dice rolls are legible for this category and calculating score
                                                do{
                                                        inputVal=true;
                                                        cout <<"Input the category number you want to use:"<<endl;
                                                        cin.ignore();
                                                        cin >>catNum;
                                                        switch(catNum){        //switch for which category
                                                        case  1:switch(j){     //aces            //switch for ehich plyer
                                                                        case 1:if(p1_1) inputVal=false;  //input validation same category can't be used twice
                                                                                else{
                                                                                        p1Aces=nOfAces;  //using the count of Aces that were done earlier to add all of them
                                                                                        p1_1=true;       //changing the validation for this category to mark as already used
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_1) inputVal=false;
                                                                                else{
                                                                                        p2Aces=nOfAces;
                                                                                        p2_1=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_1) inputVal=false;
                                                                                else{
                                                                                        p3Aces=nOfAces;
                                                                                        p3_1=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_1) inputVal=false;
                                                                                else{
                                                                                        p4Aces=nOfAces;
                                                                                        p4_1=true;
                                                                                }
                                                                                break;
                                                                        }
                                                                        break;
                                                        case  2:switch(j){     //twos
                                                                        case 1:if(p1_2) inputVal=false;
                                                                                else{
                                                                                        p1Twos=nOfTwos*2;
                                                                                        p1_2=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_2) inputVal=false;
                                                                                else{
                                                                                        p2Twos=nOfTwos*2;
                                                                                        p2_2=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_2) inputVal=false;
                                                                                else{
                                                                                        p3Twos=nOfTwos*2;
                                                                                        p3_2=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_2) inputVal=false;
                                                                                else{
                                                                                        p4Twos=nOfTwos*2;
                                                                                        p4_2=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        case  3:switch(j){     //threes
                                                                        case 1:if(p1_3) inputVal=false;
                                                                                else{
                                                                                        p1Threes=nOfThres*3;
                                                                                        p1_3=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_3) inputVal=false;
                                                                                else{
                                                                                        p2Threes=nOfThres*3;
                                                                                        p2_3=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_3) inputVal=false;
                                                                                else{
                                                                                        p3Threes=nOfThres*3;
                                                                                        p3_3=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_3) inputVal=false;
                                                                                else{
                                                                                        p4Threes=nOfThres*3;
                                                                                        p4_3=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        case  4:switch(j){     //fours
                                                                        case 1:if(p1_4) inputVal=false;
                                                                                else{
                                                                                        p1Fours=nOfFours*4;
                                                                                        p1_4=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_4) inputVal=false;
                                                                                else{
                                                                                        p2Fours=nOfFours*4;
                                                                                        p2_4=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_4) inputVal=false;
                                                                                else{
                                                                                        p3Fours=nOfFours*4;
                                                                                        p3_4=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_4) inputVal=false;
                                                                                else{
                                                                                        p4Fours=nOfFours*4;
                                                                                        p4_4=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        case  5:switch(j){     //fives
                                                                        case 1:if(p1_5) inputVal=false;
                                                                                else{
                                                                                        p1Fives=nOfFives*5;
                                                                                        p1_5=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_5) inputVal=false;
                                                                                else{
                                                                                        p2Fives=nOfFives*5;
                                                                                        p2_5=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_5) inputVal=false;
                                                                                else{
                                                                                        p3Fives=nOfFives*5;
                                                                                        p3_5=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_5) inputVal=false;
                                                                                else{
                                                                                        p4Fives=nOfFives*5;
                                                                                        p4_5=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        case  6:switch(j){     //sixes
                                                                        case 1:if(p1_6) inputVal=false;
                                                                                else{
                                                                                        p2Sixes=nOfSixes*6;
                                                                                        p1_6=true;
                                                                                        }
                                                                                break;
                                                                        case 2:if(p2_6) inputVal=false;
                                                                                else{
                                                                                        p2Sixes=nOfSixes*6;
                                                                                        p2_6=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_6) inputVal=false;
                                                                                else{
                                                                                        p3Sixes=nOfSixes*6;
                                                                                        p3_6=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_6) inputVal=false;
                                                                                else{
                                                                                        p4Sixes=nOfSixes*6;
                                                                                        p4_6=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        case  7:switch(j){     //3 of a kind
                                                                        case 1:if(p1_7) inputVal=false;
                                                                                else{
                                                                                        if      (nOfAces >2) p13Same=sumOfRolls;      //for 3 of a kind the count of any number in the dice roll must be more than 3 for scoring
                                                                                        else if (nOfTwos >2) p13Same=sumOfRolls;
                                                                                        else if (nOfThres>2) p13Same=sumOfRolls;
                                                                                        else if (nOfFours>2) p13Same=sumOfRolls;
                                                                                        else if (nOfFives>2) p13Same=sumOfRolls;
                                                                                        else p13Same=0;
                                                                                        p1_7=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_7) inputVal=false;
                                                                                else{
                                                                                        if      (nOfAces >2) p23Same=sumOfRolls;
                                                                                        else if (nOfTwos >2) p23Same=sumOfRolls;
                                                                                        else if (nOfThres>2) p23Same=sumOfRolls;
                                                                                        else if (nOfFours>2) p23Same=sumOfRolls;
                                                                                        else if (nOfFives>2) p23Same=sumOfRolls;
                                                                                        else p23Same=0;
                                                                                        p2_7=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_7) inputVal=false;
                                                                                else{
                                                                                        if      (nOfAces >2) p33Same=sumOfRolls;
                                                                                        else if (nOfTwos >2) p33Same=sumOfRolls;
                                                                                        else if (nOfThres>2) p33Same=sumOfRolls;
                                                                                        else if (nOfFours>2) p33Same=sumOfRolls;
                                                                                        else if (nOfFives>2) p33Same=sumOfRolls;
                                                                                        else p33Same=0;
                                                                                        p3_7=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_7) inputVal=false;
                                                                                else{
                                                                                        if      (nOfAces >2) p43Same=sumOfRolls;
                                                                                        else if (nOfTwos >2) p43Same=sumOfRolls;
                                                                                        else if (nOfThres>2) p43Same=sumOfRolls;
                                                                                        else if (nOfFours>2) p43Same=sumOfRolls;
                                                                                        else if (nOfFives>2) p43Same=sumOfRolls;
                                                                                        else p43Same=0;
                                                                                        p4_7=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        case  8:switch(j){     //4 of a kind
                                                                        case 1:if(p1_8) inputVal=false;
                                                                                else{
                                                                                        if      (nOfAces >3) p14Same=sumOfRolls;  //same as 3 of a kind but the count must be more than 3
                                                                                        else if (nOfTwos >3) p14Same=sumOfRolls;
                                                                                        else if (nOfThres>3) p14Same=sumOfRolls;
                                                                                        else if (nOfFours>3) p14Same=sumOfRolls;
                                                                                        else if (nOfFives>3) p14Same=sumOfRolls;
                                                                                        else p14Same=0;
                                                                                        p1_8=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_8) inputVal=false;
                                                                                else{
                                                                                        if      (nOfAces >3) p24Same=sumOfRolls;
                                                                                        else if (nOfTwos >3) p24Same=sumOfRolls;
                                                                                        else if (nOfThres>3) p24Same=sumOfRolls;
                                                                                        else if (nOfFours>3) p24Same=sumOfRolls;
                                                                                        else if (nOfFives>3) p24Same=sumOfRolls;
                                                                                        else p24Same=0;
                                                                                        p2_8=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_8) inputVal=false;
                                                                                else{
                                                                                        if      (nOfAces >3) p34Same=sumOfRolls;
                                                                                        else if (nOfTwos >3) p34Same=sumOfRolls;
                                                                                        else if (nOfThres>3) p34Same=sumOfRolls;
                                                                                        else if (nOfFours>3) p34Same=sumOfRolls;
                                                                                        else if (nOfFives>3) p34Same=sumOfRolls;
                                                                                        else p34Same=0;
                                                                                        p3_8=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_8) inputVal=false;
                                                                                else{
                                                                                        if      (nOfAces >3) p44Same=sumOfRolls;
                                                                                        else if (nOfTwos >3) p44Same=sumOfRolls;
                                                                                        else if (nOfThres>3) p44Same=sumOfRolls;
                                                                                        else if (nOfFours>3) p44Same=sumOfRolls;
                                                                                        else if (nOfFives>3) p44Same=sumOfRolls;
                                                                                        else p44Same=0;
                                                                                        p4_8=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        case  9:switch(j){     //full house - 2 and 3 of a kind
                                                                        case 1:if(p1_9) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces==3){                                                              //for this category must have 3 of one value and 2 in another
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p1Full=25;
                                                                                                }
                                                                                                else p1Full=0;
                                                                                        }
                                                                                        else if(nOfTwos==3){
                                                                                                if(nOfAces==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p1Full=25;
                                                                                                }
                                                                                                else p1Full=0;
                                                                                        }
                                                                                        else if(nOfThres==3){
                                                                                                if(nOfTwos==2||nOfAces==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p1Full=25;
                                                                                                }
                                                                                                else p1Full=0;
                                                                                        }
                                                                                        else if(nOfFours==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfAces==2||nOfFives==2||nOfSixes==2){
                                                                                                p1Full=25;
                                                                                                }
                                                                                                else p1Full=0;
                                                                                        }
                                                                                        else if(nOfFives==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfAces==2||nOfSixes==2){
                                                                                                p1Full=25;
                                                                                                }
                                                                                                else p1Full=0;
                                                                                        }
                                                                                        else if(nOfSixes==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfAces==2){
                                                                                                p1Full=25;
                                                                                                }
                                                                                                else p1Full=0;
                                                                                        }
                                                                                        else p1Full=0;
                                                                                        p1_9=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_9) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p2Full=25;
                                                                                                }
                                                                                                else p2Full=0;
                                                                                        }
                                                                                        else if(nOfTwos==3){
                                                                                                if(nOfAces==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p2Full=25;
                                                                                                }
                                                                                                else p2Full=0;
                                                                                        }
                                                                                        else if(nOfThres==3){
                                                                                                if(nOfTwos==2||nOfAces==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p2Full=25;
                                                                                                }
                                                                                                else p2Full=0;
                                                                                        }
                                                                                        else if(nOfFours==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfAces==2||nOfFives==2||nOfSixes==2){
                                                                                                p2Full=25;
                                                                                                }
                                                                                                else p2Full=0;
                                                                                        }
                                                                                        else if(nOfFives==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfAces==2||nOfSixes==2){
                                                                                                p2Full=25;
                                                                                                }
                                                                                                else p2Full=0;
                                                                                        }
                                                                                        else if(nOfSixes==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfAces==2){
                                                                                                p2Full=25;
                                                                                                }
                                                                                                else p2Full=0;
                                                                                        }
                                                                                        else p2Full=0;
                                                                                        p2_9=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_9) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p3Full=25;
                                                                                                }
                                                                                                else p3Full=0;
                                                                                        }
                                                                                        else if(nOfTwos==3){
                                                                                                if(nOfAces==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p3Full=25;
                                                                                                }
                                                                                                else p3Full=0;
                                                                                        }
                                                                                        else if(nOfThres==3){
                                                                                                if(nOfTwos==2||nOfAces==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p3Full=25;
                                                                                                }
                                                                                                else p3Full=0;
                                                                                        }
                                                                                        else if(nOfFours==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfAces==2||nOfFives==2||nOfSixes==2){
                                                                                                p3Full=25;
                                                                                                }
                                                                                                else p3Full=0;
                                                                                        }
                                                                                        else if(nOfFives==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfAces==2||nOfSixes==2){
                                                                                                p3Full=25;
                                                                                                }
                                                                                                else p3Full=0;
                                                                                        }
                                                                                        else if(nOfSixes==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfAces==2){
                                                                                                p3Full=25;
                                                                                                }
                                                                                                else p3Full=0;
                                                                                        }
                                                                                        else p3Full=0;
                                                                                        p3_9=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_9) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p4Full=25;
                                                                                                }
                                                                                                else p4Full=0;
                                                                                        }
                                                                                        else if(nOfTwos==3){
                                                                                                if(nOfAces==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p4Full=25;
                                                                                                }
                                                                                                else p4Full=0;
                                                                                        }
                                                                                        else if(nOfThres==3){
                                                                                                if(nOfTwos==2||nOfAces==2||nOfFours==2||nOfFives==2||nOfSixes==2){
                                                                                                p4Full=25;
                                                                                                }
                                                                                                else p4Full=0;
                                                                                        }
                                                                                        else if(nOfFours==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfAces==2||nOfFives==2||nOfSixes==2){
                                                                                                p4Full=25;
                                                                                                }
                                                                                                else p4Full=0;
                                                                                        }
                                                                                        else if(nOfFives==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfAces==2||nOfSixes==2){
                                                                                                p4Full=25;
                                                                                                }
                                                                                                else p4Full=0;
                                                                                        }
                                                                                        else if(nOfSixes==3){
                                                                                                if(nOfTwos==2||nOfThres==2||nOfFours==2||nOfFives==2||nOfAces==2){
                                                                                                p4Full=25;
                                                                                                }
                                                                                                else p4Full=0;
                                                                                        }
                                                                                        else p4Full=0;
                                                                                        p4_9=true;
                                                                                }
                                                                                break;
                                                                        }
                                                                        break;
                                                        case 10:switch(j){     //small straight - sequence 4      //for this category there is only three possible sequence available
                                                                        case 1:if(p1_10) inputVal=false;
                                                                                else{                                                
                                                                                        if(nOfAces>0&&nOfTwos>0&&nOfThres>0&&nOfFours>0)        //sequence 1,2,3,4
                                                                                                p1Seq4=30;
                                                                                        else if(nOfTwos>0&&nOfThres>0&&nOfFours>0&&nOfFives>0) //sequence 2,3,4,5
                                                                                                p1Seq4=30;
                                                                                        else if(nOfThres>0&&nOfFours>0&&nOfFives>0&&nOfSixes>0)//sequence 3,4,5,6
                                                                                                p1Seq4=30;
                                                                                        else p1Seq4=0;
                                                                                        p1_10=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_10) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces>0&&nOfTwos>0&&nOfThres>0&&nOfFours>0)
                                                                                                p2Seq4=30;
                                                                                        else if(nOfTwos>0&&nOfThres>0&&nOfFours>0&&nOfFives>0)
                                                                                                p2Seq4=30;
                                                                                        else if(nOfThres>0&&nOfFours>0&&nOfFives>0&&nOfSixes>0)
                                                                                                p2Seq4=30;
                                                                                        else p2Seq4=0;
                                                                                        p2_10=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_10) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces>0&&nOfTwos>0&&nOfThres>0&&nOfFours>0)
                                                                                                p3Seq4=30;
                                                                                        else if(nOfTwos>0&&nOfThres>0&&nOfFours>0&&nOfFives>0)
                                                                                                p3Seq4=30;
                                                                                        else if(nOfThres>0&&nOfFours>0&&nOfFives>0&&nOfSixes>0)
                                                                                                p3Seq4=30;
                                                                                        else p3Seq4=0;
                                                                                        p3_10=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_10) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces>0&&nOfTwos>0&&nOfThres>0&&nOfFours>0)
                                                                                                p4Seq4=30;
                                                                                        else if(nOfTwos>0&&nOfThres>0&&nOfFours>0&&nOfFives>0)
                                                                                                p4Seq4=30;
                                                                                        else if(nOfThres>0&&nOfFours>0&&nOfFives>0&&nOfSixes>0)
                                                                                                p4Seq4=30;
                                                                                        else p4Seq4=0;
                                                                                        p4_10=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        case 11:switch(j){     //large straight - sequence 5    //for this category there is only 2 possible sequence to check for
                                                                        case 1:if(p1_11) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces==0){                  //for sequence 2,3,4,5,6 there must be no aces
                                                                                                if(nOfTwos==nOfThres==nOfFours==nOfFives==nOfSixes==1){
                                                                                                p1Seq5=40;
                                                                                                }
                                                                                                else p1Seq5=0;
                                                                                        }
                                                                                        else if (nOfSixes==0){          //for sequence 1,2,3,4,5 there must be no sixes
                                                                                                if(nOfAces==nOfTwos==nOfThres==nOfFours==nOfFives==1){
                                                                                                p1Seq5=40;
                                                                                                }
                                                                                                else p1Seq5=0;
                                                                                        }
                                                                                        p1_11=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_11) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces==0){
                                                                                                if(nOfTwos==nOfThres==nOfFours==nOfFives==nOfSixes==1){
                                                                                                p2Seq5=40;
                                                                                                }
                                                                                                else p2Seq5=0;
                                                                                        }
                                                                                        else if (nOfSixes==0){
                                                                                                if(nOfAces==nOfTwos==nOfThres==nOfFours==nOfFives==1){
                                                                                                p2Seq5=40;
                                                                                                }
                                                                                                else p2Seq5=0;
                                                                                        }
                                                                                        p2_11=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_11) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces==0){
                                                                                                if(nOfTwos==nOfThres==nOfFours==nOfFives==nOfSixes==1){
                                                                                                p3Seq5=40;
                                                                                                }
                                                                                                else p3Seq5=0;
                                                                                        }
                                                                                        else if (nOfSixes==0){
                                                                                                if(nOfAces==nOfTwos==nOfThres==nOfFours==nOfFives==1){
                                                                                                p3Seq5=40;
                                                                                                }
                                                                                                else p3Seq5=0;
                                                                                        }
                                                                                        p3_11=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_11) inputVal=false;
                                                                                else{
                                                                                        if(nOfAces==0){
                                                                                                if(nOfTwos==nOfThres==nOfFours==nOfFives==nOfSixes==1){
                                                                                                p4Seq5=40;
                                                                                                }
                                                                                                else p4Seq5=0;
                                                                                        }
                                                                                        else if (nOfSixes==0){
                                                                                                if(nOfAces==nOfTwos==nOfThres==nOfFours==nOfFives==1){
                                                                                                p4Seq5=40;
                                                                                                }
                                                                                                else p4Seq5=0;
                                                                                        }
                                                                                        p4_11=true;
                                                                                }
                                                                                break;
                                                                        }
                                                                break;
                                                        case 12:switch(j){     //yahtzee - 5 of a kind    //for this category all rolls must be equal
                                                                        case 1:if(p1_12) inputVal=false;
                                                                                else{
                                                                                        if (roll1==roll2==roll3==roll4==roll5) p1Yahtzee=50;
                                                                                        else p1Yahtzee=0;
                                                                                        p1_12=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_12) inputVal=false;
                                                                                else{
                                                                                        if (roll1==roll2==roll3==roll4==roll5) p2Yahtzee=50;
                                                                                        else p2Yahtzee=0;
                                                                                        p2_12=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_12) inputVal=false;
                                                                                else{
                                                                                        if (roll1==roll2==roll3==roll4==roll5) p3Yahtzee=50;
                                                                                        else p3Yahtzee=0;
                                                                                        p3_12=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_12) inputVal=false;
                                                                                else{
                                                                                        if (roll1==roll2==roll3==roll4==roll5) p4Yahtzee=50;
                                                                                        else p4Yahtzee=0;
                                                                                        p4_12=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        case 13:switch(j){     //chance      //for chance i just add all rolls (using sumof rolls that is calculated earlier)
                                                                        case 1:if(p1_13) inputVal=false;
                                                                                else{
                                                                                        p1Chance=sumOfRolls;
                                                                                        p1_13=true;
                                                                                }
                                                                                break;
                                                                        case 2:if(p2_13) inputVal=false;
                                                                                else{
                                                                                        p2Chance=sumOfRolls;
                                                                                        p2_13=true;
                                                                                }
                                                                                break;
                                                                        case 3:if(p3_13) inputVal=false;
                                                                                else{
                                                                                        p3Chance=sumOfRolls;
                                                                                        p3_13=true;
                                                                                }
                                                                                break;
                                                                        case 4:if(p4_13) inputVal=false;
                                                                                else{
                                                                                        p4Chance=sumOfRolls;
                                                                                        p4_13=true;
                                                                                }
                                                                                break;
                                                                }
                                                                break;
                                                        default: inputVal=false;
                                                        }
                                                        if(!inputVal) cout <<"Invalid input (input number between 1 to 13 and not used before)"<<endl;
                                                }while(!inputVal);
                                                if (roll1==roll2==roll3==roll4==roll5){           //if player rolled extra yahtzees after using yahtzee category
                                                        switch(j){                                // player get extra yahtzee and 100 points added to score
                                                        case 1: 
                                                                if(p1Yahtzee==50){
                                                                p1ExtYtze+=1;
                                                                p1Bonus2+=100;
                                                                }
                                                                break;
                                                        case 2: 
                                                                if(p2Yahtzee==50){
                                                                p2ExtYtze+=1;
                                                                p2Bonus2+=100;
                                                                }
                                                                break;
                                                        case 3: 
                                                                if(p3Yahtzee==50){
                                                                p3ExtYtze+=1;
                                                                p3Bonus2+=100;
                                                                }
                                                                break;
                                                        case 4: 
                                                                if(p4Yahtzee==50){
                                                                p4ExtYtze+=1;
                                                                p4Bonus2+=100;
                                                                }
                                                                break;
                                                        }
                                                }
                                                 //Menu for scoring sheet      //reprinting the score for the player at the end of his turn
                                                cout <<left<<endl;
                                                cout <<setw(18)<<"1. Aces"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Aces;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Aces;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Aces;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Aces;
                                                                break;
                                                }
                                                cout <<"(count only Aces)"<<endl;
                                                cout <<setw(18)<<"2. Twos"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Twos;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Twos;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Twos;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Twos;
                                                                break;
                                                }
                                                cout <<"(count only Twos)"<<endl;
                                                cout <<setw(18)<<"3. Threes"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Threes;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Threes;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Threes;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Threes;
                                                                break;
                                                }
                                                cout <<"(count only Threes)"<<endl;
                                                cout <<setw(18)<<"4. Fours"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Fours;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Fours;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Fours;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Fours;
                                                                break;
                                                }
                                                cout <<"(count only Fours)"<<endl;
                                                cout <<setw(18)<<"5. Fives"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Fives;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Fives;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Fives;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Fives;
                                                                break;
                                                }
                                                cout <<"(count only Fives)"<<endl;
                                                cout <<setw(18)<<"6. Sixes"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Sixes;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Sixes;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Sixes;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Sixes;
                                                                break;
                                                }
                                                cout <<"(count only Sixes)"<<endl;
                                                cout <<setw(18)<<"7. 3 of a kind"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p13Same;
                                                                break;
                                                        case 2:cout <<setw(6)<<p23Same;
                                                                break;
                                                        case 3:cout <<setw(6)<<p33Same;
                                                                break;
                                                        case 4:cout <<setw(6)<<p34Same;
                                                                break;
                                                }
                                                cout <<"(add total of all dice)"<<endl;
                                                cout <<setw(18)<<"8. 4 of a kind"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p14Same;
                                                                break;
                                                        case 2:cout <<setw(6)<<p24Same;
                                                                break;
                                                        case 3:cout <<setw(6)<<p34Same;
                                                                break;
                                                        case 4:cout <<setw(6)<<p44Same;
                                                                break;
                                                }
                                                cout <<"(add total of all dice)"<<endl;
                                                cout <<setw(18)<<"9. Full House"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Full;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Full;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Full;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Full;
                                                                break;
                                                }
                                                cout <<"(3 and 2 of a kind - Score 25)"<<endl;
                                                cout <<setw(18)<<"10.Small Straight"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Seq4;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Seq4;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Seq4;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Seq4;
                                                                break;
                                                }
                                                cout <<"(sequence of 4 - score 30)"<<endl;
                                                cout <<setw(18)<<"11.Large Straight"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Seq5;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Seq5;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Seq5;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Seq5;
                                                                break;
                                                }
                                                cout <<"(Sequence of 5 - score 40)"<<endl;
                                                cout <<setw(18)<<"12.Yahtzee"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Yahtzee;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Yahtzee;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Yahtzee;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Yahtzee;
                                                                break;
                                                }
                                                cout <<"(5 of a kind - score50)"<<endl;
                                                cout <<setw(18)<<"13.Chance"<<": ";
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1Chance;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2Chance;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3Chance;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4Chance;
                                                                break;
                                                }
                                                cout <<"(add all dice)"<<endl;
                                                cout <<setw(18)<<"**.Extra Yahtzee"<<": ";                                                                                                                                                                                                                                                                              
                                                switch(j){
                                                        case 1:cout <<setw(6)<<p1ExtYtze;
                                                                break;
                                                        case 2:cout <<setw(6)<<p2ExtYtze;
                                                                break;
                                                        case 3:cout <<setw(6)<<p3ExtYtze;
                                                                break;
                                                        case 4:cout <<setw(6)<<p4ExtYtze;
                                                                break;
                                                }
                                                cout <<"(can be repeated - 100 each)"<<endl<<endl;
                                        }
                                }
                        }                
        }while(choice==1);
        //calculating total scores and bonus
        p1Tot1   =p2Aces+p2Twos+p2Threes+p2Fours+p2Fives+p2Sixes;
        p1Bonus1 =p2Tot1>63?35:0;
        p1TotSec1=p2Tot1+p2Bonus1;
        p1TotSec2=p13Same+p14Same+p1Seq4+p1Seq5+p1Yahtzee+p1Bonus2;
        p1FnlTot=p1TotSec1+p1TotSec2;

        p2Tot1   =p2Aces+p2Twos+p2Threes+p2Fours+p2Fives+p2Sixes;
        p2Bonus1 =p2Tot1>63?35:0;
        p2TotSec1=p2Tot1+p1Bonus1;
        p2TotSec2=p23Same+p24Same+p2Seq4+p2Seq5+p2Yahtzee+p2Bonus2;
        p2FnlTot =p2TotSec1+p2TotSec2;
        if(nOfPlyrs>2){
                p3Tot1   =p3Aces+p3Twos+p3Threes+p3Fours+p3Fives+p3Sixes;
                p3Bonus1 =p3Tot1>63?35:0;
                p3TotSec1=p3Tot1+p3Bonus1;
                p3TotSec2=p33Same+p34Same+p3Seq4+p3Seq5+p3Yahtzee+p3Bonus2;
                p3FnlTot =p3TotSec1+p3TotSec2;
        }
        if(nOfPlyrs>3){
                p4Tot1   =p4Aces+p4Twos+p4Threes+p4Fours+p4Fives+p4Sixes;
                p4Bonus1 =p4Tot1>63?35:0;
                p4TotSec1=p4Tot1+p4Bonus1;
                p4TotSec2=p43Same+p44Same+p4Seq4+p4Seq5+p4Yahtzee+p4Bonus2;
                p4FnlTot =p4TotSec1+p4TotSec2;
        }
        //calculating the winner for this game
        wnrNme=p1FnlTot>p2FnlTot?plyr1:plyr2;
        wnrScr=p1FnlTot>p2FnlTot?p1FnlTot:p2FnlTot;
        if(nOfPlyrs>2) wnrNme=p3FnlTot>wnrScr?plyr3:wnrNme;
        if(nOfPlyrs>2) wnrScr=p3FnlTot>wnrScr?p3FnlTot:wnrScr;
        if(nOfPlyrs>3) wnrNme=p4FnlTot>wnrScr?plyr4:wnrNme;
        if(nOfPlyrs>3) wnrScr=p4FnlTot>wnrScr?p4FnlTot:wnrScr;

        //Display Inputs/Outputs
        //display score board for all players
        cout <<fixed<<setw(14);
        cout <<setw(14)<<"Upper Sec."  <<setw(14)<<"Score req."  <<setw(14)<<plyr1    <<setw(14)<<plyr2; 
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<plyr3;
        if (nOfPlyrs>3)                  cout <<setw(14)<<plyr4;
        cout <<endl;
        cout <<setw(14)<<"Aces"        <<setw(14)<<"Count 1s"    <<setw(14)<<p1Aces   <<setw(14)<<p2Aces;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Aces;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Aces;
        cout <<endl;
        cout <<setw(14)<<"Twos"        <<setw(14)<<"Count 2s"    <<setw(14)<<p1Twos   <<setw(14)<<p2Twos;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Twos;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Twos;
        cout <<endl;
        cout <<setw(14)<<"Threes"      <<setw(14)<<"Count3s"     <<setw(14)<<p1Threes <<setw(14)<<p2Threes;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Threes;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Threes;
        cout <<endl;
        cout <<setw(14)<<"Fours"       <<setw(14)<<"Count 4s"    <<setw(14)<<p1Fours  <<setw(14)<<p2Fours;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Fours;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Fours;
        cout <<endl;
        cout <<setw(14)<<"Fives"       <<setw(14)<<"Count 5s"    <<setw(14)<<p1Fives  <<setw(14)<<p2Fives;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Fives;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Fives;
        cout <<endl;
        cout <<setw(14)<<"Sixes"       <<setw(14)<<"Count 6s"    <<setw(14)<<p1Sixes  <<setw(14)<<p2Sixes;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Sixes;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Sixes;
        cout <<endl;
        cout <<setw(14)<<"Tot. Score"  <<setw(14)<<"Total"       <<setw(14)<<p1Tot1   <<setw(14)<<p2Tot1;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Tot1;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Tot1;
        cout <<endl;
        cout <<setw(14)<<"Bonus points"<<setw(14)<<"Score 35"    <<setw(14)<<p1Bonus1 <<setw(14)<<p2Bonus1;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Bonus1;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Bonus1;
        cout <<endl;
        cout <<setw(14)<<"Total sec."  <<setw(14)<<"Total"       <<setw(14)<<p1TotSec1<<setw(14)<<p2TotSec1;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p2TotSec1;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p2TotSec1;
        cout <<endl;
        cout <<setw(14)<<"Lower Sec"<<endl;
        cout <<setw(14)<<"3 of a kind" <<setw(14)<<"Add all dice"<<setw(14)<<p13Same  <<setw(14)<<p23Same;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p33Same;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p43Same;
        cout <<endl;
        cout <<setw(14)<<"4 of a kind" <<setw(14)<<"Add all dice"<<setw(14)<<p14Same  <<setw(14)<<p24Same;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p34Same;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p44Same;
        cout <<endl;
        cout <<setw(14)<<"Full House"  <<setw(14)<<"Score 25"    <<setw(14)<<p1Full   <<setw(14)<<p2Full;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Full;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Full;
        cout <<endl;
        cout <<setw(14)<<"Seq. of 4"   <<setw(14)<<"Score 30"    <<setw(14)<<p1Seq4   <<setw(14)<<p2Seq4;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Seq4;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Seq4;
        cout <<endl;
        cout <<setw(14)<<"Seq. of 5"   <<setw(14)<<"Score 40"    <<setw(14)<<p1Seq5   <<setw(14)<<p2Seq5;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Seq5;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Seq5;
        cout <<endl;
        cout <<setw(14)<<"Yahtzee"     <<setw(14)<<"Score 50"    <<setw(14)<<p1Yahtzee<<setw(14)<<p2Yahtzee;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Yahtzee;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Yahtzee;
        cout <<endl;
        cout <<setw(14)<<"Chance"      <<setw(14)<<"Add all dice"<<setw(14)<<p1Chance <<setw(14)<<p2Chance;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Chance;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Chance;
        cout <<endl;
        cout <<setw(14)<<"Yahtzee"     <<setw(14)<<"Ext. Yahtzee"<<setw(14)<<p1ExtYtze<<setw(14)<<p2ExtYtze;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3ExtYtze;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4ExtYtze;
        cout <<endl;
        cout <<setw(14)<<"Bonus"       <<setw(14)<<"100 each"    <<setw(14)<<p1Bonus2 <<setw(14)<<p1Bonus2;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3Bonus2;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4Bonus2;
        cout <<endl;
        cout <<setw(14)<<"Total sec."  <<setw(14)<<"Total"       <<setw(14)<<p1TotSec2<<setw(14)<<p2TotSec2;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3TotSec2;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4TotSec2;
        cout <<endl;
        cout <<setw(14)<<"Grand total" <<setw(14)<<"Final Score" <<setw(14)<<p1FnlTot <<setw(14)<<p2FnlTot;
        if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(14)<<p3FnlTot;
        if (nOfPlyrs>3)                  cout <<setw(14)<<p4FnlTot;
        cout <<endl;
        cout <<"The winner is "<<wnrNme<<" with score "<<wnrScr<<endl<<endl;
        //outputing scoresheet to file
        ofstream outputFile;
        outputFile.open("Scorecheet.txt");
        outputFile <<left<<fixed<<setw(14);
        outputFile <<setw(14)<<"Upper Sec."  <<setw(14)<<"Score req."  <<setw(14)<<plyr1    <<setw(14)<<plyr2; 
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<plyr3;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<plyr4;
        outputFile <<endl;
        outputFile <<setw(14)<<"Aces"        <<setw(14)<<"Count 1s"    <<setw(14)<<p1Aces   <<setw(14)<<p2Aces;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Aces;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Aces;
        outputFile <<endl;
        outputFile <<setw(14)<<"Twos"        <<setw(14)<<"Count 2s"    <<setw(14)<<p1Twos   <<setw(14)<<p2Twos;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Twos;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Twos;
        outputFile <<endl;
        outputFile <<setw(14)<<"Threes"      <<setw(14)<<"Count3s"     <<setw(14)<<p1Threes <<setw(14)<<p2Threes;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Threes;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Threes;
        outputFile <<endl;
        outputFile <<setw(14)<<"Fours"       <<setw(14)<<"Count 4s"    <<setw(14)<<p1Fours  <<setw(14)<<p2Fours;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Fours;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Fours;
        outputFile <<endl;
        outputFile <<setw(14)<<"Fives"       <<setw(14)<<"Count 5s"    <<setw(14)<<p1Fives  <<setw(14)<<p2Fives;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Fives;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Fives;
        outputFile <<endl;
        outputFile <<setw(14)<<"Sixes"       <<setw(14)<<"Count 6s"    <<setw(14)<<p1Sixes  <<setw(14)<<p2Sixes;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Sixes;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Sixes;
        outputFile <<endl;
        outputFile <<setw(14)<<"Tot. Score"  <<setw(14)<<"Total"       <<setw(14)<<p1Tot1   <<setw(14)<<p2Tot1;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Tot1;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Tot1;
        outputFile <<endl;
        outputFile <<setw(14)<<"Bonus points"<<setw(14)<<"Score 35"    <<setw(14)<<p1Bonus1 <<setw(14)<<p2Bonus1;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Bonus1;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Bonus1;
        outputFile <<endl;
        outputFile <<setw(14)<<"Total sec."  <<setw(14)<<"Total"       <<setw(14)<<p1TotSec1<<setw(14)<<p2TotSec1;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p2TotSec1;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p2TotSec1;
        outputFile <<endl;
        outputFile <<setw(14)<<"Lower Sec"<<endl;
        outputFile <<setw(14)<<"3 of a kind" <<setw(14)<<"Add all dice"<<setw(14)<<p13Same  <<setw(14)<<p23Same;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p33Same;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p43Same;
        outputFile <<endl;
        outputFile <<setw(14)<<"4 of a kind" <<setw(14)<<"Add all dice"<<setw(14)<<p14Same  <<setw(14)<<p24Same;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p34Same;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p44Same;
        outputFile <<endl;
        outputFile <<setw(14)<<"Full House"  <<setw(14)<<"Score 25"    <<setw(14)<<p1Full   <<setw(14)<<p2Full;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Full;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Full;
        outputFile <<endl;
        outputFile <<setw(14)<<"Seq. of 4"   <<setw(14)<<"Score 30"    <<setw(14)<<p1Seq4   <<setw(14)<<p2Seq4;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Seq4;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Seq4;
        outputFile <<endl;
        outputFile <<setw(14)<<"Seq. of 5"   <<setw(14)<<"Score 40"    <<setw(14)<<p1Seq5   <<setw(14)<<p2Seq5;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Seq5;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Seq5;
        outputFile <<endl;
        outputFile <<setw(14)<<"Yahtzee"     <<setw(14)<<"Score 50"    <<setw(14)<<p1Yahtzee<<setw(14)<<p2Yahtzee;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Yahtzee;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Yahtzee;
        outputFile <<endl;
        outputFile <<setw(14)<<"Chance"      <<setw(14)<<"Add all dice"<<setw(14)<<p1Chance <<setw(14)<<p2Chance;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Chance;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Chance;
        outputFile <<endl;
        outputFile <<setw(14)<<"Yahtzee"     <<setw(14)<<"Ext. Yahtzee"<<setw(14)<<p1ExtYtze<<setw(14)<<p2ExtYtze;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3ExtYtze;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4ExtYtze;
        outputFile <<endl;
        outputFile <<setw(14)<<"Bonus"       <<setw(14)<<"100 each"    <<setw(14)<<p1Bonus2 <<setw(14)<<p1Bonus2;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3Bonus2;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4Bonus2;
        outputFile <<endl;
        outputFile <<setw(14)<<"Total sec."  <<setw(14)<<"Total"       <<setw(14)<<p1TotSec2<<setw(14)<<p2TotSec2;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3TotSec2;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4TotSec2;
        outputFile <<endl;
        outputFile <<setw(14)<<"Grand total" <<setw(14)<<"Final Score" <<setw(14)<<p1FnlTot <<setw(14)<<p2FnlTot;
        if (nOfPlyrs>2&&nOfPlyrs<4)      outputFile <<setw(14)<<p3FnlTot;
        if (nOfPlyrs>3)                  outputFile <<setw(14)<<p4FnlTot;
        outputFile <<endl;
        outputFile <<"The winner is "<<wnrNme<<" with score "<<wnrScr<<endl<<endl;
        //closing output file
        outputFile.close();
        //Exit the program
};