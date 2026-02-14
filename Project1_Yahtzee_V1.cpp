/*
Author : Philopatair Mallik
Date   : 02/02/2026 
purpose: project 1 _ Game of Yahtzee
        fixed dice problem. had varible as a char for dice1 to 5 instead of int 
*/

//system libraries
#include <iostream>   //Input/Output library
#include <cstdlib>    //Random Number Library 
#include <ctime>      //Time Library
#include <iomanip>    //Format Library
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
    int nOfRounds=13,nOfrerolls=3;   //rules variables maybe able to change for easier mode implementation

    int nOfPlyrs;                              //vaible to store number of player playing this game
    string plyr1,plyr2,plyr3,plyr4;            //variable to store player names
    int roll1,roll2,roll3,roll4,roll5;         //varible to store the rolls of the dice
    int rerollcount;                           //varible to store how many dice player want to reroll every reroll in each round
    int count;                                 //varible count can be reused 
    int catNum;                                //varible to store category number for input
    bool inputVal;                             //input validation
    int strSize;
    int dice1,dice2,dice3,dice4,dice5;        //number doesn't reflect the order of dice just to know which dice to reroll
    int nOfAces,nOfTwos,nOfThres,nOfFours,nOfFives,nOfSixes;
    int sumOfRolls;
    int p1Aces,p1Twos,p1Threes,p1Fours,p1Fives,p1Sixes,p1Tot1,p1Bonus1,p1TotSec1,               //varibles to store the score in each category for each layer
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
    bool p1_1,p1_2,p1_3,p1_4,p1_5,p1_6,p1_7,p1_8,p1_9,p1_10,p1_11,p1_12,p1_13,               //bool to determine if the score category is used by player or not yet
         p2_1,p2_2,p2_3,p2_4,p2_5,p2_6,p2_7,p2_8,p2_9,p2_10,p2_11,p2_12,p2_13,
         p3_1,p3_2,p3_3,p3_4,p3_5,p3_6,p3_7,p3_8,p3_9,p3_10,p3_11,p3_12,p3_13,
         p4_1,p4_2,p4_3,p4_4,p4_5,p4_6,p4_7,p4_8,p4_9,p4_10,p4_11,p4_12,p4_13;
    //Initialize Variables
    nOfAces=nOfTwos=nOfThres=nOfFours=nOfFives=nOfSixes=0;
    p1Aces=p1Twos=p1Threes=p1Fours=p1Fives=p1Sixes=p1Tot1=p1Bonus1=p1TotSec1=                //preinitialize to zero so sxcore can be add to some of them
    p13Same=p14Same=p1Full=p1Seq4=p1Seq5=p1Yahtzee=p1Chance=p1ExtYtze=p1Bonus2=p1TotSec2=
    p1FnlTot=
    p2Aces=p2Twos=p2Threes=p2Fours=p2Fives=p2Sixes=p2Tot1=p2Bonus1=p2TotSec1=
    p23Same=p24Same=p2Full=p2Seq4=p2Seq5=p2Yahtzee=p2Chance=p2ExtYtze=p2Bonus2=p2TotSec2=
    p2FnlTot=
    p3Aces=p3Twos=p3Threes=p3Fours=p3Fives=p3Sixes=p3Tot1=p3Bonus1=p3TotSec1=
    p33Same=p34Same=p3Full=p3Seq4=p3Seq5=p3Yahtzee=p3Chance=p3ExtYtze=p3Bonus2=p3TotSec2=
    p3FnlTot=
    p4Aces=p4Twos=p4Threes=p4Fours=p4Fives=p4Sixes=p4Tot1=p4Bonus1=p4TotSec1=
    p43Same=p44Same=p4Full=p4Seq4=p4Seq5=p4Yahtzee=p4Chance=p4ExtYtze=p4Bonus2=p4TotSec2=
    p4FnlTot=0;
    p1_1=p1_2=p1_3=p1_4=p1_5=p1_6=p1_7=p1_8=p1_9=p1_10=p1_11=p1_12=p1_13=
    p2_1=p2_2=p2_3=p2_4=p2_5=p2_6=p2_7=p2_8=p2_9=p2_10=p2_11=p2_12=p2_13=
    p3_1=p3_2=p3_3=p3_4=p3_5=p3_6=p3_7=p3_8=p3_9=p3_10=p3_11=p3_12=p3_13=
    p4_1=p4_2=p4_3=p4_4=p4_5=p4_6=p4_7=p4_8=p4_9=p4_10=p4_11=p4_12=p4_13=false;
    inputVal=true;
    cout <<"Hello, Welcome to Yahtzee."<<endl;
    do{                                                                              //loop to ask how many player playing and repeat if invalid number is input
        cout <<"How many players will be playing. (number between 2 and 4.)";  
        cin >>nOfPlyrs;
        if(nOfPlyrs<2&&nOfPlyrs>4) cout <<"Invalid number of players"<<endl;
    }while(nOfPlyrs<2&&nOfPlyrs>4);                                                 
    cout <<"Input name of first player. (Max 10 characters)"<<endl;                //getting the name of the players for the score sheet
    cin >>plyr1;
    cout<<endl;
    cout <<"Input name of Second player. (Max 10 characters)"<<endl;
    cin >>plyr2;
    cout <<endl;
    if(nOfPlyrs>2&&nOfPlyrs<4){
        cout <<"Input name of Third player. (Max 10 characters)"<<endl;
        cin >>plyr3;
        cout <<endl;
    }
    if(nOfPlyrs>3){
        cout <<"Input name of Third player. (Max 10 characters)"<<endl;
        cin >>plyr3;
        cout <<endl;
        cout <<"Input name of Fourth player. (Max 10 characters)"<<endl;
        cin >>plyr4;
        cout <<endl;
    }
    cout<<"p1: "<<plyr1<<endl
        <<"p2: "<<plyr2<<endl
        <<"p3: "<<plyr3<<endl
        <<"p4: "<<plyr4<<endl;
    //Mapping Process -> Inputs to Outputs
    for(int i=1; i<=nOfRounds;i++){                       //starting a loop that repeat for each round
        cout <<"Round number "<<i<<"."<<endl;
        for(int j=1; j<=nOfPlyrs; j++){                  //starting a loop that repeat for each player
            cout <<"It's "<<(j==1?plyr1:j==2?plyr2:j==3?plyr3:plyr4)<<"'s turn."<<endl
                 <<"Here is your score so far."<<endl;
            //score for player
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
            do{
                cout <<"How many dice do you want to reroll."<<endl;
                cin >>rerollcount;
                switch(rerollcount){
                    case 1:
                            cout <<"Which dice you want to reroll. (write the number from 1 to 6 with Enter in between)"<<endl;
                            cin  >>dice1;
                            switch (dice1){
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
                                cout <<"You rolled "<<roll1<<" "<<roll2<<" "<<roll3<<" "<<roll4<<" and "<<roll5<<"."<<endl;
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
                    default: count =3;
                }
                count++;
            }while(count<2);
            count=0;
            for(int i=1; i<6; i++){
                if (roll1==i) count++;
                if (roll2==i) count++;
                if (roll3==i) count++;
                if (roll3==i) count++;
                if (roll4==i) count++;
                if (roll5==i) count++;
                if      (i==1) nOfAces =i;
                else if (i==2) nOfTwos =i;
                else if (i==3) nOfThres=i;
                else if (i==4) nOfFours=i;
                else if (i==5) nOfFives=i;
            }
            sumOfRolls=roll1+roll2+roll3+roll4+roll5;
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
            //category choosing and validation
            do{
                inputVal=true;
                cout <<"Input the category number you want to use:"<<endl;
                cin.ignore();
                cin >>catNum;
                switch(catNum){
                    case  1:switch(j){     //aces
                                case 1:if(p1_1) inputVal=false;
                                       else{
                                            p1Aces=nOfAces;
                                            p1_1=true;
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
                                            p1Twos=nOfTwos;
                                            p1_2=true;
                                       }
                                       break;
                                case 2:if(p2_2) inputVal=false;
                                       else{
                                            p2Twos=nOfTwos;
                                            p2_2=true;
                                       }
                                       break;
                                case 3:if(p3_2) inputVal=false;
                                       else{
                                            p3Twos=nOfTwos;
                                            p3_2=true;
                                       }
                                       break;
                                case 4:if(p4_2) inputVal=false;
                                       else{
                                            p4Twos=nOfTwos;
                                            p4_2=true;
                                       }
                                       break;
                            }
                            break;
                    case  3:switch(j){     //threes
                                case 1:if(p1_3) inputVal=false;
                                       else{
                                            p1Threes-nOfThres;
                                            p1_3=true;
                                       }
                                       break;
                                case 2:if(p2_3) inputVal=false;
                                       else{
                                            p2Threes=nOfThres;
                                            p2_3=true;
                                       }
                                       break;
                                case 3:if(p3_3) inputVal=false;
                                       else{
                                            p3Threes=nOfThres;
                                            p3_3=true;
                                       }
                                       break;
                                case 4:if(p4_3) inputVal=false;
                                       else{
                                            p4Threes=nOfThres;
                                            p4_3=true;
                                       }
                                       break;
                            }
                            break;
                    case  4:switch(j){     //fours
                                case 1:if(p1_4) inputVal=false;
                                       else{
                                            p1Fours=nOfFours;
                                            p1_4=true;
                                       }
                                       break;
                                case 2:if(p2_4) inputVal=false;
                                       else{
                                            p2Fours=nOfFours;
                                            p2_4=true;
                                       }
                                       break;
                                case 3:if(p3_4) inputVal=false;
                                       else{
                                            p3Fours=nOfFours;
                                            p3_4=true;
                                       }
                                       break;
                                case 4:if(p4_4) inputVal=false;
                                       else{
                                            p4Fours=nOfFours;
                                            p4_4=true;
                                       }
                                       break;
                            }
                            break;
                    case  5:switch(j){     //fives
                                case 1:if(p1_5) inputVal=false;
                                       else{
                                            p1Fives=nOfFives;
                                            p1_5=true;
                                       }
                                       break;
                                case 2:if(p2_5) inputVal=false;
                                       else{
                                            p2Fives=nOfFives;
                                            p2_5=true;
                                       }
                                       break;
                                case 3:if(p3_5) inputVal=false;
                                       else{
                                            p3Fives=nOfFives;
                                            p3_5=true;
                                       }
                                       break;
                                case 4:if(p4_5) inputVal=false;
                                       else{
                                            p4Fives=nOfFives;
                                            p4_5=true;
                                       }
                                       break;
                            }
                            break;
                    case  6:switch(j){     //sixes
                                case 1:if(p1_6) inputVal=false;
                                       else{
                                            p2Sixes=nOfSixes;
                                            p1_6=true;
                                        }
                                       break;
                                case 2:if(p2_6) inputVal=false;
                                       else{
                                            p2Sixes=nOfSixes;
                                            p2_6=true;
                                       }
                                       break;
                                case 3:if(p3_6) inputVal=false;
                                       else{
                                            p3Sixes=nOfSixes;
                                            p3_6=true;
                                       }
                                       break;
                                case 4:if(p4_6) inputVal=false;
                                       else{
                                            p4Sixes=nOfSixes;
                                            p4_6=true;
                                       }
                                       break;
                            }
                            break;
                    case  7:switch(j){     //3 of a kind
                                case 1:if(p1_7) inputVal=false;
                                       else{
                                            if      (nOfAces >2) p13Same=sumOfRolls;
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
                                            if      (nOfAces >3) p14Same=sumOfRolls;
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
                                            if(nOfAces==3){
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
                    case 10:switch(j){     //small straight - sequence 4
                                case 1:if(p1_10) inputVal=false;
                                       else{
                                            if(nOfAces==nOfTwos==0){
                                                if(nOfThres==nOfFours==nOfFives==nOfSixes){
                                                    p1Seq4=30;
                                                }
                                                else p1Seq4=0;
                                            }
                                            else if(nOfAces==nOfSixes==0){
                                                if(nOfTwos==nOfThres==nOfFours==nOfFives){
                                                    p1Seq4=30;
                                                }
                                                else p1Seq4=0;
                                            }
                                            else if(nOfFives==nOfSixes==0){
                                                if(nOfAces==nOfTwos==nOfThres==nOfFours){
                                                    p1Seq4=30;
                                                }
                                                else p1Seq4=0;
                                            }
                                            else p1Seq4=0;
                                            p1_10=true;
                                       }
                                       break;
                                case 2:if(p2_10) inputVal=false;
                                       else{
                                            if(nOfAces==nOfTwos==0){
                                                if(nOfThres==nOfFours==nOfFives==nOfSixes){
                                                    p2Seq4=30;
                                                }
                                                else p2Seq4=0;
                                            }
                                            else if(nOfAces==nOfSixes==0){
                                                if(nOfTwos==nOfThres==nOfFours==nOfFives){
                                                    p2Seq4=30;
                                                }
                                                else p2Seq4=0;
                                            }
                                            else if(nOfFives==nOfSixes==0){
                                                if(nOfAces==nOfTwos==nOfThres==nOfFours){
                                                    p2Seq4=30;
                                                }
                                                else p2Seq4=0;
                                            }
                                            else p2Seq4=0;
                                            p2_10=true;
                                       }
                                       break;
                                case 3:if(p3_10) inputVal=false;
                                       else{
                                            if(nOfAces==nOfTwos==0){
                                                if(nOfThres==nOfFours==nOfFives==nOfSixes){
                                                    p3Seq4=30;
                                                }
                                                else p3Seq4=0;
                                            }
                                            else if(nOfAces==nOfSixes==0){
                                                if(nOfTwos==nOfThres==nOfFours==nOfFives){
                                                    p3Seq4=30;
                                                }
                                                else p3Seq4=0;
                                            }
                                            else if(nOfFives==nOfSixes==0){
                                                if(nOfAces==nOfTwos==nOfThres==nOfFours){
                                                    p3Seq4=30;
                                                }
                                                else p3Seq4=0;
                                            }
                                            else p3Seq4=0;
                                            p3_10=true;
                                       }
                                       break;
                                case 4:if(p4_10) inputVal=false;
                                       else{
                                            if(nOfAces==nOfTwos==0){
                                                if(nOfThres==nOfFours==nOfFives==nOfSixes){
                                                    p4Seq4=30;
                                                }
                                                else p4Seq4=0;
                                            }
                                            else if(nOfAces==nOfSixes==0){
                                                if(nOfTwos==nOfThres==nOfFours==nOfFives){
                                                    p4Seq4=30;
                                                }
                                                else p4Seq4=0;
                                            }
                                            else if(nOfFives==nOfSixes==0){
                                                if(nOfAces==nOfTwos==nOfThres==nOfFours){
                                                    p4Seq4=30;
                                                }
                                                else p4Seq4=0;
                                            }
                                            else p4Seq4=0;
                                            p4_10=true;
                                       }
                                       break;
                            }
                            break;
                    case 11:switch(j){     //large straight - sequence 5
                                case 1:if(p1_11) inputVal=false;
                                       else{
                                            if(nOfAces==0){
                                                if(nOfTwos==nOfThres==nOfFours==nOfFives==nOfSixes==1){
                                                    p1Seq5=40;
                                                }
                                                else p1Seq5=0;
                                            }
                                            else if (nOfSixes==0){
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
                    case 12:switch(j){     //yahtzee - 5 of a kind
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
                    case 13:switch(j){     //chance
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
            if (roll1==roll2==roll3==roll4==roll5){
                switch(j){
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
        }
    }
    //calculating total scores and bonus and checking who is the winner;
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

    //Display Inputs/Outputs
    //display score board
    cout <<fixed<<setw(12);
    cout <<setw(12)<<"Upper Sec."  <<setw(12)<<"Score req."  <<setw(12)<<plyr1    <<setw(12)<<plyr2; 
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<plyr3;
    if (nOfPlyrs>3)                  cout <<setw(12)<<plyr4;
    cout <<endl;
    cout <<setw(12)<<"Aces"        <<setw(12)<<"Count 1s"    <<setw(12)<<p1Aces   <<setw(12)<<p2Aces;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Aces;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Aces;
    cout <<endl;
    cout <<setw(12)<<"Twos"        <<setw(12)<<"Count 2s"    <<setw(12)<<p1Twos   <<setw(12)<<p2Twos;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Twos;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Twos;
    cout <<endl;
    cout <<setw(12)<<"Threes"      <<setw(12)<<"Count3s"     <<setw(12)<<p1Threes <<setw(12)<<p2Threes;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Threes;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Threes;
    cout <<endl;
    cout <<setw(12)<<"Fours"       <<setw(12)<<"Count 4s"    <<setw(12)<<p1Fours  <<setw(12)<<p2Fours;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Fours;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Fours;
    cout <<endl;
    cout <<setw(12)<<"Fives"       <<setw(12)<<"Count 5s"    <<setw(12)<<p1Fives  <<setw(12)<<p2Fives;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Fives;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Fives;
    cout <<endl;
    cout <<setw(12)<<"Sixes"       <<setw(12)<<"Count 6s"    <<setw(12)<<p1Sixes  <<setw(12)<<p2Sixes;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Sixes;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Sixes;
    cout <<endl;
    cout <<setw(12)<<"Tot. Score"  <<setw(12)<<"Total"       <<setw(12)<<p1Tot1   <<setw(12)<<p2Tot1;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Tot1;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Tot1;
    cout <<endl;
    cout <<setw(12)<<"Bonus points"<<setw(12)<<"Score 35"    <<setw(12)<<p1Bonus1 <<setw(12)<<p2Bonus1;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Bonus1;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Bonus1;
    cout <<endl;
    cout <<setw(12)<<"Total sec."  <<setw(12)<<"Total"       <<setw(12)<<p1TotSec1<<setw(12)<<p2TotSec1;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p2TotSec1;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p2TotSec1;
    cout <<endl;
    cout <<setw(12)<<"Lower Sec"<<endl;
    cout <<setw(12)<<"3 of a kind" <<setw(12)<<"Add all dice"<<setw(12)<<p13Same  <<setw(12)<<p23Same;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p33Same;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p43Same;
    cout <<endl;
    cout <<setw(12)<<"4 of a kind" <<setw(12)<<"Add all dice"<<setw(12)<<p14Same  <<setw(12)<<p24Same;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p34Same;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p44Same;
    cout <<endl;
    cout <<setw(12)<<"Full House"  <<setw(12)<<"Score 25"    <<setw(12)<<p1Full   <<setw(12)<<p2Full;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Full;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Full;
    cout <<endl;
    cout <<setw(12)<<"Seq. of 4"   <<setw(12)<<"Score 30"    <<setw(12)<<p1Seq4   <<setw(12)<<p2Seq4;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Seq4;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Seq4;
    cout <<endl;
    cout <<setw(12)<<"Seq. of 5"   <<setw(12)<<"Score 40"    <<setw(12)<<p1Seq5   <<setw(12)<<p2Seq5;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Seq5;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Seq5;
    cout <<endl;
    cout <<setw(12)<<"Yahtzee"     <<setw(12)<<"Score 50"    <<setw(12)<<p1Yahtzee<<setw(12)<<p2Yahtzee;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Yahtzee;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Yahtzee;
    cout <<endl;
    cout <<setw(12)<<"Chance"      <<setw(12)<<"Add all dice"<<setw(12)<<p1Chance <<setw(12)<<p2Chance;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Chance;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Chance;
    cout <<endl;
    cout <<setw(12)<<"Yahtzee"     <<setw(12)<<"Ext. Yahtzee"<<setw(12)<<p1ExtYtze<<setw(12)<<p2ExtYtze;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3ExtYtze;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4ExtYtze;
    cout <<endl;
    cout <<setw(12)<<"Bonus"       <<setw(12)<<"100 each"    <<setw(12)<<p1Bonus2 <<setw(12)<<p1Bonus2;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3Bonus2;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4Bonus2;
    cout <<endl;
    cout <<setw(12)<<"Total sec."  <<setw(12)<<"Total"       <<setw(12)<<p1TotSec2<<setw(12)<<p2TotSec2;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3TotSec2;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4TotSec2;
    cout <<endl;
    cout <<setw(12)<<"Grand total" <<setw(12)<<"Final Score" <<setw(12)<<p1FnlTot <<setw(12)<<p2FnlTot;
    if (nOfPlyrs>2&&nOfPlyrs<4)      cout <<setw(12)<<p3FnlTot;
    if (nOfPlyrs>3)                  cout <<setw(12)<<p4FnlTot;
    cout <<endl;

    //Exit the program
    return 0;
};